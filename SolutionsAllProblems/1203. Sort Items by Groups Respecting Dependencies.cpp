// problem : https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/description/
// submission : https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/submissions/2208718486
// solution post : https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/solutions/8633249/
//    simplanation-simple-explanation-by-cyber-enwx

// Approach : Two-Level Topological Sort with Singleton Group Normalization & CSR Graph Representation
// Runtime : 6 ms, beats 100.00 %

// Complexity analysis
// let 'n' be the total number of items given
// 'm' - initial number of groups given
// 'e' - total number of item-to-item prerequisite edges across all items
// Time :  O(n + m + e)
// Space : O(n + m + e)

// import std;

// #include <algorithm>
// #include <ios>
// #include <iostream>
// #include <iterator>
// #include <numeric>
// #include <optional>
// #include <ranges>
// #include <span>
// #include <utility>
// #include <vector>

namespace rs = std::ranges;
namespace vs = std::views;

namespace {

auto constexpr kUnassignedGrp{-1};

struct GrpAssignment final {
    std::vector<int> mItemToGrp;
    int mTotGrpCnt{};
};

// Compressed Sparse Row (CSR) directed graph for contiguous edge traversal.
struct CompressedGraph final {
    [[nodiscard]]
    auto NodeCnt() const noexcept -> int {
        return std::ssize(mIndegrees);
    }

    [[nodiscard]]
    auto NeighborsOf(int const srcNode_) const noexcept -> std::span<int const> {
        auto const rngBeg{mRowOffsets[srcNode_]};
        auto const rngEnd{mRowOffsets[srcNode_ + 1]};

        return
            std::span<int const>{mEdgeTargets}.subspan(rngBeg, rngEnd - rngBeg);
    }

