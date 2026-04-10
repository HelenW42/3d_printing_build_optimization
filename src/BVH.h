#ifndef BVH_H
#define BVH_H

#include <CGAL/Simple_cartesian.h>
#include <CGAL/Surface_mesh.h>

#include "SupportsCalc.h"

typedef CGAL::Simple_cartesian<double> Kernel;
typedef Kernel::Point_3 Point_3;
typedef Kernel::Plane_3 Plane_3;
typedef Kernel::Triangle_3 Triangle_3;
typedef Kernel::Circle_3 Circle_3;
typedef CGAL::Surface_mesh<Point_3> Mesh;

class BVHNode
{
public:
    /**
     * Construct an intermediate node
     */
    BVHNode(BVHNode* child1, BVHNode* child2);
    /**
     * Construct a leaf node
     */
    BVHNode(const Triangle_3& _data);

    /**
     * destructor
     */
    ~BVHNode() { delete children[1]; delete children[0]; }

    /**
     * Whether a halfplane intersects the node
     */
    bool intersects(const Halfplane& hp) const;

    /**
     * Whether a list of halfplanes intersects the node
     */
    bool intersects(const std::vector<Halfplane>& hps) const;
private:
    /**
     * Helper to calculate and assign the radius and center as the
     * radius and center of the minimum bounding sphere of the two
     * children (if an intermediate node)
     * or as the circumsphere of the triangle
     */
    void setCenterAndRadius();

    /**
     * Rotate points about the X, Y, and Z axes by angle roll, pitch and yaw respectively
     * roll, pitch, and yaw must be given in radians
     */
    Point_3 rotateX(const Point_3& p, double roll);
    Point_3 rotateY(const Point_3& p, double pitch);
    Point_3 rotateZ(const Point_3& p, double yaw);

    /**
     * Rotate a point abou the X axis by roll, the Y axis by pitch, and the Z axis by yaw
     * roll, pitch, and yaw must be given in radians
     */
    Point_3 rotate(const Point_3& p, double roll, double pitch, double yaw);

    // REPRESENTATION
    double radius;
    Point_3 center;
    BVHNode* children[2];
    Triangle_3 data;
};

class BVH {
public:
    /**
     * Constructs the BVH of the faces in sm with spheres as the bounding volume
     */
    BVH(const Mesh& sm);
    std::vector<std::vector<Point_3>> intersection(const Face& f) const;
private:
    BVHNode* root;
};

#endif
