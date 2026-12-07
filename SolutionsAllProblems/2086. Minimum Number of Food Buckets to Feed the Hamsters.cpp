// problem : https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/description
// submission : https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/submissions/2211770765
// solution post : https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/solutions/8638057/
//  simplanation-simple-explanation-by-cyber-i7ck

// Approach : Greedy Right-First Bucket Placement
// Runtime : 0 ms, beats 100.00 %

// Complexity analysis
// let 'n' be the count of positions (string length)
// Time :  O(n)
// Space : O(1)

// import std;

#include <ios>
#include <iostream>
#include <iterator>
#include <string_view>

namespace {

auto constexpr kEmptyPos{'.'};
auto constexpr kNoSolution{-1};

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
    static auto minimumBuckets(std::string_view const positions_) -> int;
};

auto Solution::minimumBuckets(std::string_view const positions_) -> int {
    auto const totPos{std::ssize(positions_)};
    auto foodCnt{0};

    // 1. Scan positions left to right to feed every uncovered hamster.
    for(auto idx{0}, step{1}; idx < totPos; idx += step) {
        step = 1;

        // 2. Skip empty spots since no hamster needs feeding here.
        if(positions_[idx] == kEmptyPos) {
            continue;
        }

        if(idx + 1 < totPos && positions_[idx + 1] == kEmptyPos) {
            // 3. Place bucket right to also feed a hamster two spots ahead.
            ++foodCnt;
            // Jump past the placed bucket and the neighbor it now feeds.
            step = 3;
        } else if(idx >= 1 && positions_[idx - 1] == kEmptyPos) {
            // 4. Fall back to a left bucket when right placement is blocked.
            ++foodCnt;
        } else {
            // 5. Hamster has no adjacent empty spot; feeding is impossible.
            return kNoSolution;
        }
    }

    // All hamsters are fed using the minimum number of buckets.
    return foodCnt;
}
