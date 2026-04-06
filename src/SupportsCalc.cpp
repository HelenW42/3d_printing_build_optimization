#include "SupportsCalc.h"
#include "Halfplane.h"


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
    if (onPrintBed(f, sm)) return false;
    double angle = faceAngle(f, sm);
    if (angle < 135)
        return false;
    if (fabs(angle - 180) > tol)
        return true;

    return true;
}

bool intersect(const Triangle_2& t1, const Triangle_2& t2)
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

bool SupportsCalc::doesOverhang(const Mesh& sm, const Face& face1, const Face& face2)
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

    std::vector<Point_2> flatFace1, flatFace2;

    for (int i = 0; i < face1Verts.size(); i++)
    {
        flatFace1.emplace_back(face1Verts[i].x(), face1Verts[i].y());
        flatFace2.emplace_back(face2Verts[i].x(), face2Verts[i].y());
    }

    return intersect(Triangle_2(flatFace1[0],flatFace1[1],flatFace1[2]), Triangle_2(flatFace2[0],flatFace2[1],flatFace2[2]));
}


std::vector<Point_3> SupportsCalc::upperFace(const Mesh& sm, const Face& upper, const Face& lower)
{
    return lowerFace(sm, lower, upper);
}

std::vector<Point_3> SupportsCalc::lowerFace(const Mesh& sm, const Face& upper, const Face& lower)
{
    std::vector<Point_3> lowerVerts, upperVerts;
    std::vector<Halfplane> upperFaceHalfplanes;
    std::vector<Point_3> lowerFace;
    std::vector<Segment_3> lowerFaceSegments;

    for (Vertex upperVert : sm.vertices_around_face(sm.halfedge(upper)))
    {
        upperVerts.push_back(sm.point(upperVert));
    }
    
    for (Vertex lowerVert : sm.vertices_around_face(sm.halfedge(lower)))
    {
        lowerVerts.push_back(sm.point(lowerVert));
    }
    
    for (int i = 0; i < upperVerts.size(); i++)
    {
        Plane_3 plane(upperVerts[i], upperVerts[(i+1)%upperVerts.size()],
                Point_3(upperVerts[i].x(), upperVerts[i].y(), 0));
        upperFaceHalfplanes.emplace_back(plane, upperVerts[(i+2)%upperVerts.size()]);
    }

    for (int i = 0; i < lowerVerts.size(); i++)
    {
        lowerFaceSegments.emplace_back(lowerVerts[i], lowerVerts[(i+1)%lowerVerts.size()]);
    }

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
        if (CGAL::squared_distance(lowerFace.back(), lowerFaceSegments[i].source()) > tol)
            lowerFace.push_back(lowerFaceSegments[i].source());
        if (CGAL::squared_distance(lowerFace.back(), lowerFaceSegments[i].end()) > tol)
            lowerFace.push_back(lowerFaceSegments[i].end());
    }

    return lowerFace;
}

Mesh SupportsCalc::supports(const Face &f, const Mesh &sm)
{
    Mesh support;

    for (Face f2: sm.faces())
    {
        if (f2 == f) continue;
        if (!doesOverhang(sm, f, f2)) continue;

        Mesh tmpSupport;
        std::vector<Vertex> lower, upper;

        for (Point_3 p : upperFace(sm, f, f2))
        {
            upper.push_back(tmpSupport.add_vertex(p));
        }

        for (Point_3 p : lowerFace(sm, f, f2))
        {
            lower.push_back(tmpSupport.add_vertex(p));
        }

        tmpSupport.add_face(CGAL::Iterator_range(upper.rbegin(), upper.rend()));
        tmpSupport.add_face(CGAL::Iterator_range(lower.begin(), lower.end()));
        formPrism(tmpSupport, upper, lower);
        support.join(tmpSupport);
    }

    if (!support.is_empty()) return support;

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

void SupportsCalc::formPrism(Mesh& mesh, const std::vector<Vertex>& upperFace, const std::vector<Vertex>& lowerFace)
{
    std::vector<std::vector<Vertex>> newFaces;
    int i;
    for (i = 0; i < upperFace.size(); i++)
    {
        std::vector<Vertex> face = {lowerFace[(i + 1) % lowerFace.size()], upperFace[i], lowerFace[i]};
        newFaces.push_back(face);
        face = {lowerFace[(i + 1) % lowerFace.size()], upperFace[(i + 1) % upperFace.size()], upperFace[i]};
        newFaces.push_back(face);
    }

    for (i = 0; i < newFaces.size(); i++)
    {
        mesh.add_face(CGAL::Iterator_range(newFaces[i].rbegin(), newFaces[i].rend()));
    }
}
