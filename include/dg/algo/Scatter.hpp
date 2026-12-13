#pragma once

#include "dg/core/Rng.hpp"
#include "dg/core/Geometry.hpp"

#include <vector>

namespace dg {

// Up to `count` of the candidates, drawn at random, none of them closer than
// `spacing` cells to another: things scattered without crowding. A single
// shuffle is drawn, so that the result only depends on the candidates, their
// order and the random numbers.
std::vector<Point> spacedPicks(std::vector<Point> candidates, int count, int spacing, Rng& rng);

} // namespace dg
