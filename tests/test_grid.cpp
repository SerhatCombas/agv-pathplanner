#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

#include "agv/grid.hpp"

using agv::Cell;
using agv::Grid;

TEST(Grid, RejectsNonPositiveDimensions) {
    EXPECT_THROW(Grid(0, 5), std::invalid_argument);
    EXPECT_THROW(Grid(5, -1), std::invalid_argument);
}

TEST(Grid, BoundsAndOccupancy) {
    Grid g{4, 3};
    EXPECT_TRUE(g.inBounds({0, 0}));
    EXPECT_TRUE(g.inBounds({3, 2}));
    EXPECT_FALSE(g.inBounds({4, 0}));
    EXPECT_FALSE(g.inBounds({0, -1}));

    EXPECT_TRUE(g.isFree({1, 1}));
    g.setBlocked({1, 1});
    EXPECT_FALSE(g.isFree({1, 1}));
    g.setBlocked({1, 1}, false);
    EXPECT_TRUE(g.isFree({1, 1}));

    EXPECT_FALSE(g.isFree({-1, 0}));  // out of bounds is never free
    EXPECT_THROW(g.setBlocked({10, 10}), std::out_of_range);
}

TEST(Grid, IndexRoundTrip) {
    const Grid g{7, 5};
    for (std::size_t i = 0; i < g.cellCount(); ++i) {
        EXPECT_EQ(g.indexOf(g.cellAt(i)), i);
    }
}

TEST(Grid, NeighboursSkipBlockedAndOutOfBounds) {
    Grid g{3, 3};
    g.setBlocked({1, 0});
    std::vector<Cell> seen;
    g.forEachFreeNeighbour({0, 0}, [&](Cell c) { seen.push_back(c); });
    ASSERT_EQ(seen.size(), 1U);
    EXPECT_EQ(seen.front(), (Cell{0, 1}));
}

TEST(ParseMap, ReadsStartGoalAndObstacles) {
    const auto map = agv::parseMap("S.#\n..G\n");
    ASSERT_TRUE(map.has_value());
    EXPECT_EQ(map->grid.width(), 3);
    EXPECT_EQ(map->grid.height(), 2);
    EXPECT_EQ(map->start, (Cell{0, 0}));
    EXPECT_EQ(map->goal, (Cell{2, 1}));
    EXPECT_FALSE(map->grid.isFree({2, 0}));
}

TEST(ParseMap, HandlesWindowsLineEndings) {
    const auto map = agv::parseMap("S.\r\n.G\r\n");
    ASSERT_TRUE(map.has_value());
    EXPECT_EQ(map->grid.width(), 2);
}

TEST(ParseMap, RejectsMalformedInput) {
    EXPECT_FALSE(agv::parseMap("").has_value());
    EXPECT_FALSE(agv::parseMap("...\n..\n").has_value());   // ragged rows
    EXPECT_FALSE(agv::parseMap("..x\n...\n").has_value());  // unknown symbol
    EXPECT_FALSE(agv::parseMap("S.S\n...\n").has_value());  // two starts
}
