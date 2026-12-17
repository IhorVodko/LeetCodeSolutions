// problem : https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/description
// submission : https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/submissions/2219247133
// solution post : https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/solutions/8651604/
//  simplanation-simple-explanation-by-cyber-jbdl

// Approach : Approach : One-Pass Difference Subarray Sliding Window with Early Pruning
// Runtime : 13 ms, beats 80.00 %

// Complexity analysis
// let 'n' be the input array length
// Time :  O(n)
// Space : O(1)

// import std;

#include <algorithm>
#include <ios>
#include <iostream>
#include <iterator>
#include <ranges>
#include <utility>
#include <vector>

namespace rs = std::ranges;
namespace vs = std::views;

namespace {

constexpr auto kInitialPairSz{2};
constexpr auto kMinSubarrLen{3};
// Extending an edge diff by 1 adds 2 elements to the arithmetic subarray.
constexpr auto kExtendedSubarrLen{2};
// Replacing two adjacent diffs with one equal pair forms a 3-element bridge.
constexpr auto kBridgeLen{3};

// Maximal subarray of equal consecutive differences.
struct DiffSubarr final {
    int mDiffVal{};
    int mSz{};
};

// Last 3 diff subarrays; enough to test merges across the middle boundary.
struct DiffSubarrWndw final {
    DiffSubarr mPrev3rdDiffSubarr{};
    DiffSubarr mPrev2ndDiffSubarr{};
    DiffSubarr mPrev1stDiffSubarr{};
    int mMaxDiffSubarrLen{kMinSubarrLen};
};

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

class Solution final {
public:
    // Returns max arithmetic subarray length after changing at most one element.
    [[nodiscard]]
    static auto longestArithmetic(std::vector<int> const & nums_) -> int;

private:
    // Computes merged length when editing between the middle two diff subarrays
    // joins outer neighbors; returns 0 if neither side can attach.
    [[nodiscard]]
    static auto CalcMergedSubarrLen(
        DiffSubarr const & prev3rdDiffSubarr_,
        DiffSubarr const & prev2ndDiffSubarr_,
        DiffSubarr const & prev1stDiffSubarr_,
        DiffSubarr const & currDiffSubarr_
    ) noexcept -> int;

