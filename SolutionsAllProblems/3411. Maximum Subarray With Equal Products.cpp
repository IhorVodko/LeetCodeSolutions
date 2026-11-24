// problem : https://leetcode.com/problems/maximum-subarray-with-equal-products/description
// submission : https://leetcode.com/problems/maximum-subarray-with-equal-products/submissions/2202739752
// solution post : https://leetcode.com/problems/maximum-subarray-with-equal-products/solutions/8623742/
//  simplanation-simple-explanation-by-cyber-91vo

// Approach : Pairwise-Coprime Sliding Window
// Runtime : 0 ms, beats 100.00 %

// Complexity analysis
// let 'n' be the count of numbers
// 'm' - maximum number
// Time :  O(n * log(m))
// Space : O(1)

// import std;

// #include <algorithm>
// #include <ios>
// #include <iostream>
// #include <numeric>
// #include <ranges>
// #include <vector>

// #include <cstddef>

namespace vs = std::views;
namespace rs = std::ranges;

using std::size_t;

namespace {

// Every 2-element subarray satisfies prod == lcm * gcd.
constexpr auto kMinValidSubarrLen{2uz};

// Subarrays of length >= 3 are valid iff elements are pairwise coprime.
constexpr auto isCoprime{[] [[nodiscard]] (
    int const num1_,
    int const num2_
) noexcept {
    return std::gcd(num1_, num2_) == 1;
}};

// Sliding window state for the current pairwise-coprime subarray.
struct SubarrData final {
    size_t startIdx{0uz};
    size_t maxSubarrLen{kMinValidSubarrLen};
    int subarrProd{1};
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
    static auto maxLength(std::vector<int> const & nums_) -> int;
};

auto Solution::maxLength(std::vector<int> const & nums_) -> int {
    auto subarrEndIdxRng{vs::iota(0uz, nums_.size())};

    auto const updateSubarrData{[&nums_] [[nodiscard]] (
            auto subarrData_,
            auto const endIdx_
        ) -> SubarrData {
            auto & [startIdx, maxSubarrLen, subarrProd]{subarrData_};

            // 1. Drop left elements until the new one shares no prime factors.
            while(!isCoprime(subarrProd, nums_[endIdx_])) {
                subarrProd /= nums_[startIdx];
                ++startIdx;
            }

            auto const currSubarrLen{endIdx_ - startIdx + 1uz};

            // 2. Record best valid length and absorb the new element's factors.
            maxSubarrLen = std::max(maxSubarrLen, currSubarrLen);
            subarrProd *= nums_[endIdx_];

            return subarrData_;
        }
    };

    // 3. Sweep the sliding window across all right endpoints.
    auto const subarrData{
        rs::fold_left(subarrEndIdxRng, SubarrData{}, updateSubarrData)
    };

    return static_cast<int>(subarrData.maxSubarrLen);
}
