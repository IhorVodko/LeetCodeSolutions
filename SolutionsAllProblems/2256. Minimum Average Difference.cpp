// problem : https://leetcode.com/problems/minimum-average-difference/description/
// submission : https://leetcode.com/problems/minimum-average-difference/submissions/2212364422
// solution post : https://leetcode.com/problems/minimum-average-difference/solutions/8639121/simplanation-simple-explanation-by-cyber-wxa7

// Approach : Running Prefix–Suffix Partition (O(1) Space)
// Runtime : 3 ms, beats 77.09 %

// Complexity analysis
// let 'n' be the count of numbers
// Time :  O(n)
// Space : O(1)

// import std;

#include <algorithm>
#include <functional>
#include <limits>
#include <ios>
#include <iostream>
#include <ranges>
#include <utility>
#include <vector>

#include <cstdlib>

namespace rs = std::ranges;
namespace vs = std::views;

namespace {

// Sentinel difference larger than any possible average difference.
auto constexpr kMaxLLVal{std::numeric_limits<long long>::max()};

// Tracks running prefix/suffix partitions and the best split found.
struct MinAvgDiffState final {
    long long mPrefSum{};
    long long mPrefNumCnt{};
    long long mPostSum{};
    long long mPostNumCnt{};
    long long mDiff{kMaxLLVal};
    long long mSplitIdx{-1ll};
};

// Advances the split point one element right per fold step.
auto constexpr updateMinAvgDiffState{[] (
    MinAvgDiffState && minAvgDiffState_,
    int const num_
) -> MinAvgDiffState && {
    auto & [
        prefSum, prefNumCnt, postSum, postNumCnt, minAvgDiff, minAvgDiffIdx
    ]{minAvgDiffState_};

    // 1. Extend prefix with current element to compute its floored average.
    prefSum += num_;
    ++prefNumCnt;

    auto const prefAvg{prefSum / prefNumCnt};

    // 2. Shrink suffix by current element; an empty suffix averages to 0.
    postSum -= num_;
    --postNumCnt;

    auto const postAvg{postNumCnt == 0ll ? 0ll : (postSum / postNumCnt)};
    auto const currAvgDiff{std::abs(prefAvg - postAvg)};

    // 3. Update on strict improvement so ties favor the smallest index.
    if(currAvgDiff < minAvgDiff) {
        minAvgDiff = currAvgDiff;
        minAvgDiffIdx = prefNumCnt - 1ll;
    }

    return std::move(minAvgDiffState_);
}};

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
    static auto minimumAverageDifference(std::vector<int> const & nums_) -> int;
};

auto Solution::minimumAverageDifference(std::vector<int> const & nums_) -> int {
    // Guard against empty input with no valid split.
    if(nums_.empty()) {
        return {};
    }

    // 1. Seed the suffix with the full array sum and count.
    auto const postSum{rs::fold_left(nums_, 0ll, std::plus{})};
    auto const postNumCnt{static_cast<long long>(nums_.size())};

    // 2. Sweep every split index left to right via state folding.
    auto const minAvgDiffState{rs::fold_left(
        nums_,
        MinAvgDiffState{.mPostSum = postSum, .mPostNumCnt = postNumCnt},
        updateMinAvgDiffState
    )};

    return static_cast<int>(minAvgDiffState.mSplitIdx);
}