    // Updates best length from extending the incoming diff subarray and merging
    // across the middle boundary, then shifts the 3-subarray window forward.
    static auto AdvanceDiffSubarrWndw(
        DiffSubarrWndw & diffSubarrWndw_,
        DiffSubarr const & currDiffSubarr__,
        int const totNums_
    ) noexcept -> void;
};

// Returns max arithmetic subarray length after changing at most one element.
auto Solution::longestArithmetic(std::vector<int> const & nums_) -> int {
    auto const totNums{static_cast<int>(std::ssize(nums_))};

    // 1. Any sequence of 3 or fewer elements is made arithmetic in at most 1 edit.
    if(totNums <= kMinSubarrLen) {
        return totNums;
    }

    // 2. Start tracking the active diff subarray from the first adjacent pair.
    auto diffSubarrWndw{DiffSubarrWndw{}};
    auto prevNum{nums_[1]};
    auto targetDiff{prevNum - nums_[0]};
    auto diffCnt{1};
    auto diffProcessedCnt{0};
    auto const totDiffs{totNums - 1};

    // 3. Stream remaining diffs and group consecutive equal steps into subarrays.
    for(auto const currNum : nums_ | vs::drop(kInitialPairSz)) {
        auto const currDiff{currNum - prevNum};

        prevNum = currNum;

        if(currDiff == targetDiff) {
            ++diffCnt;
            continue;
        }

        // 4. Close the finished subarray and test single-subarray extension and merges.
        AdvanceDiffSubarrWndw(
            diffSubarrWndw, DiffSubarr{targetDiff, diffCnt}, totNums
        );

        diffProcessedCnt += diffCnt;

        // 5. Stop early if the window plus remaining diffs cannot beat the best.
        auto const remainingDiffCnt{totDiffs - diffProcessedCnt};
        auto const diffSubarrWndwTotDiffs{
            diffSubarrWndw.mPrev3rdDiffSubarr.mSz +
            diffSubarrWndw.mPrev2ndDiffSubarr.mSz +
            diffSubarrWndw.mPrev1stDiffSubarr.mSz
        };

        if( auto const maxPossibleSubarrLen{diffSubarrWndwTotDiffs + remainingDiffCnt + 1};
            maxPossibleSubarrLen <= diffSubarrWndw.mMaxDiffSubarrLen
        ) {
            return diffSubarrWndw.mMaxDiffSubarrLen;
        }

        targetDiff = currDiff;
        diffCnt = 1;
    }

    // 6. Flush the last real subarray, then a sentinel to test the final boundary.
    AdvanceDiffSubarrWndw(
        diffSubarrWndw, DiffSubarr{targetDiff, diffCnt}, totNums
    );
    AdvanceDiffSubarrWndw(diffSubarrWndw, DiffSubarr{}, totNums);
    
    return diffSubarrWndw.mMaxDiffSubarrLen;
}

// Computes merged length when editing between the middle two diff subarrays
// joins outer neighbors; returns 0 if neither side can attach.
auto Solution::CalcMergedSubarrLen(
    DiffSubarr const & prev3rdDiffSubarr_,
    DiffSubarr const & prev2ndDiffSubarr_,
    DiffSubarr const & prev1stDiffSubarr_,
    DiffSubarr const & currDiffSubarr_
) noexcept -> int {
    // Need two adjacent subarrays to form a modifiable boundary between them.
    if(prev2ndDiffSubarr_.mSz == 0 || prev1stDiffSubarr_.mSz == 0) {
        return 0;
    }

    // Editing the element between two subarrays preserves its two-diff sum.
    auto const combDiff{prev2ndDiffSubarr_.mDiffVal + prev1stDiffSubarr_.mDiffVal};

    // Outer subarrays join when the inner one has size 1 and 2*outerDiff == sum.
    auto const isLeftExtendable{
        prev2ndDiffSubarr_.mSz == 1 &&
        prev3rdDiffSubarr_.mSz > 0 &&
        prev3rdDiffSubarr_.mDiffVal * 2  == combDiff
    };
    auto const isRightExtendable{
        prev1stDiffSubarr_.mSz == 1 &&
        currDiffSubarr_.mSz > 0 &&
        currDiffSubarr_.mDiffVal * 2 == combDiff
    };

    // Without either outer subarray, a bridge has length 3 (already the floor).
    if(!isLeftExtendable && !isRightExtendable) {
        return 0;
    }

    auto const leftExtensionLen{isLeftExtendable ? prev3rdDiffSubarr_.mSz : 0};
    auto const rightExtensionLen{isRightExtendable ? currDiffSubarr_.mSz : 0};

    return leftExtensionLen + kBridgeLen + rightExtensionLen;
}

// Updates best length from extending the incoming diff subarray and merging
// across the middle boundary, then shifts the 3-subarray window forward.
auto  Solution::AdvanceDiffSubarrWndw(
    DiffSubarrWndw & diffSubarrWndw_,
    DiffSubarr const & currDiffSubarr__,
    int const totNums_
) noexcept -> void {
    // Extending one subarray past an edge cannot exceed the original array length.
    auto const extendedLen{currDiffSubarr__.mSz > 0 ?
        rs::min(totNums_, currDiffSubarr__.mSz + kExtendedSubarrLen) : 0
    };

    auto & [prev3rdDiffSubarr, prev2ndDiffSubarr, mPrev1stDiffSubarr, maxDiffSubarrLen]{
        diffSubarrWndw_
    };

    // Test bridging the middle two subarrays with their left and right neighbors.
    auto const mergedSubarrLen{CalcMergedSubarrLen(
        prev3rdDiffSubarr,
        prev2ndDiffSubarr,
        mPrev1stDiffSubarr,
        currDiffSubarr__
    )};

    maxDiffSubarrLen = rs::max(maxDiffSubarrLen, rs::max(extendedLen, mergedSubarrLen));

    // Slide the 3-subarray window forward for the next subarray boundary.
    prev3rdDiffSubarr = std::exchange(prev2ndDiffSubarr, mPrev1stDiffSubarr);
    mPrev1stDiffSubarr = currDiffSubarr__;
}
