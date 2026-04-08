#include "SupportsCalc.h"

typedef CGAL::Graphics_scene_options<Mesh, typename Mesh::Vertex_index, typename Mesh::Edge_index, typename Mesh::Face_index> Mesh_Scene_Options;

void SupportsCalc::rotate(Mesh &sm, double theta, double phi)
{
}

void SupportsCalc::translate(Mesh &sm, double x, double y, double z)
{
    Vector_3 translation(x, y, z);
    translate(sm, translation);
}

void SupportsCalc::translate(Mesh &sm, const Vector_3 &vec)
{
    Transform translation(CGAL::TRANSLATION, vec);
    for (Vertex v : sm.vertices())
    {
        sm.point(v) += vec;
    }
}

void SupportsCalc::tare(Mesh &sm)
{
    double lowestZ = INFINITY;

    for (Vertex v : sm.vertices())
    {
        if (sm.point(v).z() < lowestZ)
            lowestZ = sm.point(v).z();
    }

    SupportsCalc::translate(sm, 0, 0, -lowestZ);
}

double SupportsCalc::faceAngle(const Face &f, const Mesh &sm)
{
    Vector_3 norm = CGAL::Polygon_mesh_processing::compute_face_normal(f, sm);
    return CGAL::approximate_angle(norm, Vector_3(0, 0, 1));
}

bool SupportsCalc::onPrintBed(const Face &f, const Mesh &sm)
{
    for (Vertex v : sm.vertices_around_face(sm.halfedge(f)))
    {
        if (sm.point(v).z() > tol)
            return false;
    }
    return true;
}

/**
 * Returns true if the given face makes an angle greater than 45 degrees with
 * the horizontal and is not on the print bed.
 */
bool SupportsCalc::needsSupport(const Face &f, const Mesh &sm)
{
    if (onPrintBed(f, sm))
        return false;
    double angle = faceAngle(f, sm);
    if (angle < 135)
        return false;
    if (fabs(angle - 180) > tol)
        return true;

    return true;
}

bool intersect(const Triangle_2 &t1, const Triangle_2 &t2)
{
    CGAL::Object obj = CGAL::intersection(t1, t2);
    Triangle_2 triInt;
    std::vector<Point_2> pointsInt;
    if (CGAL::assign(triInt, obj))
        return true;
    if (CGAL::assign(pointsInt, obj))
        return true;

    return false;
}

bool SupportsCalc::doesOverhang(const Mesh &sm, const Face &face1, const Face &face2)
{
    std::vector<Point_3> face1Verts, face2Verts;
    for (Vertex v : sm.vertices_around_face(sm.halfedge(face1)))
    {
        face1Verts.push_back(sm.point(v));
    }

    for (Vertex v : sm.vertices_around_face(sm.halfedge(face2)))
    {
        face2Verts.push_back(sm.point(v));
    }

    Plane_3 plane(*std::min_element(face1Verts.begin(), face1Verts.end()), Vector_3(0, 0, -1));
    for (int i = 0; i < face2Verts.size(); i++)
    {
        if (!plane.has_on_positive_side(face2Verts[i]))
        {
            return false;
        }
    }

    assert(face1Verts.size() == face2Verts.size());
    std::vector<Point_2> flatFace1, flatFace2;

    for (int i = 0; i < face1Verts.size(); i++)
    {
        flatFace1.emplace_back(face1Verts[i].x(), face1Verts[i].y());
        flatFace2.emplace_back(face2Verts[i].x(), face2Verts[i].y());
    }

    return intersect(Triangle_2(flatFace1[0], flatFace1[1], flatFace1[2]), Triangle_2(flatFace2[0], flatFace2[1], flatFace2[2]));
}

void SupportsCalc::addFace(Mesh &sm, const std::vector<Vertex> &face)
{
    if (face.size() <= 1)
        return;
    for (int i = 1; i < face.size() - 1; i++)
    {
        sm.add_face(face[0], face[i], face[i + 1]);
    }
}

