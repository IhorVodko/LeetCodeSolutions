// problem : https://leetcode.com/problems/total-appeal-of-a-string/description
// submission : https://leetcode.com/problems/total-appeal-of-a-string/submissions/2223471283
// solution post : https://leetcode.com/problems/total-appeal-of-a-string/solutions/8658956/simplanation-simple-explanation-by-cyber-bqdd/

// Approach : Incremental Dynamic Programming by Substring Endpoints (Last-Seen Character Tracking)
// Runtime : 0 ms, beats 100.00 %

// Complexity analysis
// let 'n' be the string length
// Time :  O(n)
// Space : O(1)

// import std;

#include <array>
#include <ios>
#include <iostream>
#include <ranges>
#include <string_view>
#include <utility>

#include <cstddef>

namespace vs = std::views;

using std::size_t;

namespace {

auto constexpr kChrSetSz{26uz};
auto constexpr kChrSetFirst{'a'};
// Sentinel before index 0 so first occurrence counts all starting positions.
auto constexpr kUnseenIdx{-1ll};

auto constexpr chrToChrSetIdx{[] (char const chr_) {
    return static_cast<size_t>(chr_ - kChrSetFirst);
}};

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
    static auto appealSum(std::string_view const str_) -> long long; 
};

auto Solution::appealSum(std::string_view const str_) -> long long {
    // 1. Track each letter's latest index to bound duplicate character overlap.
    auto lastSeenIdxPerChr{std::array<long long, kChrSetSz>{}};
    lastSeenIdxPerChr.fill(kUnseenIdx);

    auto strAppeal{0ll};

    // 2. Sweep endpoints left to right, maintaining appeal of ending substrings.
    for(auto substrsAppeal{0ll};
        auto const [substrEndIdx, chr]: str_ | vs::enumerate
    ) {
        // 3. Record current position and fetch the last index already counting it.
        auto const chrSetIdx{chrToChrSetIdx(chr)};
        auto const prevLastSeenIdx{
            std::exchange(lastSeenIdxPerChr[chrSetIdx], substrEndIdx)
        };

        // 4. Substrings starting after the prior match gain +1 distinct letter.
        auto const substrsAppealGain{substrEndIdx - prevLastSeenIdx};
        // 5. Carry forward ending-substring appeal and add to the string total.
        substrsAppeal += substrsAppealGain;
        strAppeal += substrsAppeal; 
    }

    return strAppeal;
}
