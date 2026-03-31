#include <CGAL/Simple_cartesian.h>
#include <CGAL/Surface_mesh.h>
#include <CGAL/draw_surface_mesh.h>
// #include <CGAL/Polygon_mesh_processing/IO/polygon_mesh_io.h>
#include <CGAL/Polygon_2.h>
#include <CGAL/IO/polygon_mesh_io.h>
#include <CGAL/Graphics_scene_options.h>
#include <CGAL/Graphics_scene.h>
#include <CGAL/draw_polygon_2.h>
#include <CGAL/Qt/Basic_viewer.h>
#include <fstream>
#include <string>

typedef CGAL::Simple_cartesian<double> Kernel;
typedef Kernel::Point_3 Point_3;
typedef Kernel::Point_2 Point_2;
typedef CGAL::Polygon_2<Kernel> Polygon_2;
typedef CGAL::Surface_mesh<Point_3> Mesh;
typedef CGAL::Graphics_scene_options<Mesh, typename Mesh::Vertex_index, typename Mesh::Edge_index, typename Mesh::Face_index> Mesh_Scene_Options;
typedef CGAL::Graphics_scene_options<Polygon_2, typename Polygon_2::const_iterator, typename Polygon_2::const_iterator, typename Polygon_2::const_iterator> Poly_Scene_Options;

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
    
    
    Mesh_Scene_Options gso_mesh;
    Poly_Scene_Options gso_poly;
    gso_mesh.ignore_all_edges(true);
    CGAL::Graphics_scene gs;
    CGAL::add_to_graphics_scene(sm, gs, gso_mesh);
    Polygon_2 printBed;
    printBed.push_back(Point_2(100, 100));
    printBed.push_back(Point_2(-100, 100));
    printBed.push_back(Point_2(-100, -100));
    printBed.push_back(Point_2(100, -100));
    CGAL::add_to_graphics_scene(printBed, gs);
    CGAL::draw_graphics_scene(gs);
}