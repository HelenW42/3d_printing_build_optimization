#include "SupportsCalc.h"
#include "Presentation.h"
#include "BVH.h"
#include <fstream>
#include <string>

void drawbbox(CGAL::Graphics_scene &scene, const CGAL::Bbox_3 &bbox);

int main(int argc, char *argv[])
{
    if (argc < 2 || argc > 6)
    {
        std::cerr << "Incorrect number of command line arguments!" << std::endl;
        return EXIT_FAILURE;
    }

    std::string stlFile(argv[1]);
    // if (stlFile.substr(stlFile.size() - 4) != ".STL" && stlFile.substr(stlFile.size() - 4) != ".stl")
    // {
    //     std::cerr << "Must input a .STL file, was given " << stlFile.substr(stlFile.size() - 4) << std::endl;
    //     return EXIT_FAILURE;
    // }

    Mesh sm;
    std::cerr << "Reading STL file" << std::endl;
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

    SupportsCalc::scale(sm, 1000);
    SupportsCalc::rotate(sm, M_PI / 2, 0);
    SupportsCalc::tare(sm);
    SupportsCalc sc(sm);

    CGAL::Graphics_scene gs;
    int numSupported = 0;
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

    Presentation::present(sm, supports, gs, showPrintBed, showSupports, showMesh);
}