std::vector<Point_3> SupportsCalc::upperFace(const Mesh &sm, const Face &upper, const Face &lower)
{
    Plane_3 upperPlane(sm.point(sm.source(sm.halfedge(upper))), CGAL::Polygon_mesh_processing::compute_face_normal(upper, sm));
    std::vector<Point_3> upperVerts;
    for (Point_3 p : lowerFace(sm, upper, lower))
    {
        upperVerts.push_back(Point_3(p.x(), p.y(), getPlaneZ(upperPlane, p.x(), p.y())));
    }
    return upperVerts;
}

std::vector<Point_3> SupportsCalc::lowerFace(const Mesh &sm, const Face &upper, const Face &lower)
{
    std::vector<Point_3> lowerVerts = getVertsOfFace(sm, lower), upperVerts = getVertsOfFace(sm, upper);
    std::vector<Halfplane> upperFaceHalfplanes = getHalfplanesOfFaceEdges(sm, upperVerts);
    std::vector<Point_3> lowerFace, upperFace;
    std::vector<Segment_3> lowerFaceSegments = getSegmentsOfFaceEdges(sm, lowerVerts);


    for (int i = 0; i < upperFaceHalfplanes.size(); i++)
    {
        for (int j = 0; j < lowerFaceSegments.size(); j++)
        {
            lowerFaceSegments[j] = upperFaceHalfplanes[i].intersection(lowerFaceSegments[j]);
        }
    }

    lowerFace.push_back(lowerFaceSegments[0].source());

    for (int i = 0; i < lowerFaceSegments.size(); i++)
    {
        if (lowerFaceSegments[i] == Segment_3())
            continue;

        bool containsSource = false, containsEnd = false;
        for (int j = 0; j < lowerFace.size(); j++)
        {
            if (CGAL::squared_distance(lowerFaceSegments[i].source(), lowerFace[j]) < tol) containsSource = true;
            if (CGAL::squared_distance(lowerFaceSegments[i].end(), lowerFace[j]) < tol) containsEnd = true;
        }
        if (!containsSource) lowerFace.push_back(lowerFaceSegments[i].source());
        if (!containsEnd) lowerFace.push_back(lowerFaceSegments[i].end());
    }

    for (Point_3 p : lowerFace)
        std::cerr << "(" << p << ")" << " ";
    std::cerr << std::endl;

    std::cout << "Face size: " << lowerFace.size() << std::endl;

    return lowerFace;
}

Mesh SupportsCalc::supports(const Face &f, const Mesh &sm)
{
    Mesh support;

    for (Face f2 : sm.faces())
    {
        if (f2 == f)
            continue;
        if (!doesOverhang(sm, f, f2))
            continue;

        Mesh tmpSupport;
        std::vector<Vertex> lower, upper;
        int i = 0;
        std::cerr << "Calculating upper face" << std::endl;
        for (Point_3 p : upperFace(sm, f, f2))
        {
            i++;
            upper.push_back(tmpSupport.add_vertex(p));
        }
        std::cerr << "Finished calculating upper face, upper face size: " << i << std::endl;

        i = 0;
        std::cerr << "Calculating lower face" << std::endl;
        for (Point_3 p : lowerFace(sm, f, f2))
        {
            i++;
            lower.push_back(tmpSupport.add_vertex(p));
        }
        std::cerr << "Finished calculating lower face, lower face size: " << i << std::endl;

        // std::reverse(upper.begin(), upper.end());
        std::reverse(lower.begin(), lower.end());
        addFace(tmpSupport, upper);
        addFace(tmpSupport, lower);

        std::cout << upper.size() << " " << lower.size() << std::endl;

        // if (upper.size() == lower.size())
        // {
        //     std::cerr << "Generating prism" << std::endl;
        //     formPrism(tmpSupport, upper, lower);
        //     std::cerr << "Finished generating prism" << std::endl;
        // }
        Mesh_Scene_Options mso;
        mso.ignore_all_edges(true);
        CGAL::draw(tmpSupport, mso);
        support.join(tmpSupport);
    }

    if (!support.is_empty())
        return support;

    std::vector<Vertex> supportedFace, bedFace;
    for (Vertex v : sm.vertices_around_face(sm.halfedge(f)))
    {
        supportedFace.push_back(support.add_vertex(sm.point(v)));
        Point_3 onBed(sm.point(v).x(), sm.point(v).y(), 0);
        bedFace.push_back(support.add_vertex(onBed));
    }

    support.add_face(CGAL::Iterator_range(supportedFace.rbegin(), supportedFace.rend()));
    support.add_face(CGAL::Iterator_range(bedFace.begin(), bedFace.end()));

    formPrism(support, supportedFace, bedFace);

    return support;
}