    std::vector<int> mRowOffsets;
    std::vector<int> mEdgeTargets;
    std::vector<int> mIndegrees;
};

struct DependencyGraphs final {
    CompressedGraph mItemGraph;
    CompressedGraph mGroupGraph;
};

// 1. Give each ungrouped item a unique group ID to unify ordering rules.
[[nodiscard]]
auto AssignUniqueGrps(
    int const initialGrpCnt_,
    std::span<int const> itemGrps_
) -> GrpAssignment {
    auto nextGrpId{initialGrpCnt_};

    auto itemToGrp{std::vector<int>{}};
    itemToGrp.reserve(itemGrps_.size());

    for(auto const assignedGrp: itemGrps_) {
        if(assignedGrp == kUnassignedGrp) {
            itemToGrp.emplace_back(nextGrpId);
            ++nextGrpId;
        } else {
            itemToGrp.emplace_back(assignedGrp);
        }
    }

    return GrpAssignment{std::move(itemToGrp), nextGrpId};
};

[[nodiscard]]
auto BuildDependencyGraphs(
    int const totItems_,
    int const grpCnt_,
    std::span<int const> const itemToGrp_,
    std::span<std::vector<int> const> const beforeItems_
) -> DependencyGraphs {
    auto itemOffsets{std::vector<int>(totItems_ + 1)};
    auto itemIndegrees{std::vector<int>(totItems_)};
    auto grpOffsets{std::vector<int>(grpCnt_ + 1)};
    auto grpIndegrees{std::vector<int>(grpCnt_)};

    // 1. Count outgoing edges and indegrees for item and cross-group rules.
    for(auto const [itemIdx, prerequisites]: vs::enumerate(beforeItems_)) {
        auto const currGrpPos{static_cast<int>(itemToGrp_[itemIdx])};

        for(auto const prereqItem: prerequisites) {
            ++itemOffsets[prereqItem + 1];
            ++itemIndegrees[itemIdx];

            auto const prereqGrpPos{static_cast<int>(itemToGrp_[prereqItem])};

            // Intra-group edges do not constrain ordering between groups.
            if(prereqGrpPos == currGrpPos) {
                continue;
            }

            ++grpOffsets[prereqGrpPos + 1];
            ++grpIndegrees[currGrpPos];
        }
    }

    // 2. Convert outgoing edge counts to CSR row offsets via prefix sums.
    std::inclusive_scan(itemOffsets.cbegin(), itemOffsets.cend(), itemOffsets.begin());
    std::inclusive_scan(grpOffsets.cbegin(), grpOffsets.cend(), grpOffsets.begin());

    auto itemTargets{std::vector<int>(itemOffsets.back())};
    auto grpTargets{std::vector<int>(grpOffsets.back())};

    // 3. Populate flat CSR adjacency lists for both dependency graphs.
    for(auto    itemEdgeWriteOffsets{itemOffsets},
                grpEdgeWriteOffsets{grpOffsets};
        auto const [itemIdx, prerequisites]: vs::enumerate(beforeItems_)
    ) {
        for(auto const currGrp{itemToGrp_[itemIdx]};
            auto const prereqItem: prerequisites
        ) {
            itemTargets[itemEdgeWriteOffsets[prereqItem]] = itemIdx;
            ++itemEdgeWriteOffsets[prereqItem];

            auto const prereqGrp{itemToGrp_[prereqItem]};

            if(prereqGrp == currGrp) {
                continue;
            }

            grpTargets[grpEdgeWriteOffsets[prereqGrp]] = currGrp;
            ++grpEdgeWriteOffsets[prereqGrp];
        }
    }

    return DependencyGraphs{
        CompressedGraph{
            std::move(itemOffsets),
            std::move(itemTargets),
            std::move(itemIndegrees)
        },
        CompressedGraph{
            std::move(grpOffsets),
            std::move(grpTargets),
            std::move(grpIndegrees)
        }
    };
};

[[nodiscard]]
auto TopologicalSort(CompressedGraph graph_) -> std::optional<std::vector<int>> {
    auto const nodeCnt{graph_.NodeCnt()};
    auto sortedOrder{std::vector<int>(nodeCnt)};
    const auto initialIndegrees{std::span<int const>{graph_.mIndegrees}};

    // 1. Seed the in-place queue with nodes having no unmet prerequisites.
    auto const copyRes{rs::copy(
        vs::iota(0, static_cast<int>(nodeCnt)) |
            vs::filter([initialIndegrees] (int const nodeId_) noexcept {
                return initialIndegrees[nodeId_] == 0;
            })
        ,
        sortedOrder.begin()
    )};
    auto writeIdx{static_cast<int>(rs::distance(sortedOrder.begin(), copyRes.out))};

    // 2. Peel zero-indegree nodes iteratively via Kahn's algorithm.
    auto readIdx{0};
    while(readIdx < writeIdx) {
        const auto currNode{sortedOrder[readIdx]};

        ++readIdx;

        for(auto const neighborNode: graph_.NeighborsOf(currNode)) {
            --graph_.mIndegrees[neighborNode];

            if(graph_.mIndegrees[neighborNode] != 0) {
                continue;
            }

            sortedOrder[writeIdx] = neighborNode;
            ++writeIdx;
        }
    }

    // Unvisited nodes indicate a dependency cycle.
    if(writeIdx != nodeCnt) {
        return {};
    }

    return sortedOrder;
}

[[nodiscard]]
auto AssembleSortedItems(
    int const totGrpCnt_,
    std::span<int const> const itemToGrp_,
    std::span<int const> const sortedGrps_,
    std::span<int const> const sortedItems_
) -> std::vector<int> {
    auto grpItemCnts{std::vector<int>(totGrpCnt_)};

    for(auto const grpId: itemToGrp_) {
        ++grpItemCnts[grpId];
    }

    // 1. Compute contiguous output slice offsets in sorted group order.
    auto const grpCntsView{std::span<int const>{grpItemCnts}};
    auto grpWriteOffsets{std::vector<int>(totGrpCnt_)};
    auto runningOfset{0};

    for(auto const grpId: sortedGrps_) {
        grpWriteOffsets[grpId] = runningOfset;
        runningOfset += grpCntsView[grpId];
    }

    // 2. Scatter sorted items into their group slices, preserving item order.
    auto finalOrder{std::vector<int>(sortedItems_.size())};

    for(auto const itemId: sortedItems_) {
        const auto grpPos{itemToGrp_[itemId]};

        finalOrder[grpWriteOffsets[grpPos]] = itemId;
        ++grpWriteOffsets[grpPos];
    }

    return finalOrder;
}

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
    static auto  sortItems(
        int const totItems_, 
        int const initialGrpCnt_,
        std::vector<int> const & itemGrps_, 
        std::vector<vector<int>> const & beforeItems_
    ) -> std::vector<int>;
};

auto  Solution::sortItems(
    int const totItems_, 
    int const initialGrpCnt_,
    std::vector<int> const & itemGrps_, 
    std::vector<vector<int>> const & beforeItems_
) -> std::vector<int> {
    const auto [itemToGrp, totGrpCnt]{AssignUniqueGrps(initialGrpCnt_, itemGrps_)};
    auto [itemGraph, grpGraph]{BuildDependencyGraphs(
        totItems_, totGrpCnt, itemToGrp, beforeItems_)}
    ;
    const auto sortedGrps{TopologicalSort(std::move(grpGraph))};

    if(!sortedGrps) {
        return {};
    }

    const auto sortedItems{TopologicalSort(std::move(itemGraph))};

    if(!sortedItems) {
        return {};
    }

    return AssembleSortedItems(totGrpCnt, itemToGrp, *sortedGrps, *sortedItems);
}
