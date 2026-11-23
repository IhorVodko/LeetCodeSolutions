// problem : https://leetcode.com/problems/product-of-the-last-k-numbers/description
// submission : https://leetcode.com/problems/product-of-the-last-k-numbers/submissions/2202001966
// solution post : https://leetcode.com/problems/product-of-the-last-k-numbers/solutions/8622516/
//    simplanation-simple-explanation-by-cyber-7yj8

// Approach : Running Prefix Products with Zero-Reset
// Runtime : 82 ms, beats 69.45 %

// Complexity analysis
// let 'n' be the total number of all operations performed
// 'm' - number of add operations performed  
// Time :  O(n)
//    add operation : O(1) 
//    query operation: O(1)
//    overall : O(n)
// Space : O(m)

// import std;

#define NDEBUG

// #include <iterator>
// #include <ios>
// #include <iostream>
// #include <ranges>
// #include <vector>

#include <cassert>
// #include <cstddef>

namespace rs = std::ranges;
namespace vs = std::views;

using std::size_t;

namespace {

constexpr auto kMinNum{0};
constexpr auto kMaxNum{100};
constexpr auto kMaxLen{4 * 10'000};
constexpr auto kMinProdLen{0};
constexpr auto kMaxProdLen{4 * 10'000};
constexpr auto kSentinelSz{1uz};
constexpr auto kSentinelVal{1};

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

class ProductOfNumbers final {
public:
    auto add(int const num_) -> void {
        assert(kMinNum <= num_ && num_ <= kMaxNum);

        // 1. Reset prefix history on zero; future products crossing it are zero.
        if(num_ == 0) {
            mPrefProd.resize(kSentinelSz);
            return;
        }

        assert(!mPrefProd.empty() && std::ssize(mPrefProd) <= kMaxLen);
        
        // 2. Extend running prefix product since the last zero.
        mPrefProd.emplace_back(mPrefProd.back() * num_);
    }
    
    [[nodiscard]]
    auto getProduct(int const prodLen_) const -> int {
        assert(kMinProdLen <= prodLen_ && prodLen_ <= kMaxProdLen);

        auto const len{std::ssize(mPrefProd)};

        // 1. Requested window crosses the last zero, so the product is zero.
        if(prodLen_ >= len) {
            return 0;
        }

        assert(prodLen_ < len);

        // 2. Divide full prefix product by prefix before the last k elements.
        return mPrefProd.back() / mPrefProd.crbegin()[prodLen_];
    }

private:
    // Prefix products since the last zero, seeded with multiplicative identity 1.
    std::vector<int> mPrefProd{kSentinelVal};
};

/**
- Your ProductOfNumbers object will be instantiated and called as such:
- ProductOfNumbers* obj = new ProductOfNumbers();
- obj->add(num);
- int param_2 = obj->getProduct(k);
 */
