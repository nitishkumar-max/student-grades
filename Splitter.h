#ifndef SPLITTER_H
#define SPLITTER_H

#include "Container.h"
#include "Person.h"

// How the students are divided into "passed" (final >= 5.0) and "failed".
//
// Strategy 1 - copy: the base container keeps all students, every student is
//              copied into one of two new containers, "passed" or "failed".
// Strategy 2 - move: failed students are moved into one new container
//              "failed" and removed from the base container, which then
//              holds only the passed students and is shrunk to its new size.
//
// Each strategy exists as a hand-written loop (v1.0 menu items 1 and 2) and
// as versions built from <algorithm> functions (items 3 to 6).
enum class SplitStrategy {
    CopyLoop = 1,          // strategy 1, for-loop + push_back (copies)
    MoveLoop,              // strategy 2, loop + push_back(move) + erase
    CopyAlgorithm,         // strategy 1, std::remove_copy_if (twice)
    MoveStablePartition,   // strategy 2, std::stable_partition + std::move + erase
    MoveRemoveIf,          // strategy 2, std::remove_copy_if + std::remove_if + erase
    MovePartition          // strategy 2, std::partition + std::move + erase (order not kept)
};

inline constexpr int kStrategyCount = 6;

const char* toString(SplitStrategy s);        // short name for tables
const char* describe(SplitStrategy s);        // one line for the menu

// True for the strategies that keep the base container intact (strategy 1).
inline bool keepsBase(SplitStrategy s) {
    return s == SplitStrategy::CopyLoop || s == SplitStrategy::CopyAlgorithm;
}

class Splitter {
public:
    // The hand-written strategy 2 loop on a std::vector erases from the
    // middle of the container again and again (O(n^2) moves). It is stopped
    // with SplitTooSlow after this many seconds.
    static constexpr double kTimeLimit = 60.0;

    // Divides `base` according to the strategy.
    //  - strategy 1 (copy): `base` is unchanged, `passed` and `failed` are filled;
    //  - strategy 2 (move): `failed` is filled, `base` keeps only the passed
    //    students and `passed` stays empty.
    // Throws SplitTooSlow (MoveLoop only) when kTimeLimit is exceeded.
    static void split(SplitStrategy strategy, StudentContainer& base,
                      StudentContainer& passed, StudentContainer& failed,
                      GradeMethod method);

private:
    static void copyLoop(StudentContainer& base, StudentContainer& passed,
                         StudentContainer& failed, GradeMethod method);
    static void moveLoop(StudentContainer& base, StudentContainer& failed, GradeMethod method);
    static void copyAlgorithm(StudentContainer& base, StudentContainer& passed,
                              StudentContainer& failed, GradeMethod method);
    static void moveStablePartition(StudentContainer& base, StudentContainer& failed,
                                    GradeMethod method);
    static void moveRemoveIf(StudentContainer& base, StudentContainer& failed,
                             GradeMethod method);
    static void movePartition(StudentContainer& base, StudentContainer& failed,
                              GradeMethod method);
};

#endif
