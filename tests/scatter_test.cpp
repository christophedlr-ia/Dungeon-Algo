// Spaced picks, and ways which remain through a mask.
#include "dg/algo/Mask.hpp"
#include "dg/algo/Scatter.hpp"

#include "check.hpp"

using namespace dg;

int main()
{
    std::vector<Point> cells;
    for (int y = 0; y < 20; ++y)
        for (int x = 0; x < 20; ++x)
            cells.push_back({x, y});

    Rng a(hashText("scatter")), b(hashText("scatter"));
    const auto picks = spacedPicks(cells, 12, 4, a);
    CHECK(picks.size() == 12 && picks == spacedPicks(cells, 12, 4, b)); // same seed, same picks
    for (std::size_t i = 0; i < picks.size(); ++i)
        for (std::size_t j = i + 1; j < picks.size(); ++j)
            CHECK(distance2(picks[i], picks[j]) >= 16);
    // No more than what fits, and nothing from nothing.
    Rng c(1);
    CHECK(spacedPicks(cells, 500, 6, c).size() < 30 && spacedPicks({}, 5, 1, c).empty() && spacedPicks(cells, 0, 1, c).empty());
    CHECK(spacedPicks(cells, 400, 0, c).size() == 400);
    // The draws are part of the contract: one seed gives the same dungeon.
    Rng d(42);
    const auto fixed = spacedPicks(cells, 3, 5, d);
    CHECK((fixed == std::vector<Point>{{12, 0}, {13, 13}, {10, 7}}));

    // A wall with a door: both sides are joined through it, and apart without it.
    Mask m(7, 5, 1);
    for (int y = 0; y < 5; ++y)
        m[{3, y}] = 0;
    CHECK(connected(m, {{0, 0}, {1, 4}}) && !connected(m, {{0, 0}, {6, 4}}));
    m[{3, 2}] = 1;
    CHECK(connected(m, {{0, 0}, {6, 4}, {6, 0}, {0, 0}}));
    CHECK(!connected(m, {{0, 0}, {3, 0}})); // not a cell of the mask
    CHECK(connected(m, {}) && connected(m, {{5, 1}}));
    return failures ? 1 : 0;
}
