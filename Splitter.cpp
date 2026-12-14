#include "Splitter.h"
#include "Exceptions.h"
#include "StudentProcessor.h"
#include "Timer.h"

#include <algorithm>
#include <iterator>
#include <utility>

const char* toString(SplitStrategy s) {
    switch (s) {
        case SplitStrategy::CopyLoop:            return "1: copy, loop";
        case SplitStrategy::MoveLoop:            return "2: move, loop + erase";
        case SplitStrategy::CopyAlgorithm:       return "1: copy, remove_copy_if";
        case SplitStrategy::MoveStablePartition: return "2: move, stable_partition";
        case SplitStrategy::MoveRemoveIf:        return "2: move, remove_copy_if + remove_if";
        default:                                 return "2: move, partition";
    }
}

const char* describe(SplitStrategy s) {
    switch (s) {
        case SplitStrategy::CopyLoop:
            return "Strategy 1: copy every student into new \"passed\" / \"failed\" containers (for-loop)";
        case SplitStrategy::MoveLoop:
            return "Strategy 2: move failed students out and erase them from the base container (loop)";
        case SplitStrategy::CopyAlgorithm:
            return "Strategy 1 with algorithms: std::remove_copy_if";
        case SplitStrategy::MoveStablePartition:
            return "Strategy 2 with algorithms: std::stable_partition + std::move + erase";
        case SplitStrategy::MoveRemoveIf:
            return "Strategy 2 with algorithms: std::remove_copy_if + std::remove_if (erase-remove)";
        default:
            return "Strategy 2 with algorithms: std::partition + std::move + erase (order of students is not kept)";
    }
}

void Splitter::split(SplitStrategy strategy, StudentContainer& base,
                     StudentContainer& passed, StudentContainer& failed,
                     GradeMethod method) {
    switch (strategy) {
        case SplitStrategy::CopyLoop:            copyLoop(base, passed, failed, method); break;
        case SplitStrategy::MoveLoop:            moveLoop(base, failed, method); break;
        case SplitStrategy::CopyAlgorithm:       copyAlgorithm(base, passed, failed, method); break;
        case SplitStrategy::MoveStablePartition: moveStablePartition(base, failed, method); break;
        case SplitStrategy::MoveRemoveIf:        moveRemoveIf(base, failed, method); break;
        case SplitStrategy::MovePartition:       movePartition(base, failed, method); break;
    }
}

// ---------------------------------------------------------------- strategy 1

// Every student is copied; `base` keeps all of them.
void Splitter::copyLoop(StudentContainer& base, StudentContainer& passed,
                        StudentContainer& failed, GradeMethod method) {
    for (const Person& p : base) {
        if (StudentProcessor::isPassed(p, method)) passed.push_back(p);
        else                                       failed.push_back(p);
    }
}

// The same with std::remove_copy_if: "copy everything except the failed ones"
// gives the passed group, and the other way round.
void Splitter::copyAlgorithm(StudentContainer& base, StudentContainer& passed,
                             StudentContainer& failed, GradeMethod method) {
    auto isPassed = [method](const Person& p) { return StudentProcessor::isPassed(p, method); };
    auto isFailed = [method](const Person& p) { return !StudentProcessor::isPassed(p, method); };
    std::remove_copy_if(base.begin(), base.end(), std::back_inserter(passed), isFailed);
    std::remove_copy_if(base.begin(), base.end(), std::back_inserter(failed), isPassed);
}

// ---------------------------------------------------------------- strategy 2

// The straightforward version: walk through the container, move each failed
// student into `failed` and erase it from `base` at once. For std::list an
// erase is cheap; for std::vector every erase shifts all following students.
void Splitter::moveLoop(StudentContainer& base, StudentContainer& failed, GradeMethod method) {
    Timer timer;
    std::size_t steps = 0;
    for (auto it = base.begin(); it != base.end();) {
        if (!StudentProcessor::isPassed(*it, method)) {
            failed.push_back(std::move(*it));
            it = base.erase(it);
        } else {
            ++it;
        }
        if (++steps % 64 == 0 && timer.elapsed() > kTimeLimit)
            throw SplitTooSlow(kTimeLimit);
    }
    shrinkStudents(base);
}

// std::stable_partition puts the passed students first and the failed ones
// after them, keeping the order of both groups. The failed part is then moved
// into `failed` and erased in ONE call instead of one erase per student.
void Splitter::moveStablePartition(StudentContainer& base, StudentContainer& failed,
                                   GradeMethod method) {
    auto isPassed = [method](const Person& p) { return StudentProcessor::isPassed(p, method); };
    auto firstFailed = std::stable_partition(base.begin(), base.end(), isPassed);
    std::move(firstFailed, base.end(), std::back_inserter(failed));
    base.erase(firstFailed, base.end());
    shrinkStudents(base);
}

// The erase-remove idiom: std::remove_copy_if moves the failed students out
// (move_iterator), then std::remove_if packs the passed students together at
// the front and one erase cuts off the rest. Moving a Person keeps its final
// grades, so the predicate still works on the moved-from students.
void Splitter::moveRemoveIf(StudentContainer& base, StudentContainer& failed,
                            GradeMethod method) {
    auto isPassed = [method](const Person& p) { return StudentProcessor::isPassed(p, method); };
    auto isFailed = [method](const Person& p) { return !StudentProcessor::isPassed(p, method); };
    std::remove_copy_if(std::make_move_iterator(base.begin()), std::make_move_iterator(base.end()),
                        std::back_inserter(failed), isPassed);
    base.erase(std::remove_if(base.begin(), base.end(), isFailed), base.end());
    shrinkStudents(base);
}

// Like moveStablePartition but with std::partition, which swaps elements
// instead of keeping their order: less work, but the sorted order is lost.
void Splitter::movePartition(StudentContainer& base, StudentContainer& failed,
                             GradeMethod method) {
    auto isPassed = [method](const Person& p) { return StudentProcessor::isPassed(p, method); };
    auto firstFailed = std::partition(base.begin(), base.end(), isPassed);
    std::move(firstFailed, base.end(), std::back_inserter(failed));
    base.erase(firstFailed, base.end());
    shrinkStudents(base);
}
