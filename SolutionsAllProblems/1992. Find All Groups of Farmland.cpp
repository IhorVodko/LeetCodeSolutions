// problem : https://leetcode.com/problems/find-all-groups-of-farmland/description
// submission : https://leetcode.com/problems/find-all-groups-of-farmland/submissions/2217940183
// solution post : https://leetcode.com/problems/find-all-groups-of-farmland/solutions/8649221/simplanation-simple-explanation-by-cyber-96a3

// Approach : Row-Major Lazy Scan with In-Place Rectangular Clearing — Top-Left Discovery and Boundary Sweeping
// Runtime : 27 ms, beats 69.64 %

// Complexity analysis
// let 'n' be the number of rows
// 'm' - number of columns
// Time :  O(n * m)
// Space : O(1)

// import std;

#include <algorithm>
#include <ios>
#include <iostream>
#include <ranges>
#include <vector>

namespace rs = std::ranges;
namespace vs = std::views;

template<typename T_>
using vec2d = std::vector<std::vector<T_>>;

namespace {

auto constexpr kForest{0};
auto constexpr kFarmland{1};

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
    static auto findFarmland(vec2d<int> & land_) -> vec2d<int>;
};

auto Solution::findFarmland(vec2d<int> & land_) -> vec2d<int> {
    if(land_.empty() || land_.front().empty()) {
        return {};
    }

    auto const totR{static_cast<int>(land_.size())};
    auto const totC{static_cast<int>(land_.front().size())};

    // 1. Enumerate plots row-by-row so each group starts at its top-left corner.
    auto landCoords{vs::cartesian_product(vs::iota(0, totR), vs::iota(0, totC))};

    auto const isFarmland{[&land_] (auto const coords_) {
        auto const [r, c]{coords_};
        return land_[r][c] == kFarmland;
    }};

    // 2. Lazily filter for farmland so already cleared groups are skipped.
    auto farmlandCoords{landCoords | vs::filter(isFarmland)};

    // Trace one farmland rectangle from its top-left corner and clear it in place.
    auto const calcFarmlandBounds{[&land_, totR, totC] (
        auto farmlandBounds_,
        auto const coords_
    ) {
        auto const [r, c]{coords_};
        auto [currR, currC]{coords_};

        // 3. Sweep down and right until forest or map edge bounds the rectangle.
        for(; currR < totR; ++currR) {
            if(land_[currR][c] == kForest) {
                break;
            }

            for(currC = c; currC < totC; ++currC) {
                if(land_[currR][currC] == kForest) {
                    break;
                }

                // Clear visited plot so the lazy filter ignores it later.
                land_[currR][currC] = kForest;
            }
        }

        // 4. Record group bounds; sweep exits one cell past bottom-right corner.
        farmlandBounds_.emplace_back(std::vector{r, c, currR - 1, currC - 1});

        return farmlandBounds_;
    }};

    // 5. Collect bounding corners for every discovered farmland group.
    auto const farmlandBounds{
        rs::fold_left(farmlandCoords, vec2d<int>{}, calcFarmlandBounds)};

    return farmlandBounds;
}
