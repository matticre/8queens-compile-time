#pragma once

#include "solution.hpp"

void RunTests() {

    // Position test
    static_assert(Queen{{1, 1}}.can_take({1, 2}));  // same row
    static_assert(Queen{{1, 1}}.can_take({2, 1}));  // same column
    static_assert(Queen{{1, 1}}.can_take({2, 2}));  // diagonal (down-right)
    static_assert(Queen{{1, 1}}.can_take({0, 0}));  // diagonal (up-left)
    static_assert(Queen{{1, 1}}.can_take({2, 0}));  // diagonal (down-left)
    static_assert(Queen{{1, 1}}.can_take({0, 2}));  // diagonal (up-right)

    static_assert(Queen{{1, 1}}.can_take({1, 2}));  // same row (right)
    static_assert(Queen{{1, 1}}.can_take({2, 2}));  // diagonal (down-right)
    static_assert(Queen{{1, 1}}.can_take({2, 1}));  // same column (down)
    static_assert(Queen{{1, 1}}.can_take({2, 0}));  // diagonal (down-left)
    static_assert(Queen{{1, 1}}.can_take({1, 0}));  // same row (left)
    static_assert(Queen{{1, 1}}.can_take({0, 0}));  // diagonal (up-left)
    static_assert(Queen{{1, 1}}.can_take({0, 1}));  // same column (up)
    static_assert(Queen{{1, 1}}.can_take({0, 2}));  // diagonal (up-right)

    static_assert(!Queen{{1, 1}}.can_take({3, 0}));
    static_assert(!Queen{{1, 1}}.can_take({3, 2}));
    static_assert(!Queen{{1, 1}}.can_take({2, 3}));
    static_assert(!Queen{{1, 1}}.can_take({0, 3}));

    // Declaration test
    static_assert(Solution<ArraySolution<3>>);
    static_assert(Solution<VectorSolution>);

    static_assert(find_n_queens_solutions<8>().size() == 92);
}
