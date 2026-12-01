#pragma once

#include <compare>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

namespace agv {

/// A cell on the warehouse grid. x grows to the right, y grows downwards.
struct Cell {
    int x{};
    int y{};

    friend constexpr bool operator==(Cell, Cell) = default;
    friend constexpr auto operator<=>(Cell, Cell) = default;
};

/// Manhattan distance; admissible heuristic for 4-connected grids.
[[nodiscard]] constexpr int manhattan(Cell a, Cell b) noexcept {
    const int dx = a.x > b.x ? a.x - b.x : b.x - a.x;
    const int dy = a.y > b.y ? a.y - b.y : b.y - a.y;
    return dx + dy;
}

/// Occupancy grid: every cell is either free or blocked (shelf, wall, ...).
class Grid {
public:
    Grid(int width, int height);

    [[nodiscard]] int width() const noexcept { return width_; }
    [[nodiscard]] int height() const noexcept { return height_; }
    [[nodiscard]] std::size_t cellCount() const noexcept { return blocked_.size(); }

    [[nodiscard]] bool inBounds(Cell c) const noexcept;
    [[nodiscard]] bool isFree(Cell c) const noexcept;  // false when out of bounds
    void setBlocked(Cell c, bool blocked = true);

    /// Row-major index of an in-bounds cell.
    [[nodiscard]] std::size_t indexOf(Cell c) const noexcept;
    [[nodiscard]] Cell cellAt(std::size_t index) const noexcept;

    /// Calls fn(Cell) for every free 4-connected neighbour of c.
    template <std::invocable<Cell> Fn>
    void forEachFreeNeighbour(Cell c, Fn&& fn) const {
        constexpr Cell offsets[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        for (const Cell d : offsets) {
            const Cell n{c.x + d.x, c.y + d.y};
            if (isFree(n)) {
                fn(n);
            }
        }
    }

private:
    int width_;
    int height_;
    std::vector<std::uint8_t> blocked_;  // 1 = blocked
};

/// A map parsed from text, including optional start/goal markers.
struct ParsedMap {
    Grid grid;
    std::optional<Cell> start;
    std::optional<Cell> goal;
};

/// Parses an ASCII map:
///   '.' free   '#' blocked   'S' start   'G' goal
/// All rows must have the same length. Returns std::nullopt on malformed input.
[[nodiscard]] std::optional<ParsedMap> parseMap(std::string_view text);

}  // namespace agv
