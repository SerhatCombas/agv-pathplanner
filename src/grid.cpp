#include "agv/grid.hpp"

#include <stdexcept>
#include <string>

namespace agv {

Grid::Grid(int width, int height) : width_{width}, height_{height} {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Grid dimensions must be positive");
    }
    blocked_.assign(static_cast<std::size_t>(width) * static_cast<std::size_t>(height), 0);
}

bool Grid::inBounds(Cell c) const noexcept {
    return c.x >= 0 && c.y >= 0 && c.x < width_ && c.y < height_;
}

bool Grid::isFree(Cell c) const noexcept {
    return inBounds(c) && blocked_[indexOf(c)] == 0;
}

void Grid::setBlocked(Cell c, bool blocked) {
    if (!inBounds(c)) {
        throw std::out_of_range("Cell (" + std::to_string(c.x) + ", " + std::to_string(c.y) +
                                ") is outside the grid");
    }
    blocked_[indexOf(c)] = blocked ? 1 : 0;
}

std::size_t Grid::indexOf(Cell c) const noexcept {
    return static_cast<std::size_t>(c.y) * static_cast<std::size_t>(width_) +
           static_cast<std::size_t>(c.x);
}

Cell Grid::cellAt(std::size_t index) const noexcept {
    const auto w = static_cast<std::size_t>(width_);
    return {static_cast<int>(index % w), static_cast<int>(index / w)};
}

namespace {

std::vector<std::string_view> splitLines(std::string_view text) {
    std::vector<std::string_view> lines;
    while (!text.empty()) {
        const auto end = text.find('\n');
        auto line = text.substr(0, end);
        if (!line.empty() && line.back() == '\r') {
            line.remove_suffix(1);
        }
        if (!line.empty()) {
            lines.push_back(line);
        }
        if (end == std::string_view::npos) {
            break;
        }
        text.remove_prefix(end + 1);
    }
    return lines;
}

}  // namespace

std::optional<ParsedMap> parseMap(std::string_view text) {
    const auto lines = splitLines(text);
    if (lines.empty()) {
        return std::nullopt;
    }
    const auto width = lines.front().size();
    for (const auto line : lines) {
        if (line.size() != width) {
            return std::nullopt;
        }
    }

    ParsedMap map{Grid{static_cast<int>(width), static_cast<int>(lines.size())}, {}, {}};
    for (std::size_t y = 0; y < lines.size(); ++y) {
        for (std::size_t x = 0; x < width; ++x) {
            const Cell c{static_cast<int>(x), static_cast<int>(y)};
            switch (lines[y][x]) {
                case '.':
                    break;
                case '#':
                    map.grid.setBlocked(c);
                    break;
                case 'S':
                    if (map.start) return std::nullopt;  // more than one start
                    map.start = c;
                    break;
                case 'G':
                    if (map.goal) return std::nullopt;  // more than one goal
                    map.goal = c;
                    break;
                default:
                    return std::nullopt;
            }
        }
    }
    return map;
}

}  // namespace agv
