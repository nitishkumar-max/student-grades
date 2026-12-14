# Student Grade Calculator

A C++17 console application that reads students' homework and exam results,
calculates each student's final grade, sorts the students and divides them
into **passed** and **failed**. It also measures how fast every step runs with
different containers (`std::vector`, `std::list`, `std::deque`), different
ways of dividing the students, and the algorithms of `<algorithm>`.

```
Final = 0.4 * HW + 0.6 * Exam        HW = average or median of the homework results
```

All results are on a 1 to 10 scale. A student whose final grade is **below 5.0
has failed**; 5.0 or more has passed.

**Current release: v1.0**

## Contents

1. [Releases](#releases)
2. [Usage guide](#usage-guide)
3. [Input and output files](#input-and-output-files)
4. [v1.0: two strategies for dividing students](#v10-two-strategies-for-dividing-students)
5. [Algorithms from `<algorithm>` used in the code](#algorithms-from-algorithm-used-in-the-code)
6. [Speed and memory analysis (v1.0)](#speed-and-memory-analysis-v10)
7. [Results of earlier releases](#results-of-earlier-releases)
8. [Project structure](#project-structure)
9. [Exception handling](#exception-handling)

## Releases

| Release | What it added |
|---|---|
| **v0.1** | `Person` class with the rule of three, overloaded `>>` and `<<`, final grade by average or median, `std::vector` storage, typing data by hand, random data, reading from a file, sorted and formatted output. |
| **v0.2** | Code split into classes and several `.h`/`.cpp` files; exception handling; generation of five test files (1 000 … 10 000 000 students); division into passed/failed files; timing of reading, sorting, dividing and writing. |
| **v0.25** | The v0.2 program built three times, with `std::vector`, `std::list` and `std::deque`, and their speed compared. |
| **v1.0** | Two strategies for dividing the students (menu choice), measured for all three containers; the fastest container and strategy rewritten with `<algorithm>` functions and compared; memory use of each strategy; student search with `std::find_if` / `std::search`; README with all releases and a usage guide. |

Every release is a tag in this repository (`v0.1`, `v0.2`, `v0.25`, `v1.0`)
and v1.0 also has its own branch `v1.0`.

## Usage guide

### 1. Get the code

```
git clone https://github.com/nitishkumar-max/student-grades.git
cd student-grades
```

### 2. Build with make (Linux, macOS, or MinGW on Windows)

```
make
```

This compiles the same source files three times, once per container, and
creates three programs:

| Program | Container |
|---|---|
| `student_grades_vector` | `std::vector` |
| `student_grades_list` | `std::list` |
| `student_grades_deque` | `std::deque` |

`make student_grades_vector` builds only one of them, `make clean` removes
everything that was built. The Makefile uses `g++ -std=c++17 -O2`.

### 2b. Or build with CMake (any OS, e.g. Windows with Visual Studio)

CMake 3.10 or newer is needed (for example CMake 3.25):

```
cmake -S . -B build
cmake --build build --config Release
```

The programs are created in `build/` (with Visual Studio in
`build\Release\`). Always measure speed with a Release / `-O2` build.

### 3. Run

```
./student_grades_vector              (Windows: student_grades_vector.exe)
```

The program shows a menu:

```
1 - Type names and all results by hand
2 - Type names, generate results randomly
3 - Generate names and results randomly
4 - Read from a file (e.g. Students.txt), sort and show
5 - Generate the five test files (1 000 ... 10 000 000 students)
6 - Read a file, sort, split into passed/failed, save two files (timed)
7 - Speed test: option 6 on all five test files (one strategy)
8 - Speed test: all five test files with every strategy
9 - Find students by name in a file
0 - Exit
```

### 4. Typical session

1. **Create the test files – option 5.** Enter the number of homework
   results per student (for example 5). The program writes
   `students1000.txt`, `students10000.txt`, `students100000.txt`,
   `students1000000.txt` and `students10000000.txt` (about 430 MB together)
   into the current folder. Names are `Name1 Surname1`, `Name2 Surname2`, …
2. **Divide one file – option 6.** Choose
   - the final grade: average or median of the homework,
   - the sort order: first name, surname or final grade,
   - the strategy (1–6, see [below](#v10-two-strategies-for-dividing-students)),
   - the file name (Enter = `students1000.txt`).

   The program reads, sorts and divides the students and writes
   `<file>_passed.txt` and `<file>_failed.txt`, printing the time of every
   step and the memory used by the student containers.
3. **Speed test – option 7** does option 6 for all five files with one
   strategy; **option 8** does it with every strategy and prints one table.
4. **Find a student – option 9.** Type `Name12 Surname12` for an exact match
   or any part of a name (`urname12`, case does not matter).
5. Options **1–4** work as in v0.1: type, generate or read students and show
   them as a sorted table (`Students.txt` is a small sample file).

The same steps work with `student_grades_list` and `student_grades_deque`.

## Input and output files

Input – the first line is a header; every other line has a name, a surname,
any number of homework results and the exam result as the **last** number:

```
Name        Surname            HW1   HW2   HW3   HW4   HW5   Exam
Jonas       Jonaitis             8     9    10     6    10      9
Ana         Petraite             7    10     8     5     4      6
```

Output (`students1000_failed.txt`):

```
Name       Surname       Final_Point(Aver.)
-------------------------------------------
Name169    Surname169                  1.64
Name152    Surname152                  1.72
```

## v1.0: two strategies for dividing students

| # in menu | Strategy | Implementation |
|---|---|---|
| 1 | **Strategy 1** | for-loop: every student is **copied** into a new `passed` or `failed` container; the base container keeps all students. |
| 2 | **Strategy 2** | loop: a failed student is **moved** into a new `failed` container and **erased** from the base container at once; the base container then holds only the passed students and is shrunk (`shrink_to_fit`). |
| 3 | Strategy 1 with algorithms | `std::remove_copy_if` twice (copy all except failed → passed, all except passed → failed). |
| 4 | Strategy 2 with algorithms | `std::stable_partition` (passed first, order kept) → `std::move` the failed part to `failed` → **one** `erase` of the whole range. |
| 5 | Strategy 2 with algorithms | erase–remove idiom: `std::remove_copy_if` with `std::make_move_iterator` moves the failed students out, `std::remove_if` packs the passed ones together, one `erase`. |
| 6 | Strategy 2 with algorithms | like 4 but `std::partition` – less work, but the sorted order of the students is **not** kept. |

The code is in `Splitter.h` / `Splitter.cpp`. The loop of strategy 2 is
stopped with the exception `SplitTooSlow` after 60 s, because with
`std::vector` it needs hours for large files (see the results).

## Algorithms from `<algorithm>` used in the code

| Algorithm | Where | What for |
|---|---|---|
| `std::find` | `Application.cpp` (option 9) | finds the space between name and surname in the search text |
| `std::find_if` | `Application.cpp` (option 9) | finds a student with exactly this name and surname, then every student that matches |
| `std::search` | `Application.cpp` (option 9) | finds the search text inside "name surname" |
| `std::copy` | `TablePrinter.cpp` | writes all students to a file/screen through `std::ostream_iterator` |
| `std::remove` | `InputUtils.h` | removes `'\r'` characters from input lines (files saved on Windows) |
| `std::remove_if` | `Splitter.cpp`, strategy 5 | erase–remove idiom: keeps only passed students |
| `std::remove_copy` | `Application.cpp` (option 9) | copies the search text without spaces |
| `std::remove_copy_if` | `Splitter.cpp`, strategies 3 and 5 | copies (or moves) the students of one group |
| `std::transform` | `Application.cpp` (option 9) | converts names to lower case for case-insensitive search |
| `std::partition` | `Splitter.cpp`, strategy 6 | divides passed / failed by swapping |
| `std::stable_partition` | `Splitter.cpp`, strategy 4 | divides passed / failed keeping the order |

Also used: `std::sort` (sorting), `std::move` with `std::back_inserter`,
`std::all_of` (grade check), `std::make_move_iterator`.

## Speed and memory analysis (v1.0)

**Test computer:** cloud Linux machine, Intel Xeon 2.30 GHz, 2 CPU cores,
8 GB RAM, SSD, g++ 13.3 with `-O2`. **Data:** the five generated files,
5 homework results + exam per student. **Settings:** final grade = average,
sorted by final grade (so all failed students come first). Every combination
of container and strategy was run once as a separate program; times are in
seconds. *Containers after split* is the memory held by all student
containers right after dividing (calculated by `containerBytes()` in
`Container.h`); *peak memory* is the highest memory use of the whole program
measured by the operating system.

¹ `std::partition` does not keep the order, so the output files are no longer
sorted. ² stopped by the 60 s time limit.

#### std::vector — split time in seconds

| Strategy | 1 000 | 10 000 | 100 000 | 1 000 000 | 10 000 000 |
|---|---:|---:|---:|---:|---:|
| 1 — copy, loop | 0.000 | 0.001 | 0.016 | 0.207 | 2.400 |
| 2 — move, loop + erase | 0.003 | 0.293 | 28.231 | stopped ² | stopped ² |
| 1 — copy, `remove_copy_if` | 0.000 | 0.001 | 0.015 | 0.185 | 2.428 |
| 2 — move, `stable_partition` | 0.000 | 0.001 | 0.009 | 0.171 | 1.845 |
| 2 — move, `remove_copy_if` + `remove_if` | 0.000 | 0.000 | 0.008 | 0.120 | 1.104 |
| 2 — move, `partition` ¹ | 0.000 | 0.000 | 0.008 | 0.094 | 1.049 |

#### std::list — split time in seconds

| Strategy | 1 000 | 10 000 | 100 000 | 1 000 000 | 10 000 000 |
|---|---:|---:|---:|---:|---:|
| 1 — copy, loop | 0.000 | 0.001 | 0.028 | 0.302 | 3.212 |
| 2 — move, loop + erase | 0.000 | 0.000 | 0.005 | 0.153 | 1.721 |
| 1 — copy, `remove_copy_if` | 0.000 | 0.001 | 0.031 | 0.513 | 4.691 |
| 2 — move, `stable_partition` | 0.000 | 0.001 | 0.031 | 0.578 | 6.129 |
| 2 — move, `remove_copy_if` + `remove_if` | 0.000 | 0.000 | 0.028 | 0.422 | 4.894 |
| 2 — move, `partition` ¹ | 0.000 | 0.000 | 0.019 | 0.263 | 2.988 |

#### std::deque — split time in seconds

| Strategy | 1 000 | 10 000 | 100 000 | 1 000 000 | 10 000 000 |
|---|---:|---:|---:|---:|---:|
| 1 — copy, loop | 0.000 | 0.001 | 0.015 | 0.172 | 2.113 |
| 2 — move, loop + erase | 0.000 | 0.000 | 0.010 | 0.082 | 0.860 |
| 1 — copy, `remove_copy_if` | 0.000 | 0.001 | 0.019 | 0.191 | 2.630 |
| 2 — move, `stable_partition` | 0.000 | 0.001 | 0.012 | 0.144 | 1.421 |
| 2 — move, `remove_copy_if` + `remove_if` | 0.000 | 0.000 | 0.006 | 0.066 | 0.768 |
| 2 — move, `partition` ¹ | 0.000 | 0.000 | 0.005 | 0.075 | 0.681 |

#### All steps for 10 000 000 students

| Container | Strategy | Read | Sort | Split | Write | Total | Containers after split (MB) | Peak memory of the program (MB) |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| vector | 1 — copy, loop | 3.924 | 15.660 | 2.400 | 2.270 | **24.553** | 3517.5 | 2969 |
| vector | 2 — move, loop + erase | 4.102 | 15.595 | stopped ² | – | – | – | 2053 |
| vector | 1 — copy, `remove_copy_if` | 3.945 | 15.604 | 2.428 | 2.575 | **24.850** | 3517.5 | 2751 |
| vector | 2 — move, `stable_partition` | 3.888 | 15.602 | 1.845 | 2.614 | **24.134** | 1265.3 | 2557 |
| vector | 2 — move, `remove_copy_if` + `remove_if` | 3.848 | 15.409 | 1.104 | 2.481 | **23.029** | 1265.3 | 2557 |
| vector | 2 — move, `partition` ¹ | 3.925 | 15.662 | 1.049 | 2.509 | **23.321** | 1265.3 | 2557 |
| list | 1 — copy, loop | 3.376 | 22.751 | 3.212 | 2.618 | **33.925** | 2822.9 | 3362 |
| list | 2 — move, loop + erase | 3.180 | 23.817 | 1.721 | 6.178 | **36.793** | 1411.4 | 1685 |
| list | 1 — copy, `remove_copy_if` | 3.369 | 24.069 | 4.691 | 2.639 | **36.660** | 2822.9 | 3362 |
| list | 2 — move, `stable_partition` | 3.139 | 22.837 | 6.129 | 4.765 | **38.097** | 1411.4 | 2751 |
| list | 2 — move, `remove_copy_if` + `remove_if` | 3.501 | 24.544 | 4.894 | 5.221 | **39.451** | 1411.4 | 2251 |
| list | 2 — move, `partition` ¹ | 3.236 | 24.991 | 2.988 | 4.957 | **37.446** | 1411.4 | 2251 |
| deque | 1 — copy, loop | 3.077 | 16.530 | 2.113 | 2.800 | **24.892** | 2517.7 | 2866 |
| deque | 2 — move, loop + erase | 3.190 | 16.877 | 0.860 | 2.851 | **24.007** | 1258.9 | 2103 |
| deque | 1 — copy, `remove_copy_if` | 3.188 | 18.052 | 2.630 | 2.987 | **27.257** | 2517.7 | 2866 |
| deque | 2 — move, `stable_partition` | 3.232 | 16.811 | 1.421 | 2.999 | **24.688** | 1258.9 | 2503 |
| deque | 2 — move, `remove_copy_if` + `remove_if` | 3.214 | 16.919 | 0.768 | 3.286 | **24.427** | 1258.9 | 1901 |
| deque | 2 — move, `partition` ¹ | 3.043 | 16.940 | 0.681 | 2.651 | **23.564** | 1258.9 | 1901 |

### Comparison with v0.25 (same computer, std::vector, 10 000 000 students)

v0.25 moved every student into two new containers (`passed` and `failed`)
and freed the base container.

| | Read | Sort | Split | Write | Total | Peak memory (MB) |
|---|---:|---:|---:|---:|---:|---:|
| v0.25 | 4.173 | 16.009 | 1.567 | 2.523 | 24.271 | 2827 |
| v1.0, strategy 1 (copy, loop) | 3.924 | 15.660 | 2.400 | 2.270 | 24.553 | 2969 |
| v1.0, strategy 2 with `remove_copy_if` + `remove_if` | 3.848 | 15.409 | 1.104 | 2.481 | 23.029 | 2557 |

### Comments on the results

**Strategy 1 vs strategy 2 – memory.** The task says strategy 1 wastes
memory. This is **correct**: after dividing, strategy 1 holds every student
twice (the base container plus a copy in `passed` or `failed`), so the
student containers need about twice as much memory – 3.5 GB instead of
1.3 GB for `std::vector` with 10 million students, 2.8 GB instead of 1.4 GB
for `std::list`. The peak memory of the whole program differs less
(for `std::vector` 2.9 GB vs 2.5 GB), because the peak is reached earlier,
while the file is read and the vector grows; with `std::list`, where nothing
is reallocated, the difference is larger (3.3 GB vs 1.6–2.2 GB).

**Strategy 2 written as a loop – depends completely on the container.**
- `std::list`: erasing a node is O(1), so the loop is fast (1.7 s for
  10 million) and is the fastest way to divide a list.
- `std::vector`: every `erase` shifts all students behind it. 100 000
  students already took 28 s, 1 million and 10 million had to be stopped
  (at this rate about 45 minutes and about three days). This is the "painful"
  deletion the task warns about.
- `std::deque`: fast here (0.86 s) only because the students were sorted by
  final grade, so all failed students are at the **front**, and a deque
  erases at its front without moving anything. Sorted by **name**, the failed
  students are spread through the container, and the same loop took 8.7 s
  for 100 000 students (vector 17.4 s, list 0.003 s).

**Algorithms instead of loops.**
- For `std::vector` and `std::deque` the algorithm versions of strategy 2
  are the fastest way to divide: `remove_copy_if` + `remove_if` divides
  10 million students in **1.10 s** with a vector (2.2× faster than the
  strategy 1 loop, and the vector loop of strategy 2 cannot even finish),
  because every student is moved exactly once and the container is cut with
  a single `erase`.
- `stable_partition` is slower than `remove_if` (1.85 s) because it needs a
  temporary buffer to keep the order. `partition` is the fastest (1.05 s) but
  scrambles the sorted order, so it is not suitable here.
- For strategy 1, `remove_copy_if` is as fast as the hand-written loop –
  the same work is done, the code is just shorter and clearer.
- For `std::list` the general algorithms are **slower** than the loop: they
  move the contents of the students from node to node, while the loop with
  `erase` only re-links nodes. For lists the member functions
  (`list::remove_if`, `list::splice`) are the right tools.

**The fastest combination: `std::vector` + strategy 2 with
`std::remove_copy_if` + `std::remove_if`** – 23.0 s in total for
10 million students, 1.10 s for dividing them and the least memory of the
vector versions. Compared with v0.25 on the same computer, dividing is
**30 % faster** (1.57 s → 1.10 s) and the program needs about 270 MB less
memory. `std::deque` divides even a little faster (0.77 s) but sorts more
slowly, so its total time is higher.

**Where the time goes.** Dividing is now only about 5 % of the total time.
Sorting takes about two thirds (15–17 s for 10 million students with vector
or deque, 23–25 s with list) and reading the file about one sixth.

## Results of earlier releases

Measured on another computer (Intel Core Ultra 9 185H, Linux virtual machine
with 2 cores and 4 GB RAM), sorted by final grade, 10 000 000 students:

| Release / container | Read | Sort | Split | Write | Total |
|---|---:|---:|---:|---:|---:|
| v0.2 – std::vector | 3.264 | 11.790 | 1.096 | 1.832 | 17.981 |
| v0.25 – std::vector | 3.106 | 11.563 | 1.001 | 2.295 | 17.966 |
| v0.25 – std::list | 2.682 | 25.902 | 8.390 | 10.508 | 47.483 |
| v0.25 – std::deque | 2.446 | 12.751 | 0.815 | 5.380 | 21.393 |

- **v0.2:** sorting was the slowest step; every step grew roughly in
  proportion to the number of students.
- **v0.25:** `std::vector` was the fastest container, `std::deque` close
  behind, `std::list` about 2.6× slower because its nodes are scattered in
  memory (many cache misses). Up to 100 000 students all three took less than
  a quarter of a second.

## Project structure

| File | Contents |
|---|---|
| `main.cpp` | creates `Application`, catches fatal errors |
| `Application.h/.cpp` | menu and dialogue with the user |
| `Person.h/.cpp` | `Person` class (rule of five, `>>`/`<<`, grade checks, fast line parser) |
| `Container.h` | `StudentContainer` (vector, list or deque) and helpers: sort, shrink, memory estimate |
| `Splitter.h/.cpp` | the six ways of dividing students into passed / failed |
| `StudentProcessor.h/.cpp` | sorting by name, surname or final grade |
| `StudentFile.h/.cpp` | reading and writing student files |
| `FileGenerator.h/.cpp` | generation of the test files |
| `Benchmark.h/.cpp` | timed pipeline read → sort → divide → write, result tables |
| `TablePrinter.h/.cpp` | formatted table output |
| `Exceptions.h` | the program's exception classes |
| `InputUtils.h`, `StringUtils.h/.cpp`, `Timer.h`, `Version.h` | safe input, natural string order, stopwatch, version |
| `Makefile`, `CMakeLists.txt` | build files (make for Unix, CMake for any OS) |
| `Students.txt` | small sample input file |

Generated data, output files, build folders and IDE files are excluded by
`.gitignore`, so the repository contains only source files.

## Exception handling

| Situation | Exception | What the program does |
|---|---|---|
| input file does not exist | `FileOpenError` | asks for another file name |
| output file cannot be created | `FileCreateError` | asks for another file name |
| read/write fails half-way | `FileIOError` | message, back to the menu |
| file has no valid student records | `DataError` | message, back to the menu |
| a line is malformed or a grade is outside 1..10 | `std::invalid_argument` | the line is skipped and counted |
| no homework results | `std::domain_error` | the line is skipped |
| index outside a vector (median) | `std::out_of_range` | message, back to the menu |
| not enough memory | `std::bad_alloc` | message; the file is skipped in a speed test |
| strategy 2 loop takes longer than 60 s | `SplitTooSlow` | the split is stopped and reported as "stopped" |
| keyboard input ends (Ctrl+D / Ctrl+Z) | `InputEnded` | the program exits cleanly |
