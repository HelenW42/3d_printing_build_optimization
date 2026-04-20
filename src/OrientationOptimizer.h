#ifndef ORIENTATION_OPTIMIZER_H
#define ORIENTATION_OPTIMIZER_H

#include <CGAL/convex_hull_3.h>

#include "SupportsCalc.h"

class OrientationOptimizer
{
    OrientationOptimizer(const Mesh &sm) : supportsCalc(sm)
    {
        CGAL::convex_hull_3(sm, convexHull);
        minVolume = INFINITY;
    };
    void optimize();

private:
    SupportsCalc supportsCalc;
    Mesh convexHull;
    double minVolume;
};

#endif
