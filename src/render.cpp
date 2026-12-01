#include "agv/render.hpp"

namespace agv {

std::string render(const Grid& grid, const Path& path) {
    const auto w = static_cast<std::size_t>(grid.width());
    const auto h = static_cast<std::size_t>(grid.height());
    std::string out((w + 1) * h, '.');

    auto at = [&](Cell c) -> char& {
        return out[static_cast<std::size_t>(c.y) * (w + 1) + static_cast<std::size_t>(c.x)];
    };

    for (std::size_t y = 0; y < h; ++y) {
        out[y * (w + 1) + w] = '\n';
        for (std::size_t x = 0; x < w; ++x) {
            const Cell c{static_cast<int>(x), static_cast<int>(y)};
            if (!grid.isFree(c)) at(c) = '#';
        }
    }
    for (const Cell c : path) at(c) = '*';
    if (!path.empty()) {
        at(path.front()) = 'S';
        at(path.back()) = 'G';
    }
    return out;
}

}  // namespace agv
