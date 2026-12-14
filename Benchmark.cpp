#include "Benchmark.h"
#include "Container.h"
#include "Exceptions.h"
#include "StudentFile.h"
#include "Timer.h"

#include <iomanip>

namespace {
double megabytes(std::size_t bytes) { return static_cast<double>(bytes) / (1024.0 * 1024.0); }
}  // namespace

std::string Benchmark::outputName(const std::string& inputPath, const std::string& suffix) {
    std::size_t slash = inputPath.find_last_of("/\\");
    std::size_t dot = inputPath.find_last_of('.');
    bool hasExtension = dot != std::string::npos && (slash == std::string::npos || dot > slash);
    std::string stem = hasExtension ? inputPath.substr(0, dot) : inputPath;
    return stem + "_" + suffix + ".txt";
}

PipelineResult Benchmark::run(const std::string& path, GradeMethod method, SortKey key,
                              SplitStrategy strategy) {
    PipelineResult r;
    r.file = path;
    r.strategy = strategy;

    Timer total;
    Timer step;

    StudentContainer students;
    r.skippedLines = StudentFile::read(path, students, method);
    r.students = students.size();
    r.read = step.elapsed();
    r.memoryBefore = megabytes(containerBytes(students));

    step.restart();
    StudentProcessor::sort(students, key, method);
    r.sort = step.elapsed();

    step.restart();
    StudentContainer passed, failed;
    try {
        Splitter::split(strategy, students, passed, failed, method);
    } catch (const SplitTooSlow&) {
        r.split = step.elapsed();
        r.stopped = true;
        r.total = total.elapsed();
        return r;
    }
    r.split = step.elapsed();
    r.memoryAfter = megabytes(containerBytes(students) + containerBytes(passed) +
                              containerBytes(failed));

    // Strategy 1 fills `passed`; strategy 2 leaves the passed students in
    // the base container.
    const StudentContainer& passedGroup = keepsBase(strategy) ? passed : students;
    r.passed = passedGroup.size();
    r.failed = failed.size();

    step.restart();
    StudentFile::write(outputName(path, "passed"), passedGroup, method);
    StudentFile::write(outputName(path, "failed"), failed, method);
    r.write = step.elapsed();

    r.total = total.elapsed();
    return r;
}

void Benchmark::printDetails(std::ostream& os, const PipelineResult& r) {
    os << std::fixed << std::setprecision(3)
       << "\nFile: " << r.file << "  (container: " << kContainerName << ")\n"
       << "  Split: " << describe(r.strategy) << "\n";
    if (r.stopped) {
        os << "  Students: " << r.students << "\n"
           << "  Read file:        " << r.read << " s\n"
           << "  Sort:             " << r.sort << " s\n"
           << "  Split in two:     stopped after " << r.split << " s (too slow)\n";
        return;
    }
    os << "  Students: " << r.students << "  (passed " << r.passed << ", failed " << r.failed;
    if (r.skippedLines) os << ", " << r.skippedLines << " invalid lines skipped";
    os << ")\n"
       << "  Read file:        " << r.read << " s\n"
       << "  Sort:             " << r.sort << " s\n"
       << "  Split in two:     " << r.split << " s\n"
       << "  Write two files:  " << r.write << " s\n"
       << "  Total:            " << r.total << " s\n"
       << std::setprecision(1)
       << "  Memory of student containers: " << r.memoryBefore << " MB before the split, "
       << r.memoryAfter << " MB after it\n"
       << "Output: " << outputName(r.file, "passed") << ", "
       << outputName(r.file, "failed") << "\n";
}

void Benchmark::printTable(std::ostream& os, const std::vector<PipelineResult>& results,
                           GradeMethod method, SortKey key) {
    os << "\nContainer: " << kContainerName << ", final grade: " << toString(method)
       << ", sorted by: " << toString(key) << " (times in seconds, memory in MB)\n\n"
       << "| Strategy | Students | Read | Sort | Split | Write | Total | Memory after split |\n"
       << "|----------|---------:|-----:|-----:|------:|------:|------:|-------------------:|\n";
    for (const PipelineResult& r : results) {
        os << std::fixed << std::setprecision(3) << "| " << toString(r.strategy) << " | "
           << r.students << " | " << r.read << " | " << r.sort << " | ";
        if (r.stopped) {
            os << "> " << std::setprecision(0) << Splitter::kTimeLimit << " (stopped) | - | - | - |\n";
            continue;
        }
        os << r.split << " | " << r.write << " | " << r.total << " | " << std::setprecision(1)
           << r.memoryAfter << " |\n";
    }
}
