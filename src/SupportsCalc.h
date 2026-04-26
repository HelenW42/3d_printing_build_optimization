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
    SupportsCalc(const Mesh &_sm) : sm(_sm), meshBVH(sm), faceBasis(CGAL::Identity_transformation()), originTranslation(0, 0, 0)
    {
        supportsGridXOffset = supportsGridYOffset = std::min((meshBVH.bbox().xmax() - meshBVH.bbox().xmin()), (meshBVH.bbox().ymax() - meshBVH.bbox().ymin())) / 200;
    };

    static Transform constructChangeOfBasisFromStandard(const std::vector<Vector_3> &newBasis);
    
    static void rotateX(Point_3 &p, double theta);
    
    static void rotateY(Point_3 &p, double phi);
    
    static void rotateX(Vector_3 &p, double theta);
    
    static void rotateY(Vector_3 &p, double phi);
    
    // rotates the mesh by theta from the x-axis and phi from the y-axis
    static void rotate(Mesh &sm, double theta, double phi);
    
    static void scale(Mesh &sm, double scalingFactor);
    
    static void transform(Mesh &sm, const Transform &t);
    
    static inline double sign(double x)
    {
        if (x >= 0)
            return 1;
        return -1;
    }

    // translates the mesh by
    static void translate(Mesh &sm, double x, double y, double z);
    static void translate(Mesh &sm, const Vector_3 &vec);

    // shifts the mesh so that the lowest vertex is touching the print bed
    static void tare(Mesh &sm);

    // calculates the angle of the face from the vertical
    double faceAngle(const Face &f) const;

    Vector_3 faceNormal(const Face &f) const;

    // calculates the volume of a surface mesh
    static double volume(const Mesh &mesh);

    // determines whether the face is resting on the print bed
    bool onPrintBed(const Face &f) const;

    // adds a triangulated face to sm from the list of vertices
    void addFace(Mesh &mesh, const std::vector<Vertex> &face, bool reverse) const;

    // determines whether the face needs supports
    bool needsSupport(const Face &f) const;

    // calculates the supports required for a particular face
    Mesh supports(const Face &f) const;

    // calculates the total supports required by the entire structure
    Mesh totalSupports(int &numSupported) const;

    void changeBasis(const Vector_3 &b1, const Vector_3 &b2, const Vector_3 &b3, const Vector_3 &o)
    {
        faceBasis = constructChangeOfBasisFromStandard({b1, b2, b3});
        originTranslation = o;
    };
    static inline double getPlaneZ(const Plane_3 &p, double x, double y) { return (p.a() * x + p.b() * y + p.d()) / (-p.c()); }

private:
    void addSupportForRay(Mesh &support, const Ray_3 &query) const;
    std::vector<Point_3> getVertsOfFace(const Mesh &mesh, const Face &f) const;
    void formPrism(Mesh &mesh, const std::vector<Vertex> &upperFace, const std::vector<Vertex> &lowerFace) const;
    std::vector<Ray_3> getFaceQueries(const Face &f) const;
    Point_3 transform(const Point_3 &p) const;
    Point_3 faceCenter(const Face& f) const;
    Point_3 inverseTransform(const Point_3 &p) const;
    Vector_3 transform(const Vector_3 &p) const;
    Vector_3 inverseTransform(const Vector_3 &transformed) const;


    Mesh sm;
    BVH meshBVH;
    double supportsGridXOffset;
    double supportsGridYOffset;
    // Orientation data
    Transform faceBasis;
    Vector_3 originTranslation;
};

#endif
