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
#include <CGAL/IO/Color.h>
#include "SupportsCalc.h"
#include <fstream>
#include <string>

typedef CGAL::Simple_cartesian<double> Kernel;
typedef Kernel::Point_3 Point_3;
typedef Kernel::Point_2 Point_2;
typedef CGAL::Polygon_2<Kernel> Polygon_2;
typedef CGAL::Surface_mesh<Point_3> Mesh;
typedef CGAL::Graphics_scene_options<Mesh, typename Mesh::Vertex_index, typename Mesh::Edge_index, typename Mesh::Face_index> Mesh_Scene_Options;

struct Colored_faces_given_angle:
  public CGAL::Graphics_scene_options<Mesh,
                                      typename Mesh::Vertex_index,
                                      typename Mesh::Edge_index,
                                      typename Mesh::Face_index>
{
  Colored_faces_given_angle(const Mesh& sm)
  {
    if(sm.is_empty()) return;
 
    this->colored_face=[](const Mesh &, typename Mesh::Face_index)->bool { return true; };
 
    this->face_color=[]
      (const Mesh& sm, typename Mesh::Face_index fi)->CGAL::IO::Color
    {
      if (SupportsCalc::needsSupport(fi, sm)) return CGAL::IO::Color(255, 100,100);
      return CGAL::IO::Color(100, 100, 255);
    };
  }
};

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
    
    
    
    CGAL::Graphics_scene gs;
    Colored_faces_given_angle gso_mesh(sm);
    gso_mesh.ignore_all_edges(true);
    // CGAL::add_to_graphics_scene(sm, gs, gso_mesh);
    for (Mesh::Face_index f : sm.faces())
    {
        if (SupportsCalc::needsSupport(f, sm))
        {
            CGAL::add_to_graphics_scene(SupportsCalc::supports(f, sm), gs, gso_mesh);
            break;
        }
    }

    Mesh printBed;
    std::vector<Mesh::Vertex_index> verts;
    verts.push_back(printBed.add_vertex(Point_3(0, 0, 0)));
    verts.push_back(printBed.add_vertex(Point_3(50, 0, 0)));
    verts.push_back(printBed.add_vertex(Point_3(50, 50, 0)));
    verts.push_back(printBed.add_vertex(Point_3(0, 50, 0)));
    Mesh_Scene_Options printbed_gso;
    printbed_gso.ignore_all_edges(true);
    printBed.add_face(CGAL::Iterator_range(verts.begin(), verts.end()));
    // CGAL::add_to_graphics_scene(printBed, gs, printbed_gso);
    CGAL::draw_graphics_scene(gs);
}