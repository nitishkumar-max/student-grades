#ifndef STUDENT_PROCESSOR_H
#define STUDENT_PROCESSOR_H

#include "Container.h"
#include "Person.h"

enum class SortKey { Name, Surname, FinalGrade };

const char* toString(SortKey key);
const char* toString(GradeMethod method);

// Sorting of a student container (splitting is done by Splitter).
class StudentProcessor {
public:
    // A student with a final grade below this is "failed", otherwise "passed".
    static constexpr double kPassMark = 5.0;

    static bool isPassed(const Person& p, GradeMethod method) {
        return p.finalGrade(method) >= kPassMark;
    }

    static void sort(StudentContainer& students, SortKey key, GradeMethod method);
};

#endif
