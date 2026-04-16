#include <CGAL/ch_jarvis.h>
#include <CGAL/Boolean_set_operations_2.h>
#include <CGAL/Polygon_with_holes_2.h>

#include "HalfplaneIntersection.h"

typedef CGAL::Polygon_with_holes_2<Kernel> Poly_w_holes;

#define TOLERANCE 0.0000001

HalfplaneIntersection::HalfplaneIntersection(const Halfplane& hp)
{
    halfplanes.push_back(hp);
}

HalfplaneIntersection::HalfplaneIntersection(const std::vector<Halfplane>& hps)
{
    std::vector<Line_2> twoDHPs;
    std::vector<Point_2> allHPIntersectPoints;
    for (Halfplane hp : hps)
    {
        twoDHPs.emplace_back(hp.plane.a(), hp.plane.b(), hp.plane.c());
        halfplanes.push_back(hp);
    }

    for (int i = 0; i < twoDHPs.size(); i++)
    {
        for (int j = 0; j < twoDHPs.size(); j++)
        {
            if (fabs(twoDHPs[i].a() - twoDHPs[j].a()) < TOLERANCE && 
                fabs(twoDHPs[i].b() - twoDHPs[j].b()) < TOLERANCE && 
                fabs(twoDHPs[i].c() - twoDHPs[j].c()) < TOLERANCE) continue;
            
            CGAL::Object inter = CGAL::intersection(twoDHPs[i], twoDHPs[j]);
            Point_2 pointInt;
            if (CGAL::assign(pointInt, inter)) allHPIntersectPoints.push_back(pointInt);
        }
    }

    CGAL::ch_jarvis(allHPIntersectPoints.begin(), allHPIntersectPoints.end(), convexHull.begin());
}

bool HalfplaneIntersection::intersects(const HalfplaneIntersection& other) const
{
    Polygon_2 pgn1(convexHull.begin(), convexHull.end());
    Polygon_2 pgn2(other.convexHull.begin(), other.convexHull.end());

    return CGAL::do_intersect(pgn1, pgn2);
}
