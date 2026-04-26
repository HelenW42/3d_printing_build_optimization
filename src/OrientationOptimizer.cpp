#include "OrientationOptimizer.h"

// computes the centroid of the face
// face must be a triangle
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

// finds the minimum orientation
void OrientationOptimizer::optimize()
{
    double minVolume = INFINITY;
    Vector_3 optimalXAxis = Vector_3(1,0,0);
    Vector_3 optimalYAxis = Vector_3(0,1,0);
    Vector_3 optimalZAxis = Vector_3(0,0,1);
    Vector_3 optimalOffset(0,0,0);
    std::ofstream out_data("data/orientation_support_volume.csv");
    int i = 0;
    for (Face f : convexHull.faces())
    {
        curr = f;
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

        
        Point_3 center = faceCenter(convexHull, f);
        Plane_3 facePlane(center, faceNormal);
        
        // Point_3 tmp = center + Vector_3(1,0,0);
        // tmp = Point_3(tmp.x(), tmp.y(), SupportsCalc::getPlaneZ(facePlane, tmp.x(), tmp.y()));
        // double angleFromX = CGAL::approximate_angle(xAxis, Vector_3(1,0,0))*M_PI/180;
        // // xAxis /= sqrt(CGAL::squared_length(xAxis));
        // tmp = center + Vector_3(0,1,0);
        // tmp = Point_3(tmp.x(), tmp.y(), SupportsCalc::getPlaneZ(facePlane, tmp.x(), tmp.y()));
        // // yAxis /= sqrt(CGAL::squared_length(yAxis));
        
        // double angleFromY = CGAL::approximate_angle(yAxis, Vector_3(0,1,0))*M_PI/180;
        Vector_3 offset = center - Point_3(0,0,0);
        offset = -offset;
        
        Vector_3 yAxis = facePlane.base1();
        yAxis /= sqrt(CGAL::squared_length(yAxis));
        
        Vector_3 xAxis = facePlane.base2();
        xAxis /= sqrt(CGAL::squared_length(xAxis));

        // gs.add_segment(center, center + xAxis*10);
        // gs.add_segment(center, center + yAxis*10);
        // gs.add_segment(center, center + faceNormal*10);
        // Mesh_Scene_Options mso;
        // mso.colored_face =[f](const Mesh &, typename Mesh::Face_index fi) -> bool
        // { return fi == f; };

        // mso.face_color = [](const Mesh &sm, typename Mesh::Face_index fi) -> CGAL::IO::Color
        // {
        //     return CGAL::IO::Color(0x4d, 0xd0, 0xe1);
        // };
        // mso.ignore_all_edges(true);
        // CGAL::add_to_graphics_scene(convexHull, gs, mso);
        // CGAL::draw_graphics_scene(gs);
        // gs.clear();
        
        double currVolume = supportVolumeForOrientation(xAxis, yAxis, -faceNormal, offset);
        if (currVolume < minVolume)
        {
            minVolume = currVolume;
            optimalXAxis = xAxis;
            optimalYAxis = yAxis;
            optimalZAxis = -faceNormal;
            optimalOffset = offset;
        }
        out_data << currVolume << "\t";
        out_data << acos(faceNormal.z()) <<"\t";
        out_data << SupportsCalc::sign(faceNormal.y())*acos(sqrt(faceNormal.x()*faceNormal.x() + faceNormal.y()*faceNormal.y())) << std::endl;
        // std::string cont;
        // std::cin >> cont;
        // if (cont != "c") return;
    }
    std::cout << std::endl;
    // SupportsCalc::rotate(sm, optimalAngleX, optimalAngleY);
    Transform t = SupportsCalc::constructChangeOfBasisFromStandard({optimalXAxis, optimalYAxis, optimalZAxis});
    SupportsCalc::transform(sm, t);
    SupportsCalc::translate(sm, optimalOffset);
    SupportsCalc::tare(sm);

    // gs.clear();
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

double OrientationOptimizer::supportVolumeForOrientation(const Vector_3& newXAxis, const Vector_3& newYAxis, const Vector_3& newZAxis, const Vector_3& originOffset)
{
    supportsCalculator.changeBasis(newXAxis, newYAxis, newZAxis, originOffset);

    Transform t = SupportsCalc::constructChangeOfBasisFromStandard({newXAxis, newYAxis, newZAxis});
    // SupportsCalc::translate(sm, originOffset);
    // SupportsCalc::transform(sm, t.inverse());
    // SupportsCalc sc(sm);
    Mesh supports;

    // for (Vertex vert : convexHull.vertices_around_face(convexHull.halfedge(curr)))
    // {
    //     supports.add_vertex(t.inverse()(convexHull.point(vert)+ originOffset));
    // }

    // Presentation::present(sm, supports, gs, true, true, true, false);

    int numSupported;
    supports = supportsCalculator.totalSupports(numSupported);
    // supports = sc.totalSupports(numSupported);

    // gs.clear();
    // SupportsCalc::transform(sm, t);h

    // SupportsCalc::translate(sm, -originOffset);
    // SupportsCalc::transform(supports, t);
    // SupportsCalc::translate(supports, -originOffset);

    // Presentation::present(sm, supports, gs, true, true, true, false);
    double volume = SupportsCalc::volume(supports);
    // std::cout << volume << std::endl;
    gs.clear();
    return volume;
}
