#include "Presentation.h"

void Presentation::present(const Mesh &shape, const Mesh &supports, Graphics_scene &gs, bool showPrintBed, bool showSupports, bool showMesh, bool ignoreSupportFaces)
{
    Colored_faces_given_angle gso_mesh(shape);
    gso_mesh.ignore_all_edges(true);

    if (showMesh) CGAL::add_to_graphics_scene(shape, gs, gso_mesh);
    
    if (showSupports) addSupports(supports, gs, ignoreSupportFaces);

    if (showPrintBed) addPrintBed(gs, shape);

    CGAL::draw_graphics_scene(gs);
}

void Presentation::addSupports(const Mesh &supports, Graphics_scene &gs, bool ignoreSupportFaces)
{
    Supports_Scene_Options supports_gso;
    supports_gso.ignore_all_edges(true);
    supports_gso.ignore_all_faces(ignoreSupportFaces);
    CGAL::add_to_graphics_scene(supports, gs, supports_gso);
}

void Presentation::addPrintBed(Graphics_scene &gs, const Mesh &shape)
{
    Mesh printBed;
    
    Printbed_Scene_Options printbed_gso;
    printbed_gso.ignore_all_edges(true);
    
    double minX = INFINITY, minY = INFINITY, maxX = -INFINITY, maxY = -INFINITY;

    for (Mesh::Vertex_index v : shape.vertices())
    {
        if (shape.point(v).x() > maxX) maxX = shape.point(v).x();
        else if (shape.point(v).x() < minX) minX = shape.point(v).x();

        if (shape.point(v).y() > maxY) maxY = shape.point(v).y();
        else if (shape.point(v).y() < minY) minY = shape.point(v).y();
    }

    printBed.add_face(printBed.add_vertex(Point_3(minX, minY, 0)),
                      printBed.add_vertex(Point_3(maxX, minY, 0)),
                      printBed.add_vertex(Point_3(maxX, maxY, 0)),
                      printBed.add_vertex(Point_3(minX, maxY, 0)));
    

    CGAL::add_to_graphics_scene(printBed, gs, printbed_gso);
}

double Presentation::faceAngle(const Mesh &sm, const Face &f)
{
    Vector_3 norm = CGAL::Polygon_mesh_processing::compute_face_normal(f, sm);
    return CGAL::approximate_angle(norm, Vector_3(0, 0, 1));
}
bool Presentation::onPrintBed(const Mesh &sm, const Face &f)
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
bool Presentation::needsSupport(const Mesh &sm, const Face &f)
{
    if (onPrintBed(sm, f))
        return false;
    double angle = faceAngle(sm, f);
    if (angle < 135)
        return false;
    if (fabs(angle - 180) > tol)
        return true;

    return true;
}
