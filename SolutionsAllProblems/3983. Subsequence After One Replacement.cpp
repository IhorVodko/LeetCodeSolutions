// problem : https://leetcode.com/problems/subsequence-after-one-replacement/description
// submission : https://leetcode.com/problems/subsequence-after-one-replacement/submissions/2214951471
// solution post : https://leetcode.com/problems/subsequence-after-one-replacement/solutions/8643563/
//  simplanation-simple-explanation-by-cyber-2mfh

// Approach : Single-Pass Greedy Dynamic Programming
// Runtime : 5 ms, beats 100.00 %

// Complexity analysis
// let 'n' be the target string length
// Time :  O(n)
// Space : O(1)

// import std;

#include <algorithm>
#include <ios>
#include <iostream>
#include <iterator>
#include <ranges>
#include <string>

namespace rs = std::ranges;
namespace vs = std::views;

namespace {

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
    static auto canMakeSubsequence(
        std::string_view const subseq_,
        std::string_view const target_
    ) -> bool;
};

auto Solution::canMakeSubsequence(
    std::string_view const subseq_,
    std::string_view const target_
) -> bool {
    auto const subLen{std::ssize(subseq_)};
    auto const targetLen{std::ssize(target_)};

    // 1. Subsequence cannot be longer than target string.
    if(subLen > targetLen) {
        return false;
    }

    // 2. Scan target, tracking max matched prefix with 0 or 1 replacement.
    for(auto    maxPrefLenNoReplace{0uz},
                maxPrefLenWithReplace{0uz};
        auto const targetChr: target_
    ) {
        // 3. Extend 1-replacement prefix via exact match at current target char.
        if(subseq_[maxPrefLenWithReplace] == targetChr) ++maxPrefLenWithReplace;

        // 4. Or spend replacement on this char to extend 0-replacement prefix.
        maxPrefLenWithReplace =
            std::max(maxPrefLenWithReplace, maxPrefLenNoReplace + 1uz);

        // 5. Extend 0-replacement prefix after step 4 reads its prior value.
        if(subseq_[maxPrefLenNoReplace] == targetChr) ++maxPrefLenNoReplace;

        // 6. Entire source string matched within at most one replacement.
        if(maxPrefLenWithReplace == subLen) return true;
    }

    // 7. Target exhausted before matching full source string.
    return false;
}
