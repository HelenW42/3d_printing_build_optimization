#include "BVH.h"
#include <CGAL/Subdivision_method_3/subdivision_methods_3.h>
#include <CGAL/boost/graph/generators.h>
typedef CGAL::Graphics_scene_options<Mesh, typename Mesh::Vertex_index, typename Mesh::Edge_index, typename Mesh::Face_index> Mesh_Scene_Options;

/**
 * Construct an intermediate node
 */
BVHNode::BVHNode(BVHNode *child1, BVHNode *child2)
{
    firstChild = child1;
    secondChild = child2;
    data = Triangle_3();
    setCenterAndRadius();
}

/**
 * Construct a leaf node
 */
BVHNode::BVHNode(const Triangle_3 &_data)
{
    firstChild = secondChild = nullptr;
    data = _data;
    setCenterAndRadius();
}

/**
 * returns true if the node intersects the halfplane
 */
bool BVHNode::intersects(const Halfplane &hp) const
{
    if (firstChild == nullptr && secondChild == nullptr) 
    {
        return hp.contains(data[0]) || hp.contains(data[1]) || hp.contains(data[2]);
    }
    return hp.contains(center + hp.plane.orthogonal_vector() * radius);
    
}

bool BVHNode::intersects(const std::vector<Halfplane> &hps) const
{
    for (Halfplane hp : hps)
    {
        if (!intersects(hp))
            return false;
    }
    return true;
}

void BVHNode::setCenterAndRadius()
{
    if (!firstChild)
    {
        Circle_3 circum(data[0], data[1], data[2]);

        radius = sqrt(circum.squared_radius());
        center = circum.center();
        return;
    }

    assert(firstChild != nullptr);
    assert(secondChild != nullptr);

    if (CGAL::squared_distance(secondChild->center, firstChild->center) < tol)
    {
        center = firstChild->center;
        radius = std::max(firstChild->radius, secondChild->radius);
        return;
    }

    Vector_3 centerChordNorm = secondChild->center - firstChild->center;
    std::cout << centerChordNorm << std::endl;
    centerChordNorm /= sqrt(CGAL::squared_length(centerChordNorm));

    Point_3 diameterPoint1 = firstChild->center - firstChild->radius * centerChordNorm;
    Point_3 diameterPoint2 = secondChild->center + secondChild->radius * centerChordNorm;

    double x = diameterPoint1.x() + diameterPoint2.x();
    double y = diameterPoint1.y() + diameterPoint2.y();
    double z = diameterPoint1.z() + diameterPoint2.z();

    x /= 2.0;
    y /= 2.0;
    z /= 2.0;

    center = Point_3(x, y, z);
    radius = sqrt(CGAL::squared_distance(diameterPoint1, diameterPoint2)) / 2;
}

BVH::BVH(const Mesh &sm)
{
    std::vector<BVHNode *> nodes;
    std::list<Face> facesToAdd;

    std::unordered_set<Face> visitedFaces;
    std::unordered_set<Vertex> visitedVerts;

    _size = 0;

    facesToAdd.push_back(*sm.faces_begin());

    while (!facesToAdd.empty())
    {
        Face curr = facesToAdd.front();
        facesToAdd.pop_front();
        if (visitedFaces.count(curr))
            continue;
        visitedFaces.insert(curr);
        nodes.push_back(new BVHNode(getFaceTriangle(sm, curr)));

        for (Vertex v : sm.vertices_around_face(sm.halfedge(curr)))
        {
            if (visitedVerts.count(v))
                continue;
            visitedVerts.insert(v);
            for (Face f : sm.faces_around_target(sm.halfedge(v)))
            {
                if (visitedFaces.count(f))
                    continue;
                visitedFaces.insert(curr);
                facesToAdd.push_back(f);
            }
        }
    }

    _size += nodes.size();

    CGAL::Graphics_scene gs;
    Mesh_Scene_Options mso;
    mso.ignore_all_edges(true);
    mso.ignore_all_faces(true);
    mso.colored_face = [](const Mesh &, typename Mesh::Face_index) -> bool
    { return true; };

    mso.colored_edge = [](const Mesh &, typename Mesh::Edge_index) -> bool
    { return true; };
    int i = 0;
    CGAL::IO::Color colors[7] = {CGAL::IO::red(), CGAL::IO::orange(), CGAL::IO::yellow(), CGAL::IO::green(), CGAL::IO::blue(), CGAL::IO::violet()};
    while (nodes.size() > 1)
    {
        // for (BVHNode *node : nodes)
        // {
        //     mso.edge_color = [i, colors](const Mesh &sm, typename Mesh::Edge_index fi) -> CGAL::IO::Color
        //     {
        //         return colors[i];
        //     };
        //     Mesh mesh;
        //     CGAL::make_icosahedron<Mesh, Point_3>(mesh, node->center, node->radius);
        //     CGAL::Subdivision_method_3::Loop_subdivision(
        //         mesh, CGAL::parameters::number_of_iterations(0));
        //     CGAL::add_to_graphics_scene(mesh, gs, mso);
        //     i++;
        //     i %= 8;
        // }
        std::vector<BVHNode *> tmp;
        for (int i = 0; i < nodes.size() - 1; i += 2)
        {
            tmp.push_back(new BVHNode(nodes[i], nodes[i + 1]));
        }
        nodes = tmp;
        _size += nodes.size();
    }

    // for (BVHNode *node : nodes)
    // {
    //     Mesh mesh;
    //     CGAL::make_icosahedron<Mesh, Point_3>(mesh, node->center, node->radius);
    //     CGAL::Subdivision_method_3::Loop_subdivision(
    //         mesh, CGAL::parameters::number_of_iterations(0));
    //     CGAL::add_to_graphics_scene(mesh, gs, mso);
    // }
    root = nodes[0];

    std::cerr << sm.number_of_faces() << std::endl;
    std::cerr << _size << std::endl;
    std::cerr << "Radius: " << root->radius << std::endl;
    std::cerr << "Center: " << root->center << std::endl;

    // // mso.ignore_all_edges(true);
    // mso.ignore_all_faces(false);
    // mso.face_color = [](const Mesh &sm, typename Mesh::Face_index fi) -> CGAL::IO::Color
    // {
    //     return CGAL::IO::Color(0x99, 0x99, 0x99);
    // };
    // CGAL::add_to_graphics_scene(sm, gs, mso);
    // CGAL::draw_graphics_scene(gs);
}

