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

double SupportsCalc::faceAngle(const Face &f, const Mesh& sm)
{
    Vector_3 norm = CGAL::Polygon_mesh_processing::compute_face_normal(f, sm);
    return CGAL::approximate_angle(norm, Vector_3(0, 0 ,1));
}

/**
 * Returns true if the given face makes an angle greater than 45 degrees with
 * the horizontal and is not on the print bed.
 */
bool SupportsCalc::needsSupport(const Face &f, const Mesh& sm)
{
    double angle = faceAngle(f, sm);
    if (angle < 135) return false;
    if (fabs(angle - 180) > tol) return true;

    for (Mesh::Vertex_index v : sm.vertices_around_face(sm.halfedge(f)))
    {
        if (sm.point(v).z() < tol) return false;
    }
    return true;
}

Mesh SupportsCalc::supports(const Face &f, const Mesh& sm)
{
    Mesh support;
    std::unordered_map<Mesh::Vertex_index, Mesh::Vertex_index> originalToNew;
    std::unordered_map<Mesh::Vertex_index, Mesh::Vertex_index> faceToBed;

    for (Mesh::Vertex_index v : sm.vertices_around_face(sm.halfedge(f)))
    {
        originalToNew[v] = support.add_vertex(sm.point(v));
        Point_3 onBed(sm.point(v).x(), sm.point(v).y(), 0);
        faceToBed[originalToNew[v]] = support.add_vertex(onBed);
    }

    std::vector<Mesh::Vertex_index> bedVerts;
    for (std::unordered_map<Mesh::Vertex_index, Mesh::Vertex_index>::iterator vitr = faceToBed.begin(); vitr != faceToBed.end(); ++vitr)
    {
        bedVerts.push_back(faceToBed[vitr->first]);
    }

    support.add_face(CGAL::Iterator_range(faceToBed))

    return support;
}

Mesh SupportsCalc::totalSupports(const Mesh &sm)
{
}
