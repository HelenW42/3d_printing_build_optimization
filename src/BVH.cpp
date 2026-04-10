#include "BVH.h"

/**
 * Construct an intermediate node
 */
BVHNode::BVHNode(BVHNode* child1, BVHNode* child2)
{
    children[0] = child1;
    children[1] = child2;
    data = Triangle_3();
    setCenterAndRadius();
}

/**
 * Construct a leaf node
 */
BVHNode::BVHNode(const Triangle_3& _data)
{
    children[0] = children[1] = NULL;
    data = _data;
    setCenterAndRadius();
}

/**
 * returns true if the node intersects the halfplane
 */
bool BVHNode::intersects(const Halfplane& hp) const
{
    return hp.contains(center + hp.plane.orthogonal_vector()*radius);
}


bool BVHNode::intersects(const std::vector<Halfplane>& hps) const
{
    for (Halfplane hp : hps)
    {
        if (!intersects(hp)) return false;
    }
    return true;
}

void BVHNode::setCenterAndRadius()
{
    if (!children[0])
    {
        Circle_3 circum(data[0], data[1], data[2]);

        radius = sqrt(circum.squared_radius());
        center = circum.center();
        return;
    }
    assert (children[0] != NULL);
    assert (children[1] != NULL);

    double x = children[0]->center.x() + children[1]->center.x();
    double y = children[0]->center.y() + children[1]->center.y();
    double z = children[0]->center.z() + children[1]->center.z();
    x /= 2.0;
    y /= 2.0;
    z /= 2.0;

    center = Point_3(x, y, z);
    radius = sqrt(CGAL::squared_distance(children[0]->center, children[1]->center))/2 + children[0]->radius;
}

Point_3 rotateX(const Point_3& p, double roll)
{
    double x = p.x();
    double y = p.y()*cos(roll) - p.z()*sin(roll);
    double z = p.y()*sin(roll) + p.z()*cos(roll);

    return Point_3(x, y, z);
}

Point_3 rotateY(const Point_3& p, double pitch)
{
    double x = p.x()*cos(pitch) + p.z()*sin(pitch);
    double y = p.y();
    double z = -p.x()*sin(pitch) + p.z()*cos(pitch);

    return Point_3(x, y, z);
}


Point_3 rotateZ(const Point_3& p, double yaw)
{
    double x = p.x()*cos(yaw) - p.y()*sin(yaw);
    double y = p.x()*sin(yaw) + p.y()*cos(yaw);
    double z = p.z();

    return Point_3(x, y, z);
}

Point_3 rotate(const Point_3& p, double roll, double pitch, double yaw)
{
    Point_3 rotated = p;

    rotated = rotateX(rotated, roll);
    rotated = rotateY(rotated, pitch);
    rotated = rotateZ(rotated, yaw);

    return rotated;
    
}

BVH::BVH(const Mesh& sm)
{
    std::vector<BVHNode*> nodes;
    
}

std::vector<std::vector<Point_3>> BVH::intersection(const Face& f) const
{

}
