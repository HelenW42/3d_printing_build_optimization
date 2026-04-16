#ifndef HALFPLANEINTERSECTION_H
#define HALFPLANEINTERSECTION_H

#include <CGAL/Arrangement_2.h>
#include <CGAL/Arr_segment_traits_2.h>
#include <CGAL/Polygon_2.h>
#include "Halfplane.h"

typedef CGAL::Simple_cartesian<double> Kernel;
typedef CGAL::Point_2<Kernel> Point_2;
typedef CGAL::Line_2<Kernel> Line_2;
typedef CGAL::Polygon_2<Kernel> Polygon_2;
typedef CGAL::Arr_segment_traits_2<Kernel> Traits;
typedef CGAL::Arrangement_2<Traits> Arangement;

class HalfplaneIntersection {
public:
    HalfplaneIntersection(const std::vector<Halfplane>& hps);
    HalfplaneIntersection(const Halfplane& hp);
    bool intersects(const HalfplaneIntersection& other) const;
    std::vector<Point_2> intersectionRegion() const;
    bool empty() const { return convexHull.empty() ? halfplanes.size() == 1 : convexHull.empty(); };
private:
    std::vector<Point_2> convexHull;
    std::vector<Halfplane> halfplanes;
};

#endif
