#ifndef SUPPORTSCALC_H
#define SUPPORTSCALC_H

#include <CGAL/Simple_cartesian.h>
#include <CGAL/Aff_transformation_3.h>
#include <CGAL/Polygon_mesh_processing/compute_normal.h>
#include <CGAL/Polygon_mesh_processing/measure.h>
#include <CGAL/Surface_mesh.h>
#include <CGAL/draw_surface_mesh.h>

#include "Halfplane.h"
#include "BVH.h"

typedef CGAL::Simple_cartesian<double> Kernel;
typedef CGAL::Point_3<Kernel> Point_3;
typedef CGAL::Ray_3<Kernel> Ray_3;
typedef Kernel::Segment_2 Segment_2;
typedef Kernel::Point_2 Point_2;
typedef Kernel::Triangle_2 Triangle_2;
typedef CGAL::Vector_3<Kernel> Vector_3;
typedef CGAL::Surface_mesh<Point_3> Mesh;
typedef Mesh::Face_index Face;
typedef Mesh::Vertex_index Vertex;
typedef CGAL::Aff_transformation_3<Kernel> Transform;

#define tol 0.0000001
class BVH;

/**
 * Utility class for calculating supports
 */
class SupportsCalc
{
public:
    SupportsCalc(const Mesh& _sm) : sm(_sm), meshBVH(sm)
    {
        supportsGridXOffset = supportsGridYOffset = std::min((meshBVH.bbox().xmax() - meshBVH.bbox().xmin()),
                                                             (meshBVH.bbox().ymax() - meshBVH.bbox().ymin()))/200;
    };
    // rotates the mesh by theta from the x-axis and phi from the y-axis
    void rotate(double theta, double phi);

    // translates the mesh by
    static void translate(Mesh& sm, double x, double y, double z);
    static void translate(Mesh& sm, const Vector_3 &vec);

    // shifts the mesh so that the lowest vertex is touching the print bed
    static void tare(Mesh& sm);

    // calculates the angle of the face from the vertical
    static double faceAngle(const Mesh& sm, const Face &f);

    // calculates the volume of a surface mesh
    static double volume(const Mesh& mesh);

    // determines whether the face is resting on the print bed
    static bool onPrintBed(const Mesh& sm, const Face &f);

    // adds a triangulated face to sm from the list of vertices
    void addFace(Mesh &mesh, const std::vector<Vertex> &face, bool reverse) const;
    
    // returns true if face1 hangs over face2
    bool doesOverhang(const Face &face1, const Face &face2) const;

    // determines whether the face needs supports
    static bool needsSupport(const Mesh& sm, const Face &f);

    // calculates the supports required for a particular face
    Mesh supports(const Face &f) const;

    // calculates the total supports required by the entire structure
    Mesh totalSupports(int &numSupported) const;

private:
    void addSupportForRay(Mesh& support, const Ray_3& query) const;
    std::vector<Point_3> getVertsOfFace(const Mesh &mesh, const Face &f) const;
    void formPrism(Mesh &mesh, const std::vector<Vertex> &upperFace, const std::vector<Vertex> &lowerFace) const;
    std::vector<Ray_3> getFaceQueries(const Face& f) const;
    std::vector<Halfplane> getFaceHalfplanes(const Mesh& mesh, const std::vector<Point_3>& faceVerts) const;
    Halfplane getHalfplaneSupportingFace(const Mesh& mesh, const Face& f, const std::vector<Point_3>& faceVerts) const;
    std::vector<Point_2> doIntersect(const Triangle_2 &t1, const Triangle_2 &t2) const;
    std::vector<Point_2> flatten(const std::vector<Point_3> &pts) const;

    inline double sign(double x) const
    {
        if (x > 0) return 1;
        if (x < 0) return -1;
        return 0;
    }

    inline double getPlaneZ(const Plane_3 &p, double x, double y) const { return (p.a() * x + p.b() * y + p.d()) / (-p.c()); }

    Mesh sm;
    BVH meshBVH;
    double supportsGridXOffset;
    double supportsGridYOffset;

};

#endif
