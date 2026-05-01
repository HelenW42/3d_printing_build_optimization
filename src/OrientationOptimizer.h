#ifndef ORIENTATION_OPTIMIZER_H
#define ORIENTATION_OPTIMIZER_H

#include <CGAL/convex_hull_3.h>

#include "SupportsCalc.h"
#include "Presentation.h"

class OrientationOptimizer
{
public:
    OrientationOptimizer(const Mesh &_sm, const std::string& file) : sm(_sm), supportsCalculator(_sm), input_file(file)
    {
        CGAL::convex_hull_3(sm, convexHull);
        std::cout << "# faces on the CH: " << convexHull.num_faces() << std::endl;
    };
    // finds the minimum-support volume orientation
    void optimize();
    // finds the volume for a particular orientation
    double supportVolumeForOrientation(const Vector_3& newXAxis, const Vector_3& newYAxis, const Vector_3& newZAxis, const Vector_3& originOffset);

private:
    // REPRESENTATION
    SupportsCalc supportsCalculator;
    Mesh convexHull;
    // Debugging
    Mesh sm;
    Face curr;
    Graphics_scene gs;
    std::string input_file;
};

#endif
