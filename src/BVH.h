#ifndef BVH_H
#define BVH_H

#include <CGAL/Simple_cartesian.h>
#include <CGAL/Surface_mesh.h>


typedef CGAL::Simple_cartesian<double> Kernel;
typedef Kernel::Point_3 Point_3;
typedef Kernel::Plane_3 Plane_3;
typedef CGAL::Surface_mesh<Point_3> Mesh;

class BVHNode
{
private:
    Plane_3 divider;
    BVHNode* children[2];
    Mesh::Face_index data;
};

class BVH {


};

#endif
