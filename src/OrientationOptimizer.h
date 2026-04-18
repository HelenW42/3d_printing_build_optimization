#ifndef ORIENTATION_OPTIMIZER_H
#define ORIENTATION_OPTIMIZER_H

#include "SupportsCalc.h"
#include "BVH.h"

class OrientationOptimizer
{
    OrientationOptimizer(const Mesh& sm) : supportsCalc(sm) {};
private:
    SupportsCalc supportsCalc;
    Mesh convexHull;
};

#endif
