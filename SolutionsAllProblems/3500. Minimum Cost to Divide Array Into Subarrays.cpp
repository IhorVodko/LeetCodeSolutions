// problem : https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/description
// submission : https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/submissions/2219867550
// solution post : https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/solutions/8652584/
//    simplanation-simple-explanation-by-cyber-8krs

// Approach : 1D Dynamic Programming with Future-Cost Trick & Monotonic Convex Hull Trick
// Runtime : 1 ms, beats 100.00 %

// Complexity analysis
// let 'n' be the input array length
// Time :  O(n)
// Space : O(n)

#include <algorithm>
#include <deque>
#include <functional>
#include <ios>
#include <iostream>
#include <ranges>
#include <vector>

#include <cstddef>

namespace rs = std::ranges;
namespace vs = std::views;

namespace {

auto constexpr kTotPointsToCheckSLope{2uz};
auto constexpr kSecondPointIdx{1uz};

// Lower convex hull vertex: prefix cost sum and min DP cost.
struct HullPoint final {
    long long mPrefCost{};
    long long mMinDpCost{};
};

struct NumData {
    long long mNum{};
    long long mCost{};
};

auto constexpr buildNumData{[] (
    long long const num_,
    long long const cost_
) noexcept {
    return NumData{.mNum{num_}, .mCost{cost_}};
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
    static auto minimumCost(
        std::vector<int> const & nums_, 
        std::vector<int> const & costs_,
        int const subarrPenalty_
    ) -> long long;

private:
    // True if second hull point yields lower cost at the given slope.
    [[nodiscard]]
    static auto IsSecondPointBetter(
        HullPoint const & firstPoint_,
        HullPoint const & secondPoint_,
        long long const slope_
    ) noexcept -> bool;

    // True if middle point breaks lower hull convexity via cross product.
    [[nodiscard]]
    static auto IsMiddlePointRedundant(
        HullPoint const & firstPoint_,
        HullPoint const & secondPoint_,
        HullPoint const & candidatePoint_
    ) noexcept -> bool;
};

auto Solution::minimumCost(
    std::vector<int> const & nums_, 
    std::vector<int> const & costs_,
    int const subarrPenalty_
) -> long long {
    // 1. Precompute full-array penalty shift added per subarray.
    auto const totCostSum{rs::fold_left(costs_, 0ll, std::plus{})};
    auto const subarrTotPenalty{subarrPenalty_ * totCostSum};

    // 2. Seed lower convex hull with empty prefix state (0, 0).
    auto hullPoints{std::deque<HullPoint>{HullPoint{.mPrefCost{}, .mMinDpCost{}}}};
    auto numPrefSum{0ll};
    auto costPrefSum{0ll};
    auto minCost{0ll};

    auto const processNumData{[&hullPoints, &numPrefSum, &costPrefSum, &minCost,
        subarrPenalty_, subarrTotPenalty]
        (NumData const & numData_) {
            auto const [num, cost]{numData_};

            // 1. Advance prefix sums and form current increasing query slope.
            numPrefSum += num;
            costPrefSum += cost;

            auto const slope{numPrefSum + subarrPenalty_};

            // 2. Discard front hull points beaten at the current query slope.
            while(hullPoints.size() >= kTotPointsToCheckSLope &&
                IsSecondPointBetter(hullPoints.front(), hullPoints[kSecondPointIdx],
                    slope)
            ) {
                hullPoints.pop_front();
            } 

            // 3. Compute min total cost ending here from optimal split point.
            auto const [optimalPrefCost, optimalMinDpCost]{hullPoints.front()};
            auto const baseCost{numPrefSum * costPrefSum};
            auto const optimalTransitionCost{optimalMinDpCost - slope * optimalPrefCost};

            minCost = baseCost + subarrTotPenalty + optimalTransitionCost;

            // 4. Prune points breaking lower hull convexity and append state.
            auto const candidatePoint{HullPoint{
                .mPrefCost{costPrefSum}, .mMinDpCost{minCost}
            }};

            while(hullPoints.size() >= kTotPointsToCheckSLope &&
                IsMiddlePointRedundant(
                    hullPoints[hullPoints.size() - kTotPointsToCheckSLope],
                    hullPoints.back(), candidatePoint
                )
            ) {
                hullPoints.pop_back();
            }

            hullPoints.emplace_back(candidatePoint);
        }
    };

    // 3. Process each paired element to reach the final partition cost.
    rs::for_each(vs::zip_transform(buildNumData, nums_, costs_), processNumData);

    return minCost;
}

// True if second hull point yields lower cost at the given slope.
auto Solution::IsSecondPointBetter(
    HullPoint const & firstPoint_,
    HullPoint const & secondPoint_,
    long long const slope_
) noexcept -> bool {
    auto const [firstPrefCost, firstMinDpCost]{firstPoint_};
    auto const [secondPrefCost, secondMinDpCost]{secondPoint_};

    auto const prefCostDiff{secondPrefCost - firstPrefCost};
    auto const minDpCostDiff{secondMinDpCost - firstMinDpCost};

    return minDpCostDiff <= slope_ * prefCostDiff;
}

// True if middle point breaks lower hull convexity via cross product.
auto Solution::IsMiddlePointRedundant(
    HullPoint const & firstPoint_,
    HullPoint const & secondPoint_,
    HullPoint const & candidatePoint_
) noexcept -> bool {
    auto const [firstPrefCost, firstMinDpCost]{firstPoint_};
    auto const [secondPrefCost, secondMinDpCost]{secondPoint_};
    auto const [candidatePrefCost, candidateMinDpCost]{candidatePoint_};

    auto const firstPrefCostDiff{secondPrefCost - firstPrefCost};
    auto const firstMinDpCostDiff{secondMinDpCost - firstMinDpCost};
    auto const secondPrefCostDiff{candidatePrefCost - secondPrefCost};
    auto const secondMinDpCostDiff{candidateMinDpCost - secondMinDpCost};

    return firstMinDpCostDiff * secondPrefCostDiff >=
        secondMinDpCostDiff * firstPrefCostDiff
    ;
}
