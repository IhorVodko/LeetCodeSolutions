// problem : https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/description/
// submission : https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/submissions/2218521054
// solution post : https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/solutions/8650251/
//    simplanation-simple-explanation-by-cyber-kl5q

// Approach : Maximal Non-Decreasing Subarray Partitioning & Adjacent Pair Bridging
// Runtime : 16 ms, beats 84.50 %

// Complexity analysis
// let 'n' be the count of numbers 
// Time :  O(n)
// Space : O(1)

// import std;

#include <algorithm>
#include <functional>
#include <ios>
#include <iostream>
#include <ranges>
#include <vector>

#include <cstddef>

namespace rs = std::ranges;
namespace vs = std::views;

using std::ptrdiff_t;

namespace {

constexpr auto kReplacementLen{1z};
// Bridging across a drop requires a non-decreasing subarray of length at least 2.
constexpr auto kMinBridgeableLen{2z};

// Optimize standard I/O stream operations performance.
[[maybe_unused]]
auto const fastIOInit{
    [] {
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);
        return 0;
    } ()
};

}  // namespace

class Solution {
public:
    [[nodiscard]]
    static auto longestSubarray(std::vector<int> const & nums_) -> int;
};

auto Solution::longestSubarray(std::vector<int> const & nums_) -> int {
    // 1. Entire array is already non-decreasing; no replacement is needed.
    if (rs::is_sorted(nums_)) {
        return static_cast<int>(rs::ssize(nums_));
    }

    // Find best length from two adjacent non-decreasing subarrays with one replacement.
    auto const calcMergedLen{[] (
        auto const & leftSubarr_,
        auto const & rightSubarr_
    ) -> ptrdiff_t {
        auto const leftLen{rs::ssize(leftSubarr_)};
        auto const rightLen{rs::ssize(rightSubarr_)};

        // 1. Test bridging by editing the left non-decreasing subarray's tail.
        auto const isLeftTailReplaceable{
            leftLen >= kMinBridgeableLen
            && leftSubarr_[leftLen - 2z] <= rightSubarr_.front()
        };

        // 2. Test bridging by editing the right non-decreasing subarray's head.
        const auto isRightHeadReplaceable{
            rightLen >= kMinBridgeableLen
            && leftSubarr_.back() <= rightSubarr_[1uz]
        };

        // 3. Merge both non-decreasing subarrays if either replacement fixes the drop.
        if (isLeftTailReplaceable || isRightHeadReplaceable) {
            return leftLen + rightLen;
        }

        // 4. Unbridgeable drop: extend the longer non-decreasing subarray by one.
        return std::max(leftLen, rightLen) + kReplacementLen;
    }};

    auto const maxSubarrLen{rs::max(
        nums_ |
        // 2. Split into maximal non-decreasing subarrays
        vs::chunk_by(rs::less_equal{}) |
        // 3. Evaluate adjacent pairs.
        vs::pairwise_transform(calcMergedLen)
    )};

    return static_cast<int>(maxSubarrLen);
}
