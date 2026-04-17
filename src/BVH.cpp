#include <CGAL/Subdivision_method_3/subdivision_methods_3.h>
#include <CGAL/boost/graph/generators.h>
#include "BVH.h"

typedef CGAL::Graphics_scene_options<Mesh, typename Mesh::Vertex_index, typename Mesh::Edge_index, typename Mesh::Face_index> Mesh_Scene_Options;

void drawbbox(CGAL::Graphics_scene &scene, const CGAL::Bbox_3 &bbox)
{
    // Extract bounds
    double xmin = bbox.xmin();
    double ymin = bbox.ymin();
    double zmin = bbox.zmin();
    double xmax = bbox.xmax();
    double ymax = bbox.ymax();
    double zmax = bbox.zmax();

    // 8 corners of the box
    Point_3 p000(xmin, ymin, zmin);
    Point_3 p001(xmin, ymin, zmax);
    Point_3 p010(xmin, ymax, zmin);
    Point_3 p011(xmin, ymax, zmax);
    Point_3 p100(xmax, ymin, zmin);
    Point_3 p101(xmax, ymin, zmax);
    Point_3 p110(xmax, ymax, zmin);
    Point_3 p111(xmax, ymax, zmax);

    // Add 12 edges of the box
    scene.add_segment(p000, p001);
    scene.add_segment(p000, p010);
    scene.add_segment(p000, p100);

    scene.add_segment(p111, p110);
    scene.add_segment(p111, p101);
    scene.add_segment(p111, p011);

    scene.add_segment(p001, p011);
    scene.add_segment(p001, p101);

    scene.add_segment(p010, p011);
    scene.add_segment(p010, p110);

    scene.add_segment(p100, p101);
    scene.add_segment(p100, p110);
}

/**
 * Construct an intermediate node
 */
BVHNode::BVHNode(BVHNode *child1, BVHNode *child2)
{
    firstChild = child1;
    secondChild = child2;
    data = Triangle_3();
    setBB();
}

/**
 * Construct a leaf node
 */
BVHNode::BVHNode(const Triangle_3 &_data)
{
    firstChild = secondChild = nullptr;
    data = _data;
    setBB();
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

    return hp.contains(bbox);
}

bool BVHNode::intersects(const std::vector<Halfplane> &hps) const
{
    if (firstChild || secondChild)
    {
        for (Halfplane hp : hps)
        {
            if (!intersects(hp))
                return false;
        }
        return true;
    }
    std::cout << "Constructing query halfplane intersection" << std::endl;
    HalfplaneIntersection intersectTest(hps);
    std::cout << "Finished constructing query halfplane intersection" << std::endl;
    std::cout << "Constructing data halfplane intersection" << std::endl;
    HalfplaneIntersection nodeIntersection(getTriangleHalfplanes(data));
    std::cout << "Finished constructing data halfplane intersection" << std::endl;

    return nodeIntersection.intersects(intersectTest);
}

void BVHNode::setBB()
{
    if (firstChild && secondChild)
    {
        double minx = std::min(firstChild->bbox.xmin(), secondChild->bbox.xmin());
        double miny = std::min(firstChild->bbox.ymin(), secondChild->bbox.ymin());
        double minz = std::min(firstChild->bbox.zmin(), secondChild->bbox.zmin());
        double maxx = std::max(firstChild->bbox.xmax(), secondChild->bbox.xmax());
        double maxy = std::max(firstChild->bbox.ymax(), secondChild->bbox.ymax());
        double maxz = std::max(firstChild->bbox.zmax(), secondChild->bbox.zmax());

        bbox = CGAL::Bbox_3(minx, miny, minz, maxx, maxy, maxz);
    } else if (secondChild)
    {
        bbox = secondChild->bbox;
    } else if (firstChild)
    {
        bbox = firstChild->bbox;
    } else {
        bbox = data.bbox();
    }
}

