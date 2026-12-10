// problem : https://leetcode.com/problems/replace-elements-in-an-array/description
// submission : https://leetcode.com/problems/replace-elements-in-an-array/submissions/2214006164
// solution post : 

// Approach :
// Runtime : 0 ms, beats 100.00 %

// Complexity analysis
// let 'n' be the count of numbers
// 'm' - count of replacements
// Time :  O(n + m)
// Space : O(m)

// import std;

#include <ios>
#include <iostream>
#include <ranges>
#include <unordered_map>
#include <vector>

namespace rs = std::ranges;
namespace vs = std::views;

namespace {

auto constexpr kOldNumIdx{0uz};
auto constexpr kNewNumIdx{1uz};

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
    static auto  arrayChange(
        std::vector<int> & nums_,
        std::vector<std::vector<int>> & numReplacements_ 
    ) -> std::vector<int>;
};

auto  Solution::arrayChange(
    std::vector<int> & nums_,
    std::vector<std::vector<int>> & numReplacements_
) -> std::vector<int> {
    // Maps a value to its final value after all later replacements.
    auto oldToNewNum{std::unordered_map<int, int>{}};

    // 1. Walk replacements backward to resolve chained edits in one pass.
    for(auto const & numReplacement: numReplacements_ | vs::reverse) {
        auto const oldNum{numReplacement[kOldNumIdx]};
        auto const newNum{numReplacement[kNewNumIdx]};

        auto const oldToNewNumIt{oldToNewNum.find(newNum)};

        // Inherit the new value's final target if it gets replaced later.
        oldToNewNum[oldNum] =
            oldToNewNumIt == oldToNewNum.end() ? newNum : oldToNewNumIt->second;
    }

    // 2. Replace each initial array value with its resolved final value.
    for(auto & num: nums_) {
        auto const oldToNewNumIt{oldToNewNum.find(num)};

        if(oldToNewNumIt != oldToNewNum.end()) {
            num = oldToNewNumIt->second;
        }
    }
    
    return nums_;
}
