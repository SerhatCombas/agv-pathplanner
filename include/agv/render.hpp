#pragma once

#include <string>

#include "agv/astar.hpp"
#include "agv/grid.hpp"

namespace agv {

/// Renders the grid as ASCII with the path drawn as '*', start 'S' and goal 'G'.
[[nodiscard]] std::string render(const Grid& grid, const Path& path);

}  // namespace agv
