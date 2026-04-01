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
    Mesh::Vertex_index supportedFace[3], bedFace[3];
    int i = 0;
    for (Mesh::Vertex_index v : sm.vertices_around_face(sm.halfedge(f)))
    {
        supportedFace[i] = support.add_vertex(sm.point(v));
        Point_3 onBed(sm.point(v).x(), sm.point(v).y(), 0);
        bedFace[i] = support.add_vertex(onBed);
        i++;
    }

    support.add_face(supportedFace[0], supportedFace[1], supportedFace[2]);
    support.add_face(bedFace[0], bedFace[1], bedFace[2]);

    for (i = 0; i < 3; i++) {
        support.add_face(supportedFace[i], supportedFace[(i+1)%3], bedFace[(i+1)%3], bedFace[i]);
    }

    return support;
}

Mesh SupportsCalc::totalSupports(const Mesh &sm)
{
}
