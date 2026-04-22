#ifndef ORIENTATION_OPTIMIZER_H
#define ORIENTATION_OPTIMIZER_H

#include <CGAL/convex_hull_3.h>

#include "SupportsCalc.h"
#include "Presentation.h"

class OrientationOptimizer
{
public:
    OrientationOptimizer(const Mesh &_sm) : sm(_sm), supportsCalculator(sm)
    {
        CGAL::convex_hull_3(sm, convexHull);
        minVolume = INFINITY;
    };
    void optimize();
    double supportVolumeForOrientation(double angleFromX, double angleFromY, const Vector_3& offset);

private:
    Mesh sm;
    SupportsCalc supportsCalculator;
    Mesh convexHull;
    double minVolume;
};

#endif
