#include <gtest/gtest.h>

#include "agv/astar.hpp"
#include "agv/render.hpp"

TEST(Render, DrawsObstaclesPathStartAndGoal) {
    const auto map = agv::parseMap("S#.\n...\n.#G\n");
    ASSERT_TRUE(map && map->start && map->goal);
    const auto path = agv::findPath(map->grid, *map->start, *map->goal);
    ASSERT_TRUE(path.has_value());

    EXPECT_EQ(agv::render(map->grid, *path),
              "S#.\n"
              "***\n"
              ".#G\n");
}