Mesh SupportsCalc::totalSupports(const Mesh &sm, int &numSupported)
{
    Mesh supportsMesh;
    for (Face f : sm.faces())
    {
        if (needsSupport(f, sm))
        {
            numSupported++;
            supportsMesh.join(supports(f, sm));
        }
    }

    return supportsMesh;
}

double SupportsCalc::volume(const Mesh &sm)
{
    double volume = 0;
    for (Face f : sm.faces())
    {
        std::vector<Vector_3> points;
        for (Vertex v : sm.vertices_around_face(sm.halfedge(f)))
        {
            points.push_back(Vector_3(sm.point(v).x(), sm.point(v).y(), sm.point(v).z()));
        }
        assert(points.size() == 3);

        volume += CGAL::scalar_product(points[0], CGAL::cross_product(points[1], points[2])) / 6.0;
    }

    return fabs(volume);
}

void SupportsCalc::formPrism(Mesh &mesh, const std::vector<Vertex> &upperFace, const std::vector<Vertex> &lowerFace)
{
    std::vector<std::vector<Vertex>> newFaces;

    for (int i = 0; i < std::min(upperFace.size(), lowerFace.size()); i++)
    {
        std::vector<Vertex> face = {lowerFace[(i + 1) % lowerFace.size()], upperFace[i], lowerFace[i]};
        newFaces.push_back(face);
        face = {lowerFace[(i + 1) % lowerFace.size()], upperFace[(i + 1) % upperFace.size()], upperFace[i]};
        newFaces.push_back(face);
    }

    for (int i = 0; i < newFaces.size(); i++)
    {
        mesh.add_face(CGAL::Iterator_range(newFaces[i].rbegin(), newFaces[i].rend()));
    }
}

std::vector<Point_3> SupportsCalc::getVertsOfFace(const Mesh& sm, const Face& f)
{
    std::vector<Point_3> verts;


    for (Vertex vert : sm.vertices_around_face(sm.halfedge(f)))
    {
        verts.push_back(sm.point(vert));
    }

    return verts;
}

std::vector<Halfplane> SupportsCalc::getHalfplanesOfFaceEdges(const Mesh& sm, const std::vector<Point_3>& faceVerts)
{
    std::vector<Halfplane> faceHalfplanes;

    for (int i = 0; i < faceVerts.size(); i++)
    {
        Plane_3 plane(faceVerts[i], faceVerts[(i + 1) % faceVerts.size()],
                      Point_3(faceVerts[i].x(), faceVerts[i].y(), 0));
        faceHalfplanes.emplace_back(plane, faceVerts[(i + 2) % faceVerts.size()]);
    }

    return faceHalfplanes;
}

std::vector<Segment_3> SupportsCalc::getSegmentsOfFaceEdges(const Mesh& sm, const std::vector<Point_3>& faceVerts)
{
    std::vector<Segment_3> faceSegments;

    for (int i = 0; i < faceVerts.size(); i++)
    {
        faceSegments.emplace_back(faceVerts[i], faceVerts[(i + 1) % faceVerts.size()]);
    }

    return faceSegments;
}

inline double SupportsCalc::getPlaneZ(const Plane_3& p, double x, double y)
{
    return (p.a()*x + p.b()*y + p.d())/(-p.c());
}
