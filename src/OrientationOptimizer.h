#ifndef ORIENTATION_OPTIMIZER_H
#define ORIENTATION_OPTIMIZER_H

#include "SupportsCalc.h"
#include "BVH.h"

class OrientationOptimizer
{

private:
    Mesh shape;
    BVH facesBVH;
};

#endif
