#include "dg/algo/Scatter.hpp"

#include <algorithm>

namespace dg {

std::vector<Point> spacedPicks(std::vector<Point> candidates, int count, int spacing, Rng& rng)
{
    std::vector<Point> out;
    if (count <= 0)
        return out;
    rng.shuffle(candidates);
    const int least = spacing * spacing;
    for (const Point p : candidates) {
        if (std::all_of(out.begin(), out.end(), [&](Point q) { return distance2(p, q) >= least; }))
            out.push_back(p);
        if (static_cast<int>(out.size()) == count)
            break;
    }
    return out;
}

} // namespace dg
