#ifndef SUPPORTSCALC_H
#define SUPPORTSCALC_H

#include <CGAL/Simple_cartesian.h>
#include <CGAL/Aff_transformation_3.h>
#include <CGAL/Polygon_mesh_processing/compute_normal.h>
#include <CGAL/Polygon_mesh_processing/transform.h>
#include <CGAL/Surface_mesh.h>
#include <CGAL/draw_surface_mesh.h>

typedef CGAL::Simple_cartesian<double> Kernel;
typedef Kernel::Point_3 Point_3;
typedef CGAL::Vector_3<Kernel> Vector_3;
typedef CGAL::Surface_mesh<Point_3> Mesh;
typedef Mesh::Face_index Face;
typedef Mesh::Vertex_index Vertex;
typedef CGAL::Aff_transformation_3<Kernel> Transform;

#define tol 0.0000001

/**
 * Utility class for calculating supports
 */
class SupportsCalc {
public:
    // rotates the mesh by theta from the x-axis and phi from the y-axis
    static void rotate(Mesh& sm, double theta, double phi);

    // translates the mesh by 
    static void translate(Mesh& sm, double x, double y, double z);
    static void translate(Mesh& sm, const Vector_3& vec);

    // shifts the mesh so that at least one vertex is touching the print bed
    static void tare(Mesh& sm);

    // calculates the angle of the face from the vertical
    static double faceAngle(const Face& f, const Mesh& sm);

    // calculates the volume of a surface mesh
    static double volume(const Mesh& sm);

    // determines whether the face is resting on the print bed
    static bool onPrintBed(const Face& f, const Mesh& sm);

    // determines whether the face needs supports
    static bool needsSupport(const Face& f, const Mesh& sm);

    // calculates the supports required for a particular face
    static Mesh supports(const Face& f, const Mesh& sm);

    // calculates the total supports required by the entire structure
    static Mesh totalSupports(const Mesh& sm, int& numSupported);
};

#endif