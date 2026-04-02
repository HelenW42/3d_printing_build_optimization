#include "SupportsCalc.h"
#include <CGAL/Polygon_mesh_processing/compute_normal.h>

void SupportsCalc::rotate(Mesh &sm, double theta, double phi)
{
}

void SupportsCalc::translate(Mesh &sm, double x, double y, double z)
{
}

void SupportsCalc::translate(const Kernel::Vector_3 &vec)
{
}

double SupportsCalc::faceAngle(const Face &f, const Mesh &sm)
{
    Vector_3 norm = CGAL::Polygon_mesh_processing::compute_face_normal(f, sm);
    return CGAL::approximate_angle(norm, Vector_3(0, 0, 1));
}

/**
 * Returns true if the given face makes an angle greater than 45 degrees with
 * the horizontal and is not on the print bed.
 */
bool SupportsCalc::needsSupport(const Face &f, const Mesh &sm)
{
    double angle = faceAngle(f, sm);
    if (angle < 135)
        return false;
    if (fabs(angle - 180) > tol)
        return true;

    for (Mesh::Vertex_index v : sm.vertices_around_face(sm.halfedge(f)))
    {
        if (sm.point(v).z() < tol)
            return false;
    }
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
        if (support.add_face(CGAL::Iterator_range(newFaces[i].rbegin(), newFaces[i].rend())) == Mesh::null_face())
        {
            std::cout << "Failed" << std::endl;
        }
        else {
            std::cout << "Succeeded" << std::endl;
        }
        for (Mesh::Vertex_index v : newFaces[i]) std::cout << v << ": " << support.point(v) << " ";
        std::cout << std::endl;
    }

    return support;
}

Mesh SupportsCalc::totalSupports(const Mesh &sm)
{
}
