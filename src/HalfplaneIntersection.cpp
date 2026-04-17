#include <CGAL/convex_hull_2.h>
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
        twoDHPs.emplace_back(hp.plane.a(), hp.plane.b(), hp.plane.d());
        halfplanes.push_back(hp);
    }

    for (int i = 0; i < twoDHPs.size(); i++)
    {
        for (int j = i; j < twoDHPs.size(); j++)
        {
            if (fabs(twoDHPs[i].a() - twoDHPs[j].a()) < TOLERANCE && 
                fabs(twoDHPs[i].b() - twoDHPs[j].b()) < TOLERANCE && 
                fabs(twoDHPs[i].c() - twoDHPs[j].c()) < TOLERANCE) continue;

            // std::cout << "I:" << std::endl;
            // std::cout << "a: " << twoDHPs[i].a() << " b: " << twoDHPs[i].b() << std::endl;
            // std::cout << "J:" << std::endl;
            // std::cout << "a: " << twoDHPs[j].a() << " b: " << twoDHPs[j].b() << std::endl;
            
            CGAL::Object inter = CGAL::intersection(twoDHPs[i], twoDHPs[j]);
            Point_2 pointInt;
            if (CGAL::assign(pointInt, inter)) 
            {
                allHPIntersectPoints.push_back(pointInt);
                // std::cout << "(" << allHPIntersectPoints.back().x() << ", " << allHPIntersectPoints.back().y() << ")" << std::endl;
            }
        }
    }
    std::cout << allHPIntersectPoints.size() << std::endl;
    CGAL::convex_hull_2(allHPIntersectPoints.begin(), allHPIntersectPoints.end(), std::back_inserter(convexHull));
}

bool HalfplaneIntersection::intersects(const HalfplaneIntersection& other) const
{
    return convexRegionsIntersect(convexHull, other.convexHull);
}

bool HalfplaneIntersection::convexRegionsIntersect(const std::vector<Point_2>& firstRegion, const std::vector<Point_2>& secondRegion) const
{
    for (int i = 0; i < firstRegion.size(); i++)
    {
        Line_2 separatingAxis(firstRegion[i], firstRegion[(i+1)%firstRegion.size()]);
        CGAL::Oriented_side firstRegionSide = separatingAxis.oriented_side(firstRegion[(i+2)%firstRegion.size()]);
        bool isValidSeparatingAxis = true;
        for (int j = 0; j < secondRegion.size(); j++)
        {
            if (separatingAxis.oriented_side(secondRegion[j]) == firstRegionSide)
            {
                isValidSeparatingAxis = false;
                break;
            }
        }
        if (isValidSeparatingAxis) return true;
    }

    return false;
}
