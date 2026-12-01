#include "agv/astar.hpp"

#include <algorithm>
#include <functional>
#include <limits>
#include <queue>

namespace agv {

namespace {

struct OpenEntry {
    int f;  // g + h
    int g;  // cost from start
    std::size_t index;
};

// Min-heap on f; on ties prefer the larger g (closer to the goal) to expand fewer nodes.
struct OpenEntryGreater {
    bool operator()(const OpenEntry& a, const OpenEntry& b) const noexcept {
        if (a.f != b.f) return a.f > b.f;
        return a.g < b.g;
    }
};

constexpr int kUnvisited = std::numeric_limits<int>::max();
constexpr std::size_t kNoParent = std::numeric_limits<std::size_t>::max();

}  // namespace

std::optional<Path> findPath(const Grid& grid, Cell start, Cell goal) {
    if (!grid.isFree(start) || !grid.isFree(goal)) {
        return std::nullopt;
    }

    std::vector<int> gScore(grid.cellCount(), kUnvisited);
    std::vector<std::size_t> parent(grid.cellCount(), kNoParent);
    std::priority_queue<OpenEntry, std::vector<OpenEntry>, OpenEntryGreater> open;

    const auto startIdx = grid.indexOf(start);
    const auto goalIdx = grid.indexOf(goal);
    gScore[startIdx] = 0;
    open.push({manhattan(start, goal), 0, startIdx});

    while (!open.empty()) {
        const OpenEntry current = open.top();
        open.pop();

        if (current.g > gScore[current.index]) {
            continue;  // stale entry, a cheaper route was found already
        }
        if (current.index == goalIdx) {
            Path path;
            for (auto i = goalIdx; i != kNoParent; i = parent[i]) {
                path.push_back(grid.cellAt(i));
            }
            std::ranges::reverse(path);
            return path;
        }

        const Cell cell = grid.cellAt(current.index);
        grid.forEachFreeNeighbour(cell, [&](Cell next) {
            const auto nextIdx = grid.indexOf(next);
            const int tentative = current.g + 1;
            if (tentative < gScore[nextIdx]) {
                gScore[nextIdx] = tentative;
                parent[nextIdx] = current.index;
                open.push({tentative + manhattan(next, goal), tentative, nextIdx});
            }
        });
    }
    return std::nullopt;
}

}  // namespace agv
