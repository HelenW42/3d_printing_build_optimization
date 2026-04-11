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

    double x = firstChild->center.x() + secondChild->center.x();
    double y = firstChild->center.y() + secondChild->center.y();
    double z = firstChild->center.z() + secondChild->center.z();
    x /= 2.0;
    y /= 2.0;
    z /= 2.0;

    center = Point_3(x, y, z);
    radius = sqrt(CGAL::squared_distance(firstChild->center, secondChild->center)) / 2 + firstChild->radius;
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
    mso.ignore_all_edges(false);
    mso.ignore_all_faces(true);
    while (nodes.size() > 1)
    {
        // for (BVHNode *node : nodes)
        // {
        //     Mesh mesh;
        //     CGAL::make_icosahedron<Mesh, Point_3>(mesh, node->center, node->radius);
        //     CGAL::Subdivision_method_3::Loop_subdivision(
        //         mesh, CGAL::parameters::number_of_iterations(0));
        //     CGAL::add_to_graphics_scene(mesh, gs, mso);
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
    //         mesh, CGAL::parameters::number_of_iterations(1));
    //     CGAL::add_to_graphics_scene(mesh, gs, mso);
    // }
    // std::cerr << sm.number_of_faces() << std::endl;
    // std::cerr << _size << std::endl;

    mso.ignore_all_edges(true);
    mso.ignore_all_faces(false);
    mso.colored_face = [](const Mesh &, typename Mesh::Face_index) -> bool
    { return true; };
    mso.face_color = [](const Mesh &sm, typename Mesh::Face_index fi) -> CGAL::IO::Color
    {
        return CGAL::IO::Color(0x99, 0x99, 0x99);
    };
    CGAL::add_to_graphics_scene(sm, gs, mso);
    CGAL::draw_graphics_scene(gs);

    root = nodes[0];
}

Triangle_3 BVH::getFaceTriangle(const Mesh &sm, const Face &f) const
{
    std::vector<Point_3> faceVerts = SupportsCalc::getVertsOfFace(sm, f);
    assert(faceVerts.size() == 3);

    return Triangle_3(faceVerts[0], faceVerts[1], faceVerts[2]);
}

void BVH::destroy(BVHNode *root)
{
    if (root != nullptr)
    {
        destroy(root->firstChild);
        root->firstChild = nullptr;
        destroy(root->secondChild);
        root->secondChild = nullptr;
        delete root;
    }
}
