// problem : https://leetcode.com/problems/smallest-string-with-swaps/description/
// submission : https://leetcode.com/problems/smallest-string-with-swaps/submissions/2207809690
// solution post : https://leetcode.com/problems/smallest-string-with-swaps/solutions/8631783/simplanation-simple-explanation-by-cyber-nhql

// Approach : Disjoint Set Union (Union-Find) with Greedy Component Sorting
// Runtime : 24 ms, beats 83.38 %

// Complexity analysis
// let 'n' be the input string length
// 'm' - number of given swap pairs
// Time :  O(n + m + n * log(n))
// Space : O(n)

// import std;

// #include <algorithm>
// #include <ios>
// #include <iostream>
// #include <iterator>
// #include <numeric>
// #include <ranges>
// #include <string>
// #include <string_view>
// #include <unordered_map>
// #include <vector>

namespace rs = std::ranges;
namespace vs = std::views;

namespace {

class DisjointSet final {
public:
    explicit DisjointSet(int const sz_);
    [[nodiscard]]
    auto Find(int const val_) -> int;
    auto Union(
        int const val1_,
        int const val2_
    ) -> void;
    [[nodiscard]]
    auto GetSetCnt() const noexcept -> int;

private:
    std::vector<int> mRoots;
    std::vector<int> mRanks;
    int mSz{};
    int mSetCnt{};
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
    static auto smallestStringWithSwaps(
        std::string_view const str_,
        std::vector<std::vector<int>> const & swapIdxPairs_
    ) -> std::string;
};

auto Solution::smallestStringWithSwaps(
    std::string_view const str_,
    std::vector<std::vector<int>> const & swapIdxPairs_
) -> std::string {
    auto const strSz{std::ssize(str_)};
    auto ds{DisjointSet{static_cast<int>(strSz)}};

    // 1. Merge swappable indices into connected components
    for(auto const & idxPair: swapIdxPairs_) {
        ds.Union(idxPair.front(), idxPair.back());
    }

    auto rootToIdxSet{std::unordered_map<int, std::vector<int>>{}};
    rootToIdxSet.reserve(ds.GetSetCnt());

    for(auto const vertex: vs::iota(0, strSz)) {
        // 2. Group indices by their swappable component root
        rootToIdxSet[ds.Find(vertex)].emplace_back(vertex);
    }

    auto lexMinStr{std::string(strSz, '?')};

    for(auto chrs{std::vector<char>{}};
        [[maybe_unused]] auto const & [ignore, indexSet]: rootToIdxSet
    ) {
        chrs.clear();
        auto const indexSetSz{std::ssize(indexSet)};
        chrs.reserve(indexSetSz);

        // 3. Collect characters belonging to this swappable component
        for(auto const idx: indexSet) {
            chrs.emplace_back(str_[idx]);
        }

        // 4. Sort component characters to form lexicographical minimum
        rs::sort(chrs);

        // 5. Place smallest characters at earliest component indices
        for(auto const idx: vs::iota(0, indexSetSz)) {
            lexMinStr[indexSet[idx]] = chrs[idx];
        }
    }

    return lexMinStr;
}

DisjointSet::DisjointSet(int const sz_):
    mRoots(sz_ + 1),
    mRanks(sz_ + 1, 1),
    mSz{sz_},
    mSetCnt{sz_}
{
    // Each index starts as its own isolated swappable component
    std::iota(mRoots.begin(), mRoots.end(), 0);
} 

[[nodiscard]]
auto DisjointSet::Find(int const val_) -> int {
    if(val_ == mRoots[val_]) {
        return mRoots[val_];
    }
    // Compress lookup path for fast component root resolution
    return mRoots[val_] = Find(mRoots[val_]); 
}

auto DisjointSet::Union(
    int const val1_,
    int const val2_
) -> void {
    auto const root1{Find(val1_)};
    auto const root2{Find(val2_)};
    if(root1 == root2) {
        return;
    }
    auto & rank1{mRanks[root1]};
    auto & rank2{mRanks[root2]};
    // Merge shallower component tree under deeper one
    if(rank1 < rank2) {
        mRoots[root1] = root2;
    } else if(rank1 == rank2) {
        mRoots[root1] = root2;
        ++rank1;
    } else {
        mRoots[root2] = root1;
    }
    --mSetCnt;
}

[[nodiscard]]
auto DisjointSet::GetSetCnt() const noexcept -> int {
    return mSetCnt;
}
