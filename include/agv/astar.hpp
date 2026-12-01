#pragma once

#include <optional>
#include <vector>

#include "agv/grid.hpp"

namespace agv {

using Path = std::vector<Cell>;  // includes start and goal

/// Shortest path on a 4-connected grid with uniform step cost (A*, Manhattan heuristic).
/// Returns std::nullopt if start or goal is blocked / out of bounds or no path exists.
[[nodiscard]] std::optional<Path> findPath(const Grid& grid, Cell start, Cell goal);

}  // namespace agv
