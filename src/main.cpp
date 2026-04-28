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

    // SupportsCalc::scale(sm, 1000);
    // SupportsCalc::rotate(sm, 0, 0);
    SupportsCalc::tare(sm);
    // SupportsCalc sc(sm);

    OrientationOptimizer op(sm, data_title);
    op.optimize();
}
