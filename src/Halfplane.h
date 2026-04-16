#ifndef HALFPLANE_H
#define HALFPLANE_H

#include <CGAL/Simple_cartesian.h>

typedef CGAL::Simple_cartesian<double> Kernel;
typedef Kernel::Segment_3 Segment_3;
typedef Kernel::Plane_3 Plane_3;
typedef CGAL::Point_3<Kernel> Point_3;
typedef CGAL::Vector_3<Kernel> Vector_3;
typedef Kernel::Triangle_3 Triangle_3;
typedef CGAL::Oriented_side Oriented_side;

class Halfplane {
public:
    Halfplane(const Plane_3 &_p, const Oriented_side &_o) : plane(_p), side(_o) {};
    Halfplane(const Plane_3 &_p, const Point_3 &_o) : plane(_p), side(plane.oriented_side(_o)) {};
    Halfplane(const Plane_3 &_p) : plane(_p), side(plane.oriented_side(plane.point() + plane.orthogonal_vector())) {};

    inline bool contains(const Point_3& p) const {return plane.oriented_side(p) == side || plane.oriented_side(p) == CGAL::ON_ORIENTED_BOUNDARY; }
    inline bool contains(const Segment_3& seg) const { return contains(seg.source()) && contains(seg.end()); }
    inline bool contains(const Triangle_3& tri) const { return contains(tri[0]) && contains(tri[1]) && contains(tri[2]); }
    inline bool contains(const CGAL::Bbox_3& bbox) const 
    { 
        return CGAL::do_intersect(plane, bbox) || contains(Point_3(bbox.min(0), bbox.min(1), bbox.min(2))) && contains(Point_3(bbox.max(0), bbox.max(1), bbox.max(2))); 
    }

    inline Segment_3 intersection(const Segment_3& s) const
    {
        if (contains(s)) return s;

        CGAL::Object obj = CGAL::intersection(plane, s);
        Segment_3 segInt;
        Point_3 pointInt;
        if (CGAL::assign(segInt, obj))
            return s;
        
        if (CGAL::assign(pointInt, obj))
        {
            if (contains(s.source()))
                return Segment_3(s.source(), pointInt);
            return Segment_3(pointInt, s.end());
        }
        return Segment_3();
    }

    inline double getZ(double x, double y) const { return (plane.a()*x + plane.b()*y + plane.d())/(-plane.c()); }

    Plane_3 plane;
    Oriented_side side;

};

#endif
