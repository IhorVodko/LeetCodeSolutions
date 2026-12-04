// problem : https://leetcode.com/problems/first-matching-character-from-both-ends/description/
// submission : https://leetcode.com/problems/first-matching-character-from-both-ends/submissions/2209297202
// solution post : https://leetcode.com/problems/first-matching-character-from-both-ends/solutions/8634108/
//  simplanation-simple-explanation-by-cyber-hmo2

// Approach : Symmetric Half-String Scan (Mirrored Pairing)
// Runtime : 0 ms, beats 100.00 %

// Complexity analysis
// let 'n' be the string length
// Time :  O(n)
// Space : O(1)

// import std;

// #include <algorithm>
// #include <ios>
// #include <iostream>
// #include <iterator>
// #include <ranges>
// #include <string_view>
// #include <tuple>

namespace vs = std::views;
namespace rs = std::ranges;

namespace {

auto constexpr kNoSolution{-1};
auto constexpr kIdxOfIdx{0uz};

// Check whether mirrored characters from both ends match.
auto constexpr isChrMatch{[] [[nodiscard]] (auto const idxAndChrPair_) noexcept {
    auto const [idx, chrPair]{idxAndChrPair_};
    auto const [chr1, chr2]{chrPair};

    return chr1 == chr2;
}};

} // namespace

class Solution final {
public:
    [[nodiscard]]
    static auto firstMatchingIndex(std::string_view const str_) noexcept -> int;
};

auto Solution::firstMatchingIndex(std::string_view const str_) noexcept -> int {
    // 1. Bound search to the first half (including center on odd lengths).
    auto const halfLen{std::ssize(str_) / 2 + 1};

    // 2. Pair symmetric characters from both ends with their forward index.
    auto zipStr{vs::zip(str_, str_ | vs::reverse)};
    auto enumHalfZipStr{zipStr | vs::enumerate  | vs::take(halfLen)};

    // 3. Locate the smallest index where mirrored characters match.
    auto const matchChrIt{rs::find_if(enumHalfZipStr, isChrMatch)};

    // 4. Return sentinel when no mirrored pair matches.
    if(matchChrIt == rs::end(enumHalfZipStr)) {
        return kNoSolution;
    }

    // 5. Extract and return the earliest matching index.
    auto const firstMathcChrIdx{std::get<kIdxOfIdx>(*matchChrIt)};

    return static_cast<int>(firstMathcChrIdx);
}
