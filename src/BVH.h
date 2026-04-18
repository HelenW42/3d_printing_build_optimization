#ifndef BVH_H
#define BVH_H

#include <CGAL/Simple_cartesian.h>
#include <CGAL/Graphics_scene.h>
#include <CGAL/Graphics_scene_options.h>
#include <CGAL/draw_surface_mesh.h>
#include <CGAL/Surface_mesh.h>
#include <CGAL/Polygon_2.h>
#include <optional>

#include "HalfplaneIntersection.h"

#define TOL 0.0000001

typedef CGAL::Simple_cartesian<double> Kernel;
typedef CGAL::Point_2<Kernel> Point_2;
typedef CGAL::Point_3<Kernel> Point_3;
typedef CGAL::Ray_3<Kernel> Ray_3;
typedef CGAL::Polygon_2<Kernel> Polygon_2;
typedef Kernel::Plane_3 Plane_3;
typedef Kernel::Triangle_2 Triangle_2;
typedef Kernel::Triangle_3 Triangle_3;
typedef Kernel::Circle_3 Circle_3;
typedef CGAL::Surface_mesh<Point_3> Mesh;
typedef Mesh::Vertex_index Vertex;
typedef Mesh::Face_index Face;

class BVHNode
{
public:
    /**
     * Construct an intermediate node
     */
    BVHNode(BVHNode* child1, BVHNode* child2);
    /**
     * Construct a leaf node
     */
    BVHNode(const Triangle_3& _data);

    ~BVHNode() { delete firstChild; delete secondChild; }
    /**
     * Whether a halfplane intersects the node
     */
    bool intersects(const Halfplane& hp) const;
    
    /**
     * Whether a list of halfplanes intersects the node
     */
    bool intersects(const std::vector<Halfplane>& hps) const;
    
    bool intersects(const Ray_3& r) const;

    std::optional<Point_3> intersection(const Ray_3& r) const;
    friend class BVH;
private:
    /**
     * Helper to calculate and assign the radius and center as the
     * radius and center of the minimum bounding sphere of the two
     * children (if an intermediate node)
     * or as the circumsphere of the triangle
     */
    void setBB();

    // REPRESENTATION
    CGAL::Bbox_3 bbox;
    BVHNode* firstChild;
    BVHNode* secondChild;
    Triangle_3 data;
private:
    std::vector<Halfplane> getTriangleHalfplanes(const Triangle_3& tri) const;
};

class BVH {
public:
    BVH();
    /**
     * Constructs the BVH of the faces in sm with spheres as the bounding volume
     */
    BVH(const Mesh& sm);
    ~BVH() { delete root; }
    int size() const {return _size;}
    /**
     * finds the highest triangle intersecting the halfplanes
     */
    std::optional<Point_3> intersectBVH(const Ray_3& query) const;

    CGAL::Bbox_3 bbox() const { return root->bbox; };

    private:
    std::optional<Point_3> doIntersect(BVHNode* curr, const Ray_3& query) const;
    Triangle_2 flattenTri(const Triangle_3& tri) const;
    Triangle_3 getFaceTriangle(const Mesh& sm, const Face& f) const;
    Point_2 pointInOverlap(const Triangle_3 &t1, const Triangle_3 &t2) const;
    bool overlap(const Triangle_3& t1, const Triangle_3 &t2) const;
    Point_3 midpoint(const Point_3& p1, const Point_3& p2) const;
    Point_3 closer(const Point_3 &t1, const Point_3 t2, const Ray_3 &r) const;
    BVHNode* constructTree(const std::vector<Triangle_3>& tris);
    // REPRESENTATION
    BVHNode* root;
    size_t _size;
    
    // REMOVE THIS WHEN DONE DEBUGGING !!!!!!!
    int i = 0;
    Mesh mesh;
    CGAL::Graphics_scene gs;
};

#endif
