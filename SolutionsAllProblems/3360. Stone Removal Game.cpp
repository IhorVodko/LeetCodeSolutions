// problem : https://leetcode.com/problems/stone-removal-game/description/
// submission : https://leetcode.com/problems/stone-removal-game/submissions/2203839273
// solution post : https://leetcode.com/problems/stone-removal-game/solutions/8625571/simplanation-simple-explanation-by-cyber-t7fs

// Approach : Deterministic Turn-Threshold Bitmask Lookup
// Runtime : 0 ms, beats 100.00 %

// Complexity analysis
// let 'n' be the number of stones given
// Time :  O(1)
// Space : O(1)

// import std;

// #include <bitset>
// #include <ios>
// #include <iostream>

namespace {

constexpr auto kMaxStoneCnt{50uz}; 
// Precomputed Alice win outcomes for each initial stone count (50 down to 0).
constexpr auto kWinnerMask{std::bitset<kMaxStoneCnt + 1uz>{
    // [49, 50] stones: Bob fails turn 8 (needs 3 stones).
    "11"
    // [45, 48] stones: Alice fails turn 7 (needs 4 stones).
    "0000"
    // [40, 44] stones: Bob fails turn 6 (needs 5 stones).
    "11111"
    // [34, 39] stones: Alice fails turn 5 (needs 6 stones).
    "000000"
    // [27, 33] stones: Bob fails turn 4 (needs 7 stones).
    "1111111"
    // [19, 26] stones: Alice fails turn 3 (needs 8 stones).
    "00000000"
    // [10, 18] stones: Bob fails turn 2 (needs 9 stones).
    "111111111"
    // [0, 9] stones: Alice fails turn 1 (needs 10 stones).
    "0000000000"
}};

// Optimize standard I/O stream operations performance.
[[maybe_unused]]
auto const fastIOInit{
    [] {
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);
        return 0;
    } ()
};

} // namespace 

class Solution final {
public:
    [[nodiscard]]
    static auto canAliceWin(int totStones_) -> bool; 
};

auto Solution::canAliceWin(int totStones_) -> bool {
    // 1. Check if the starting stone count forces Bob to fail a turn.
    auto const isAliceWinner{kWinnerMask.test(totStones_)};

    return isAliceWinner;
}