BVH::BVH(const Mesh &sm)
{
    // Mesh_Scene_Options mso;

    // mso.ignore_all_edges(true);
    // CGAL::add_to_graphics_scene(sm, gs, mso);
    // mso.ignore_all_edges(false);

    // mesh = sm;
    std::list<Face> facesToAdd;

    std::unordered_set<Face> visitedFaces;
    std::unordered_set<Vertex> visitedVerts;

    visitedFaces.insert(Mesh::null_face());
    visitedVerts.insert(Mesh::null_vertex());

    std::vector<Triangle_3> tris;

    _size = 0;

    facesToAdd.push_back(*sm.faces_begin());

    while (!facesToAdd.empty())
    {
        Face curr = facesToAdd.front();
        facesToAdd.pop_front();
        if (visitedFaces.count(curr))
            continue;

        visitedFaces.insert(curr);
        tris.push_back(getFaceTriangle(sm, curr));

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

    root = constructTree(tris);
    // drawbbox(gs, root->bbox);

    std::cerr << sm.number_of_faces() << std::endl;
    std::cerr << _size << std::endl;
    std::cerr << "Min: (" << root->bbox.xmin() << ", " << root->bbox.ymin() << ", " << root->bbox.zmin() << ")" << std::endl;
    std::cerr << "Max: (" << root->bbox.xmax() << ", " << root->bbox.ymax() << ", " << root->bbox.zmax() << ")" << std::endl;
    // CGAL::draw_graphics_scene(gs);
}

BVHNode *BVH::constructTree(const std::vector<Triangle_3> &tris)
{
    if (tris.size() == 1)
    {
        _size++;
        return new BVHNode(tris.back());
    }
    if (tris.size() == 0)
        return nullptr;

    CGAL::Bbox_3 inputBbox;
    for (Triangle_3 tri : tris)
    {
        inputBbox += tri.bbox();
    }

    // drawbbox(gs, inputBbox);

    double xDiff = fabs(inputBbox.xmax() - inputBbox.xmin());
    double yDiff = fabs(inputBbox.ymax() - inputBbox.ymin());
    double zDiff = fabs(inputBbox.zmax() - inputBbox.zmin());

    double diff = std::max(xDiff, yDiff);
    diff = std::max(diff, zDiff);

    Plane_3 splitPlane;
    if (fabs(diff - xDiff) < tol)
    {
        splitPlane = Plane_3(Point_3(inputBbox.xmin() + xDiff / 2.0, inputBbox.ymin(), inputBbox.zmin()), Vector_3(1, 0, 0));
    }
    else if (fabs(diff - yDiff) < tol)
    {
        splitPlane = Plane_3(Point_3(inputBbox.xmin(), inputBbox.ymin() + yDiff / 2.0, inputBbox.zmin()), Vector_3(0, 1, 0));
    }
    else
    {
        splitPlane = Plane_3(Point_3(inputBbox.xmin(), inputBbox.ymin(), inputBbox.zmin() + zDiff / 2.0), Vector_3(0, 0, 1));
    }

    std::vector<Triangle_3> posTris;
    std::vector<Triangle_3> negTris;
    std::vector<Triangle_3> onBoundary;

    for (size_t i = 0; i < tris.size(); i++)
    {
        if (splitPlane.oriented_side(tris[i].vertex(0)) == CGAL::ON_POSITIVE_SIDE 
            && splitPlane.oriented_side(tris[i].vertex(1)) == CGAL::ON_POSITIVE_SIDE
            && splitPlane.oriented_side(tris[i].vertex(2)) == CGAL::ON_POSITIVE_SIDE)
            posTris.push_back(tris[i]);
        else if (splitPlane.oriented_side(tris[i].vertex(0)) == CGAL::ON_NEGATIVE_SIDE 
                 && splitPlane.oriented_side(tris[i].vertex(1)) == CGAL::ON_NEGATIVE_SIDE
                 && splitPlane.oriented_side(tris[i].vertex(2)) == CGAL::ON_NEGATIVE_SIDE)
            negTris.push_back(tris[i]);
        else
            onBoundary.push_back(tris[i]);
    }

    bool posStart = posTris.size() < negTris.size();

    for (size_t i = 0; i < onBoundary.size(); i++)
    {
        if ((i+posStart) % 2) posTris.push_back(onBoundary[i]);
        else negTris.push_back(onBoundary[i]);
    }
    _size++;
    // CGAL::draw_graphics_scene(gs);
    return new BVHNode(constructTree(posTris), constructTree(negTris));
}

std::optional<Triangle_3> BVH::intersectBVH(const std::vector<Halfplane> &hps, const Halfplane &faceHP) const
{
    return doIntersect(root, hps, faceHP);
}

std::optional<Triangle_3> BVH::doIntersect(BVHNode *curr, const std::vector<Halfplane> &hps, const Halfplane &faceHP) const
{
    if (!curr->firstChild && !curr->secondChild)
    {
        return curr->data;
    }

    std::optional<Triangle_3> firstIntersection;
    std::optional<Triangle_3> secondIntersection;

    if (curr->firstChild && curr->firstChild->intersects(hps) && curr->firstChild->intersects(faceHP))
        firstIntersection = doIntersect(curr->firstChild, hps, faceHP);
    if (curr->secondChild && curr->secondChild->intersects(hps) && curr->secondChild->intersects(faceHP))
        secondIntersection = doIntersect(curr->secondChild, hps, faceHP);

    if (!firstIntersection)
        return secondIntersection;
    if (!secondIntersection)
        return firstIntersection;

    if (firstIntersection->supporting_plane().orthogonal_vector().z() > 0 && secondIntersection->supporting_plane().orthogonal_vector().z() <= 0)
        return *firstIntersection;

    if (firstIntersection->supporting_plane().orthogonal_vector().z() <= 0 && secondIntersection->supporting_plane().orthogonal_vector().z() > 0)
        return *secondIntersection;

    if (firstIntersection->supporting_plane().orthogonal_vector().z() > 0 && secondIntersection->supporting_plane().orthogonal_vector().z() > 0)
        return closer(*firstIntersection, *secondIntersection, faceHP);

    return std::optional<Triangle_3>();
}

Triangle_3 BVH::getFaceTriangle(const Mesh &sm, const Face &f) const
{
    std::vector<Point_3> faceVerts = SupportsCalc::getVertsOfFace(sm, f);
    assert(faceVerts.size() == 3);

    return Triangle_3(faceVerts[0], faceVerts[1], faceVerts[2]);
}

Triangle_2 BVH::flattenTri(const Triangle_3& tri) const
{
    return Triangle_2(Point_2(tri[0].x(), tri[0].y()), Point_2(tri[1].x(), tri[1].y()), Point_2(tri[2].x(), tri[2].y()));
}

Point_2 BVH::pointInOverlap(const Triangle_3 &t1, const Triangle_3 &t2) const
{
    Triangle_2 flatT1 = flattenTri(t1), flatT2 = flattenTri(t2);
    CGAL::Object obj = CGAL::intersection(flatT1, flatT2);
    Segment_2 segInt;
    Point_2 pointInt;
    Triangle_2 triInt;
    std::vector<Point_2> pointsInt;

    if (CGAL::assign(segInt, obj))
        return segInt.end();
    if (CGAL::assign(pointInt, obj))
        return pointInt;
    if (CGAL::assign(triInt, obj))
        return triInt[0];
    if (CGAL::assign(pointsInt, obj))
        return pointsInt[0];

    assert(false);
    return Point_2();
}

bool BVH::overlap(const Triangle_3& t1, const Triangle_3 &t2) const
{
    CGAL::Object obj = CGAL::intersection(flattenTri(t1), flattenTri(t2));
    Triangle_2 triInt;
    std::vector<Point_2> pointsInt;
    if (CGAL::assign(triInt, obj)) return true;
    if (CGAL::assign(pointsInt, obj)) return true;
    return false;
}

Point_3 BVH::midpoint(const Point_3 &p1, const Point_3 &p2) const
{
    double x = p1.x() + p2.x();
    double y = p1.y() + p2.y();
    double z = p1.z() + p2.z();

    x /= 2;
    y /= 2;
    z /= 2;

    return Point_3(x, y, z);
}

Triangle_3 BVH::closer(const Triangle_3 &t1, const Triangle_3 t2, const Halfplane &face) const
{
    if (overlap(t1, t2))
    {
        Point_3 midpoints[3];

        midpoints[0] = midpoint(t1[0], t2[0]);
        midpoints[1] = midpoint(t1[1], t2[1]);
        midpoints[2] = midpoint(t1[2], t2[2]);

        Plane_3 dividingPlane(midpoints[0], midpoints[1], midpoints[3]);

        Point_2 intPoint = pointInOverlap(t1, t2);

        Point_3 orientationPoint(intPoint.x(), intPoint.y(), face.getZ(intPoint.x(), intPoint.y()));

        Halfplane upwardsRegion(dividingPlane, orientationPoint);

        if (upwardsRegion.contains(t1))
            return t1;
        return t2;
    }
    return t1;
}

std::vector<Halfplane> BVHNode::getTriangleHalfplanes(const Triangle_3& tri) const
{
    std::vector<Halfplane> hps;

    for (int i = 0; i < 3; i++)
    {
        Plane_3 plane(tri.vertex(i), tri.vertex(i+1),
                      Point_3(tri.vertex(i).x(), tri.vertex(i).y(), 0));
        hps.emplace_back(plane, tri.vertex(i + 2));
    }

    return hps;
}
