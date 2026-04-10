#include "BVH.h"

/**
 * Construct an intermediate node
 */
BVHNode::BVHNode(BVHNode* child1, BVHNode* child2)
{
    children[0] = child1;
    children[1] = child2;
    data = Triangle_3();

    // TODO: calculate the new radius and center from the child nodes' radii and centers
}

/**
 * Construct a leaf node
 */
BVHNode::BVHNode(const Triangle_3& _data)
{
    children[0] = children[1] = NULL;
    data = _data;

    
}

/**
 * 
 */
bool BVHNode::intersects(const Halfplane& hp) const
{
    
}

void BVHNode::setCenterAndRadius(const Triangle_3& tri)
{

}

void BVHNode::setCenterAndRadius()
{
    assert (children[0] != NULL);
    assert (children[1] != NULL);
}

BVH::BVH(const Mesh& sm)
{

}

std::vector<std::vector<Point_3>> BVH::intersection(const Face& f) const
{

}