Triangle_3 BVH::intersectBVH(const std::vector<Halfplane>& hps, const Halfplane& faceHP) const
{
    return doIntersect(root, hps, faceHP);
}

Triangle_3 BVH::doIntersect(BVHNode* curr, const std::vector<Halfplane>& hps, const Halfplane& faceHP) const
{
    if (curr->data != Triangle_3())
    {
        return curr->data;
    }
    
    Triangle_3 firstIntersection = Triangle_3();
    Triangle_3 secondIntersection = Triangle_3();

    if (curr->firstChild && curr->firstChild->intersects(hps)) firstIntersection = doIntersect(curr->firstChild, hps, faceHP);
    if (curr->secondChild && curr->secondChild->intersects(hps)) secondIntersection = doIntersect(curr->secondChild, hps, faceHP);

    if (firstIntersection == Triangle_3()) return secondIntersection;
    if (secondIntersection == Triangle_3()) return firstIntersection;

    if (firstIntersection.supporting_plane().orthogonal_vector().z() > 0 && secondIntersection.supporting_plane().orthogonal_vector().z() > 0) 
        return closer(firstIntersection, secondIntersection, faceHP);
    
    return Triangle_3();
}


Triangle_3 BVH::getFaceTriangle(const Mesh &sm, const Face &f) const
{
    std::vector<Point_3> faceVerts = SupportsCalc::getVertsOfFace(sm, f);
    assert(faceVerts.size() == 3);

    return Triangle_3(faceVerts[0], faceVerts[1], faceVerts[2]);
}

Point_2 BVH::pointInIntersection(const Triangle_2& t1, const Triangle_2& t2) const
{
    CGAL::Object obj = CGAL::intersection(t1, t2);
    Segment_2 segInt;
    Point_2 pointInt;
    Triangle_2 triInt;
    std::vector<Point_2> pointsInt;

    if (CGAL::assign(segInt, obj)) return segInt.end();
    if (CGAL::assign(pointInt, obj)) return pointInt;
    if (CGAL::assign(triInt, obj)) return triInt[0];
    if (CGAL::assign(pointsInt, obj)) return pointsInt[0];

    assert(false);
    return Point_2();
}

Point_3 BVH::midpoint(const Point_3& p1, const Point_3& p2) const
{
    double x = p1.x() + p2.x();
    double y = p1.y() + p2.y();
    double z = p1.z() + p2.z();

    x /= 2;
    y /= 2;
    z /= 2;

    return Point_3(x, y, z);
}

Triangle_3 BVH::closer(const Triangle_3& t1, const Triangle_3 t2, const Halfplane& face) const
{
    Triangle_2 flatFirst(Point_2(t1[0].x(), t1[0].y(), t1[0].z()),
                         Point_2(t1[1].x(), t1[1].y(), t1[1].z()),
                         Point_2(t1[2].x(), t1[2].y(), t1[2].z()));

    Triangle_2 flatSecond(Point_2(t2[0].x(), t2[0].y(), t2[0].z()),
                          Point_2(t2[1].x(), t2[1].y(), t2[1].z()),
                          Point_2(t2[2].x(), t2[2].y(), t2[2].z()));

    if (CGAL::do_intersect(flatFirst, flatSecond))
    {
        Point_3 midpoints[3];

        midpoints[0] = midpoint(t1[0], t2[0]);
        midpoints[1] = midpoint(t1[1], t2[1]);
        midpoints[2] = midpoint(t1[2], t2[2]);

        Plane_3 dividingPlane(midpoints[0], midpoints[1], midpoints[3]);

        Point_2 intPoint = pointInIntersection(flatFirst, flatSecond);

        Point_3 orientationPoint(intPoint.x(), intPoint.y(), face.getZ(intPoint.x(), intPoint.y()));

        Halfplane upwardsRegion(dividingPlane, orientationPoint);

        if (upwardsRegion.contains(t1)) return t1;
        return t2;
    }
    return t1;
}
