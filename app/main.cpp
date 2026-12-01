// Usage: agv_plan <map-file>
// Reads an ASCII map with 'S' (start) and 'G' (goal), prints the shortest path.

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "agv/astar.hpp"
#include "agv/grid.hpp"
#include "agv/render.hpp"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: " << argv[0] << " <map-file>\n";
        return 2;
    }

    std::ifstream file{argv[1]};
    if (!file) {
        std::cerr << "cannot open " << argv[1] << '\n';
        return 2;
    }
    std::stringstream buffer;
    buffer << file.rdbuf();

    const auto map = agv::parseMap(buffer.str());
    if (!map) {
        std::cerr << "malformed map (allowed: '.', '#', one 'S', one 'G')\n";
        return 2;
    }
    if (!map->start || !map->goal) {
        std::cerr << "map needs exactly one 'S' and one 'G'\n";
        return 2;
    }

    const auto path = agv::findPath(map->grid, *map->start, *map->goal);
    if (!path) {
        std::cout << "no path found\n";
        return 1;
    }

    std::cout << agv::render(map->grid, *path) << "\npath length: " << path->size() - 1
              << " steps\n";
    return 0;
}
