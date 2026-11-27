// problem : https://leetcode.com/problems/maximum-number-of-items-from-sale-i/description
// submission : https://leetcode.com/problems/maximum-number-of-items-from-sale-i/submissions/2204570409
// solution post : https://leetcode.com/problems/maximum-number-of-items-from-sale-i/solutions/8626729/
//    simplanation-simple-explanation-by-cyber-hgqc

// Approach : 0/1 Knapsack on Divisibility Sale Bundles with Greedy Residual Fill
// Runtime : 80 ms, beats 86.36 %

// Complexity analysis
// let 'n' be the number of items 
// 'm' - available budget
// Time :  O(n * (n + b))
// Space : O(b)

// import std;

// #include <algorithm>
// #include <ios>
// #include <iostream>
// #include <limits>
// #include <ranges>
// #include <vector>

namespace rs = std::ranges;
namespace vs = std::views;

namespace {

constexpr auto kMaxNum{std::numeric_limits<int>::max()};
constexpr auto kFactorIdx{0uz};
constexpr auto kPriceIdx{1uz};

constexpr auto getFacor{[] [[nodiscard]] (
        std::vector<int> const & factorAndPrice_
    ) noexcept {
        return factorAndPrice_[kFactorIdx];
    }
};

constexpr auto getPrice{[] [[nodiscard]] (
        std::vector<int> const & factorAndPrice_
    ) noexcept {
        return factorAndPrice_[kPriceIdx];
    }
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

} // namespace

class Solution final {
public:
    [[nodiscard]]
    static auto maximumSaleItems(
        std::vector<std::vector<int>> const & factorAndPricePerItem_,
        int const budget_
    ) -> int; 
};

auto Solution::maximumSaleItems(
    std::vector<std::vector<int>> const & factorAndPricePerItem_,
    int const budget_
) -> int {
    // 1. Return zero when no items exist or budget is non-positive.
    if(factorAndPricePerItem_.empty() || budget_ <= 0) {
        return 0;
    }

    // 2. Find cheapest item price; exit early if cheapest exceeds budget.
    auto pricesVs{factorAndPricePerItem_ | vs::transform(getPrice)};
    const auto minPrice{rs::min(pricesVs)};
    
    if (minPrice > budget_) {
        return 0;
    }

    // 3. Keep only items affordable as primary sale purchases.
    auto const isPriceWithinBudget{
        [budget_]
        (const auto factorAndPrice_) {
            const auto price{factorAndPrice_.back()};

            return price <= budget_;
        }
    };

    auto factorAndPricePerItemFilteredVs{
        factorAndPricePerItem_ |
        vs::filter(isPriceWithinBudget)
    };

    // 4. Define 0/1 knapsack transition for buying an item and its free multiples.
    auto const updateDpItemCnt{
        [budget_, &factorAndPricePerItem_]
        (auto dpItemCnts_, const auto & factorAndPriceThis_) {
            const auto priceThis{factorAndPriceThis_.back()};
            const auto factorThis{factorAndPriceThis_.front()};

            // Divisibility rule: buying an item grants all multiple-factor items.
            auto const isFreeCopyAvailable{
                [factorThis = factorAndPriceThis_.front()]
                (const auto  factorOther_) {

                    return factorOther_ % factorThis == 0;
                } 
            };

            auto factorOtherVs{factorAndPricePerItem_ | vs::transform(getFacor)};

            const auto itemCnt{static_cast<int>(rs::count_if(
                factorOtherVs,
                isFreeCopyAvailable   
            ))};

            // Traverse backwards so each item's sale offer is used at most once.
            for(auto const price: vs::iota(priceThis, budget_ + 1) | vs::reverse) {
                dpItemCnts_[price] = std::max(
                    dpItemCnts_[price],
                    dpItemCnts_[price - priceThis] + itemCnt
                );
            }

            return dpItemCnts_;
        }
    };

    // 5. Compute max items from unique sale offers for every spend amount.
    const auto dpItemCnts{rs::fold_left(
        factorAndPricePerItemFilteredVs,
        std::vector<int>(budget_ + 1),
        updateDpItemCnt
    )};

    auto budgetRng{vs::iota(0, budget_ + 1)};

    // 6. Add cheapest individual copies from leftover budget to maximize total.
    auto const calcMaxItemCnt{
        [budget_, minPrice, &dpItemCnts]
        (const auto itemCnt_, const auto price_) {
            const auto itemCntResidual{(budget_ - price_) / minPrice};

            return std::max(itemCnt_, dpItemCnts[price_] + itemCntResidual);
        }
    };

    auto const maxItemCnt{rs::fold_left(budgetRng,0, calcMaxItemCnt)};

    return maxItemCnt;
}
