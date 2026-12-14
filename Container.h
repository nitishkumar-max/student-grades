#ifndef CONTAINER_H
#define CONTAINER_H

// The one place that decides which container holds the students.
// Everything else in the program uses only StudentContainer.
//
// Chosen at compile time:
//   (nothing)                     -> std::vector
//   -DSTUDENT_CONTAINER_LIST      -> std::list
//   -DSTUDENT_CONTAINER_DEQUE     -> std::deque

#include "Person.h"

#include <algorithm>
#include <cstddef>
#include <string>

#if defined(STUDENT_CONTAINER_LIST)
  #include <list>
  using StudentContainer = std::list<Person>;
  inline constexpr const char* kContainerName = "std::list";
#elif defined(STUDENT_CONTAINER_DEQUE)
  #include <deque>
  using StudentContainer = std::deque<Person>;
  inline constexpr const char* kContainerName = "std::deque";
#else
  #include <vector>
  using StudentContainer = std::vector<Person>;
  inline constexpr const char* kContainerName = "std::vector";
#endif

// Only std::vector can reserve memory in advance.
inline void reserveStudents(StudentContainer& students, std::size_t count) {
#if defined(STUDENT_CONTAINER_LIST) || defined(STUDENT_CONTAINER_DEQUE)
    (void)students;
    (void)count;
#else
    students.reserve(count);
#endif
}

// std::sort needs random-access iterators, which std::list does not have:
// it has its own member function sort().
template <typename Compare>
void sortStudents(StudentContainer& students, Compare comp) {
#if defined(STUDENT_CONTAINER_LIST)
    students.sort(comp);
#else
    std::sort(students.begin(), students.end(), comp);
#endif
}

// Frees the memory too (clear() alone keeps a vector's capacity).
inline void releaseStudents(StudentContainer& students) {
    StudentContainer().swap(students);
}

// After elements were removed: gives unused memory back. std::vector and
// std::deque keep their old capacity after erase(), std::list frees each
// node at once, so it needs nothing.
inline void shrinkStudents(StudentContainer& students) {
#if defined(STUDENT_CONTAINER_LIST)
    (void)students;
#else
    students.shrink_to_fit();
#endif
}

// Approximate number of bytes a container of students occupies: the space
// for the Person objects themselves (for std::vector its whole capacity, for
// std::list also two pointers per node) plus the memory each student owns on
// the heap (homework vector, and names too long for the short-string buffer).
// Allocator bookkeeping is not counted, so real usage is somewhat higher.
inline std::size_t containerBytes(const StudentContainer& students) {
    auto stringBytes = [](const std::string& s) -> std::size_t {
        return s.capacity() > 15 ? s.capacity() + 1 : 0;
    };
    std::size_t bytes = 0;
#if defined(STUDENT_CONTAINER_LIST)
    bytes = students.size() * (sizeof(Person) + 2 * sizeof(void*));
#elif defined(STUDENT_CONTAINER_DEQUE)
    bytes = students.size() * sizeof(Person);
#else
    bytes = students.capacity() * sizeof(Person);
#endif
    for (const Person& p : students)
        bytes += p.homework().capacity() * sizeof(int) + stringBytes(p.name()) +
                 stringBytes(p.surname());
    return bytes;
}

#endif
