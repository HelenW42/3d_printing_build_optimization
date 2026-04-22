#include "OrientationOptimizer.h"

Point_3 faceCenter(const Mesh& sm, const Face& f)
{
    double faceX = 0;
    double faceY = 0;
    double faceZ = 0;
    std::vector<Point_3> faceVerts;

    for (Vertex vert : sm.vertices_around_face(sm.halfedge(f)))
    {
        faceVerts.push_back(sm.point(vert));
    }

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

void OrientationOptimizer::optimize()
{
    double minVolume = INFINITY;
    double optimalAngleX = 0;
    double optimalAngleY = 0;
    Vector_3 optimalOffset(0,0,0);
    int i = 0;
    for (Face f : convexHull.faces())
    {
        i++;
        double percentDone = (((double)i)/convexHull.num_faces())*100;
        std::cout << "\rProgress: [";
        int j = 0;
        for (; j < percentDone; j+=2)
        {
            std::cout << "X";
        }
        for (; j < 100; j+=2)
        {
            std::cout << " ";
        }
        std::cout << "]" << std::flush;
        Vector_3 faceNormal = CGAL::Polygon_mesh_processing::compute_face_normal(f, convexHull);
        Vector_3 projToXZ(0, faceNormal.y(), faceNormal.z());
        Vector_3 projToYZ(faceNormal.x(), 0, faceNormal.z());
        double angleFromX = CGAL::approximate_angle(projToXZ, Vector_3(1, 0, 0));
        double angleFromY = CGAL::approximate_angle(projToYZ, Vector_3(0, 1, 0));
        Point_3 fCenter = faceCenter(convexHull, f);
        SupportsCalc::rotateX(fCenter, angleFromX);
        SupportsCalc::rotateY(fCenter, angleFromY);
        Vector_3 offset(0, 0, -fCenter.z());
        double currVolume = supportVolumeForOrientation(angleFromX, angleFromY, offset);
        if (currVolume < minVolume)
        {
            optimalAngleX = angleFromX;
            optimalAngleY = angleFromY;
            optimalOffset = offset;
        }
    }
    std::cout << std::endl;
    SupportsCalc::rotate(sm, optimalAngleX, optimalAngleY);
    SupportsCalc::tare(sm);

    CGAL::Graphics_scene gs;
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

double OrientationOptimizer::supportVolumeForOrientation(double angleFromX, double angleFromY, const Vector_3& offset)
{
    supportsCalculator.setOrientation(angleFromX, angleFromY, offset);
    int numSupported;
    return SupportsCalc::volume(supportsCalculator.totalSupports(numSupported));
}
