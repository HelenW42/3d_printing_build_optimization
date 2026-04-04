#include "SupportsCalc.h"
#include "Presentation.h"
#include <fstream>
#include <string>

int main(int argc, char* argv[]){
    if (argc != 2)
    {
        std::cerr << "Incorrect number of command line arguments!" << std::endl;
        return EXIT_FAILURE;
    }

    std::string stlFile(argv[1]);
    if (stlFile.substr(stlFile.size() - 4) != ".STL" && stlFile.substr(stlFile.size() - 4) != ".stl")
    {
        std::cerr << "Must input a .STL file, was given " << stlFile.substr(stlFile.size() - 4) << std::endl;
        return EXIT_FAILURE;
    }

    Mesh sm;
    CGAL::IO::read_polygon_mesh(stlFile, sm);
    
    SupportsCalc::tare(sm);
    
    CGAL::Graphics_scene gs;
    Presentation::present(sm, SupportsCalc::totalSupports(sm), gs);
}