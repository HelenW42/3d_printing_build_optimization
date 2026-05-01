#include "SupportsCalc.h"
#include "Presentation.h"
#include "OrientationOptimizer.h"
#include "BVH.h"
#include <fstream>
#include <string>

void drawbbox(CGAL::Graphics_scene &scene, const CGAL::Bbox_3 &bbox);

int main(int argc, char *argv[])
{
    if (argc < 3 || argc > 7)
    {
        std::cerr << "Incorrect number of command line arguments!" << std::endl;
        return EXIT_FAILURE;
    }

    // read file
    std::string stlFile(argv[1]);
    // TODO: allow .ply (dragon + buddha are .ply)
    // if (stlFile.substr(stlFile.size() - 4) != ".STL" && stlFile.substr(stlFile.size() - 4) != ".stl")
    // {
    //     std::cerr << "Must input a .STL file, was given " << stlFile.substr(stlFile.size() - 4) << std::endl;
    //     return EXIT_FAILURE;
    // }

    std::string data_title(argv[2]);

    Mesh sm;
    std::cerr << "Reading STL file: " << argv[1] << std::endl;
    if (!CGAL::IO::read_polygon_mesh(stlFile, sm))
    {
        std::cerr << "Error reading input STL" << std::endl;
        return EXIT_FAILURE;
    }
    std::cerr << "Finished reading STL file" << std::endl;

    bool showPrintBed = false, showSupports = false, showMesh = false, ignoreSupportFaces = false;
    if (argc >= 3)
    {
        for (int i = 2; i < argc; i++)
        {
            if (std::string(argv[i]) == "--show_print_bed")
                showPrintBed = true;
            if (std::string(argv[i]) == "--show_supports")
                showSupports = true;
            if (std::string(argv[i]) == "--show_mesh")
                showMesh = true;
            if (std::string(argv[i]) == "--ignore_support_faces")
                ignoreSupportFaces = true;
        }
    }

    Mesh_Scene_Options mso;
    mso.ignore_all_edges(true);
    mso.colored_face = [](const Mesh&, const Face&) {return true;};
    mso.face_color = [](const Mesh&, const Face&) { return CGAL::IO::Color(0x7E, 0x8B, 0x9E); };
    // SupportsCalc::scale(sm, 1000);
    // SupportsCalc::rotate(sm, M_PI_2, 0);
    // SupportsCalc::tare(sm);
    // SupportsCalc sc(sm);

    // Graphics_scene gs;
    // int numSupported = 0;
    // SupportsCalc sc(sm);
    // Mesh supports = sc.totalSupports(numSupported);
    // double supportVolume = SupportsCalc::volume(supports);
    // double meshVolume = SupportsCalc::volume(sm);
    // std::cout << "Supports volume: " << supportVolume << std::endl;
    // std::cout << "Mesh volume: " << meshVolume << std::endl;
    // std::cout << "Mesh size: " << sm.number_of_faces() << std::endl;
    // std::cout << "Number of faces supported: " << numSupported << std::endl;
    // std::cout << "Percentage supported: " << (float)numSupported / sm.number_of_faces() << std::endl;

    // std::cout << "Mesh volume to support volume ratio: " << supportVolume / meshVolume << std::endl;
    // std::cout << "Average support volume per supported face: " << ((numSupported) ? supportVolume / numSupported : 0) << std::endl;

    // Presentation::present(sm, supports, gs, showPrintBed, showSupports, showMesh, ignoreSupportFaces);

    OrientationOptimizer op(sm, data_title);
    op.optimize();
}
