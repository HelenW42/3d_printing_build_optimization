#include "OrientationOptimizer.h"
#include <boost/math/tools/color_maps.hpp>

std::vector<Point_3> verts(const Mesh& sm, const Face& f)
{
    std::vector<Point_3> faceVerts;

    for (Vertex vert : sm.vertices_around_face(sm.halfedge(f)))
    {
        faceVerts.push_back(sm.point(vert));
    }

    return faceVerts;
}

// computes the centroid of the face
// face must be a triangle
Point_3 faceCenter(const Mesh &sm, const Face &f)
{
    double faceX = 0;
    double faceY = 0;
    double faceZ = 0;
    std::vector<Point_3> faceVerts = verts(sm ,f);

    for (Point_3 p : faceVerts)
    {
        faceX += p.x();
        faceY += p.y();
        faceZ += p.z();
    }
    faceX /= faceVerts.size();
    faceY /= faceVerts.size();
    faceZ /= faceVerts.size();
    return Point_3(faceX, faceY, faceZ);
}

// get theta (angle from z axis) of vector p
double getSphericalTheta(const Vector_3 &v)
{
    if (v.z() > 0)
        return atan2(sqrt(v.x() * v.x() + v.y() * v.y()), v.z());
    if (v.z() < 0)
        return atan2(sqrt(v.x() * v.x() + v.y() * v.y()), v.z()) + M_PI;
    if (fabs(sqrt(v.x() * v.x() + v.y() * v.y())) > 0)
        return M_PI / 2;
    return 0;
}

double getSphericalPhi(const Vector_3 &v)
{
    if (v.x() > 0)
        return atan2(v.y(), v.x());
    else if (v.x() < 0 && v.y() >= 0)
        return atan2(v.y(), v.x()) + M_PI;
    else if (v.x() < 0 && v.y() < 0)
        return atan2(v.y(), v.x()) - M_PI;
    else if (v.y() > 0)
        return M_PI / 2;
    else
        return -M_PI / 2;
}

// finds the minimum orientation
void OrientationOptimizer::optimize()
{
    double minVolume = INFINITY;
    Vector_3 optimalXAxis = Vector_3(1, 0, 0);
    Vector_3 optimalYAxis = Vector_3(0, 1, 0);
    Vector_3 optimalZAxis = Vector_3(0, 0, 1);
    Vector_3 optimalOffset(0, 0, 0);

    // for data collection
    std::ofstream out_data("dataplot/" + input_file + "orientation_support_volume.csv");
    std::ofstream convexhull_volume("dataplot/" + input_file + "convexhull_data.csv");
    double maxVolume = 0;

    int i = 0;
    for (Face f : convexHull.faces())
    {
        curr = f;

        // progress bar
        i++;
        double percentDone = (((double)i) / convexHull.num_faces()) * 100;
        std::cout << "\rProgress: [";
        int j = 0;
        for (; j < percentDone; j += 2)
        {
            std::cout << "X";
        }
        for (; j < 100; j += 2)
        {
            std::cout << " ";
        }
        std::cout << "]" << std::flush;

        Vector_3 faceNormal = CGAL::Polygon_mesh_processing::compute_face_normal(f, convexHull);

        Point_3 center = faceCenter(convexHull, f);
        Plane_3 facePlane(center, faceNormal);

        Vector_3 offset = center - Point_3(0, 0, 0);
        offset = -offset;

        Vector_3 yAxis = facePlane.base1();
        Vector_3 xAxis = facePlane.base2();

        yAxis /= sqrt(CGAL::squared_length(yAxis));
        xAxis /= sqrt(CGAL::squared_length(xAxis));

        double currVolume = supportVolumeForOrientation(xAxis, yAxis, -faceNormal, offset);
        if (currVolume < minVolume)
        {
            minVolume = currVolume;
            optimalXAxis = xAxis;
            optimalYAxis = yAxis;
            optimalZAxis = -faceNormal;
            optimalOffset = offset;
        }

        // data collection/presentation
        out_data << currVolume << ", " << getSphericalTheta(faceNormal) << ", " << getSphericalPhi(faceNormal) << std::endl;
        if (currVolume > maxVolume) maxVolume = currVolume;
        std::vector<Point_3> faceVerts = verts(convexHull, f);
        convexhull_volume << faceVerts[0].x() << " " << faceVerts[0].y() << " " << faceVerts[0].z() << " ";
        convexhull_volume << faceVerts[1].x() << " " << faceVerts[1].y() << " " << faceVerts[1].z() << " ";
        convexhull_volume << faceVerts[2].x() << " " << faceVerts[2].y() << " " << faceVerts[2].z() << " ";
        convexhull_volume << currVolume << std::endl;
    }

    std::cout << std::endl;
    Transform t = SupportsCalc::constructChangeOfBasisFromStandard({optimalXAxis, optimalYAxis, optimalZAxis});

    SupportsCalc::translate(sm, optimalOffset);
    SupportsCalc::transform(sm, t.inverse());
    // SupportsCalc::tare(sm);

    int numSupported = 0;
    SupportsCalc sc(sm);
    Mesh supports = sc.totalSupports(numSupported);
    double supportVolume = SupportsCalc::volume(supports);
    double meshVolume = SupportsCalc::volume(sm);
    std::cout << "Supports volume: " << supportVolume << std::endl;
    std::cout << "Mesh volume: " << meshVolume << std::endl;
    std::cout << "Mesh size: " << sm.number_of_faces() << std::endl;
    std::cout << "Number of faces supported: " << numSupported << std::endl;
    std::cout << "Percentage supported: " << (float)numSupported / sm.number_of_faces() << std::endl;

    std::cout << "Mesh volume to support volume ratio: " << supportVolume / meshVolume << std::endl;
    std::cout << "Average support volume per supported face: " << ((numSupported) ? supportVolume / numSupported : 0) << std::endl;

    Presentation::present(sm, supports, gs, true, true, true, false);
}

double OrientationOptimizer::supportVolumeForOrientation(const Vector_3 &newXAxis, const Vector_3 &newYAxis, const Vector_3 &newZAxis, const Vector_3 &originOffset)
{
    supportsCalculator.changeBasis(newXAxis, newYAxis, newZAxis, originOffset);

    Transform t = SupportsCalc::constructChangeOfBasisFromStandard({newXAxis, newYAxis, newZAxis});
    Mesh supports;

    int numSupported;
    supports = supportsCalculator.totalSupports(numSupported);
    double volume = SupportsCalc::volume(supports);
    gs.clear();
    return volume;
}
