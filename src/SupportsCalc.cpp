#include "SupportsCalc.h"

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
    for (Mesh::Vertex_index v : sm.vertices())
    {
        sm.point(v) += vec;
    }
    // CGAL::Polygon_mesh_processing::transform(translation, sm);
}

void SupportsCalc::tare(Mesh &sm)
{
    double lowestZ = INFINITY;

    for (Mesh::Vertex_index v : sm.vertices())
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
    for (Mesh::Vertex_index v : sm.vertices_around_face(sm.halfedge(f)))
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

Mesh SupportsCalc::supports(const Face &f, const Mesh &sm)
{
    Mesh support;
    std::vector<Mesh::Vertex_index> supportedFace, bedFace;
    int i = 0;
    for (Mesh::Vertex_index v : sm.vertices_around_face(sm.halfedge(f)))
    {
        supportedFace.push_back(support.add_vertex(sm.point(v)));
        Point_3 onBed(sm.point(v).x(), sm.point(v).y(), 0);
        bedFace.push_back(support.add_vertex(onBed));
        i++;
    }

    support.add_face(CGAL::Iterator_range(supportedFace.rbegin(), supportedFace.rend()));
    support.add_face(CGAL::Iterator_range(bedFace.begin(), bedFace.end()));

    std::vector<std::vector<Mesh::Vertex_index>> newFaces;

    for (i = 0; i < supportedFace.size(); i++)
    {
        std::vector<Mesh::Vertex_index> face = {bedFace[(i + 1) % bedFace.size()], supportedFace[i], bedFace[i]};
        newFaces.push_back(face);
        face = {bedFace[(i + 1) % bedFace.size()], supportedFace[(i + 1) % supportedFace.size()], supportedFace[i]};
        newFaces.push_back(face);
    }

    for (i = 0; i < newFaces.size(); i++)
    {
        support.add_face(CGAL::Iterator_range(newFaces[i].rbegin(), newFaces[i].rend()));
    }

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

    volume(supportsMesh);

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
