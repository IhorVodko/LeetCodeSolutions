// problem : https://leetcode.com/problems/match-substring-after-replacement/description
// submission : https://leetcode.com/problems/match-substring-after-replacement/submissions/2213418829
// solution post : https://leetcode.com/problems/match-substring-after-replacement/solutions/8640892/
//  simplanation-simple-explanation-by-cyber-lrr3

// Approach : Precomputed Character Compatibility Matrix & Fixed-Length Window Alignment
// Runtime : 88 ms, beats 85.54 %

// Complexity analysis
// let 'n' be the target string length
// 'l' - pattern string length
// 'm' - mapping list length
// 's' - Size of the supported character alphabet (fixed at 128 for standard ASCII)
// Time :  O( m + (n - l + 1) * l)
// Space : O(1)

// import std;

#include <algorithm>
#include <array>
#include <bitset>
#include <ios>
#include <iostream>
#include <iterator>
#include <ranges>
#include <string_view>
#include <vector>

#include <cstddef>

namespace rs = std::ranges;
namespace vs = std::views;

namespace {

// Covers all standard ASCII alphanumeric characters.
constexpr auto kChrSetSz{128uz};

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
    [[nodiscard]]
    static auto matchReplacement(
        std::string_view const str_,
        std::string_view const substr_, 
        std::vector<std::vector<char>> const & OldChrToNewChr_
    ) -> bool;
};

auto Solution::matchReplacement(
    std::string_view const str_,
    std::string_view const substr_,
    std::vector<std::vector<char>> const & OldChrToNewChr_
) -> bool {
    auto const strLen{std::ssize(str_)};
    auto const subLen{std::ssize(substr_)};

    // 1. Pattern cannot fit inside a shorter target string.
    if (subLen > strLen) {
        return false;
    }

    // 2. Allow every pattern character to match itself without replacement.
    auto chrMatchStatuses{std::array<std::bitset<kChrSetSz>, kChrSetSz>{}};
    for(auto const chr: vs::iota(0uz, kChrSetSz)) {
        chrMatchStatuses[chr][chr] = true;
    }

    // 3. Record allowed one-step character replacements from mappings.
    for (auto const & oldAndNewChr : OldChrToNewChr_) {
        auto const oldChr{oldAndNewChr.front()};
        auto const newChr{oldAndNewChr.back()};

        chrMatchStatuses[oldChr][newChr] = true;
    }

    // 4. Verify whether a candidate window matches via valid replacements.
    auto const couldMatchSubStr{[&chrMatchStatuses, substr_, str_, subLen] (
            std::ptrdiff_t const substrStartIdx_
        ) noexcept -> bool {
            for(auto const substrCurrIdx: vs::iota(0z, subLen)) {
                auto const substrChr{substr_[substrCurrIdx]};
                auto const strChr{str_[substrStartIdx_ + substrCurrIdx]};

                if (!chrMatchStatuses[substrChr][strChr]) {
                    return false;
                }
            }

            return true;
        }
    };

    // 5. Check whether any valid starting position produces a full match.
    auto subStartIdxRng{vs::iota(0z, strLen - subLen + 1z)};
    auto const isSubStrMatch{rs::any_of(subStartIdxRng, couldMatchSubStr)};

    return isSubStrMatch;
}
