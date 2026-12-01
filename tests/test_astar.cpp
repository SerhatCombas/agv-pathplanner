#include <gtest/gtest.h>

#include <stdexcept>
#include <string_view>
#include <utility>

#include "agv/astar.hpp"
#include "agv/grid.hpp"

using agv::Cell;
using agv::Grid;
using agv::Path;

namespace {

// A valid path starts/ends at the right cells and only moves one free step at a time.
::testing::AssertionResult isValidPath(const Grid& g, const Path& p, Cell start, Cell goal) {
    if (p.empty()) return ::testing::AssertionFailure() << "path is empty";
    if (p.front() != start) return ::testing::AssertionFailure() << "wrong start";
    if (p.back() != goal) return ::testing::AssertionFailure() << "wrong goal";
    for (std::size_t i = 0; i < p.size(); ++i) {
        if (!g.isFree(p[i])) {
            return ::testing::AssertionFailure() << "step " << i << " is blocked";
        }
        if (i > 0 && agv::manhattan(p[i - 1], p[i]) != 1) {
            return ::testing::AssertionFailure() << "step " << i << " is not adjacent";
        }
    }
    return ::testing::AssertionSuccess();
}

agv::ParsedMap mustParse(std::string_view text) {
    auto map = agv::parseMap(text);
    if (!map || !map->start || !map->goal) {
        throw std::runtime_error("test map is malformed");
    }
    return *std::move(map);
}

}  // namespace

TEST(AStar, StartEqualsGoal) {
    const Grid g{3, 3};
    const auto path = agv::findPath(g, {1, 1}, {1, 1});
    ASSERT_TRUE(path.has_value());
    EXPECT_EQ(path->size(), 1U);
}

TEST(AStar, StraightLineOnEmptyGrid) {
    const Grid g{10, 1};
    const auto path = agv::findPath(g, {0, 0}, {9, 0});
    ASSERT_TRUE(path.has_value());
    EXPECT_EQ(path->size(), 10U);
    EXPECT_TRUE(isValidPath(g, *path, {0, 0}, {9, 0}));
}

TEST(AStar, EmptyGridPathIsManhattanOptimal) {
    const Grid g{20, 15};
    const Cell s{2, 3};
    const Cell t{17, 11};
    const auto path = agv::findPath(g, s, t);
    ASSERT_TRUE(path.has_value());
    EXPECT_EQ(static_cast<int>(path->size()) - 1, agv::manhattan(s, t));
}

TEST(AStar, DetoursAroundWall) {
    const auto m = mustParse(
        "S.#..\n"
        "..#..\n"
        "..#.G\n"
        ".....\n");
    const auto path = agv::findPath(m.grid, *m.start, *m.goal);
    ASSERT_TRUE(path.has_value());
    EXPECT_TRUE(isValidPath(m.grid, *path, *m.start, *m.goal));
    EXPECT_EQ(path->size() - 1, 8U);  // down to row 3, across, back up
}

TEST(AStar, ReturnsNulloptWhenGoalIsEnclosed) {
    const auto m = mustParse(
        "S..#.\n"
        "...#G\n"
        "...##\n");
    EXPECT_FALSE(agv::findPath(m.grid, *m.start, *m.goal).has_value());
}

TEST(AStar, ReturnsNulloptForBlockedOrOutOfBoundsEndpoints) {
    Grid g{5, 5};
    g.setBlocked({4, 4});
    EXPECT_FALSE(agv::findPath(g, {0, 0}, {4, 4}).has_value());
    EXPECT_FALSE(agv::findPath(g, {-1, 0}, {2, 2}).has_value());
    EXPECT_FALSE(agv::findPath(g, {0, 0}, {5, 0}).has_value());
}
