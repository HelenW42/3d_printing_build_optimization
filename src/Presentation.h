#ifndef PRESENTATION_H
#define PRESENTATION_H

#include <CGAL/Simple_cartesian.h>
#include <CGAL/Surface_mesh.h>
#include <CGAL/draw_surface_mesh.h>
#include <CGAL/Polygon_2.h>
#include <CGAL/IO/polygon_mesh_io.h>
#include <CGAL/Graphics_scene_options.h>
#include <CGAL/Graphics_scene.h>
#include <CGAL/draw_polygon_2.h>
#include <CGAL/Qt/Basic_viewer.h>
#include <CGAL/IO/Color.h>

#include "SupportsCalc.h"

typedef CGAL::Simple_cartesian<double> Kernel;
typedef CGAL::Point_3<Kernel> Point_3;
typedef Kernel::Point_2 Point_2;
typedef CGAL::Polygon_2<Kernel> Polygon_2;
typedef CGAL::Surface_mesh<Point_3> Mesh;
typedef CGAL::Graphics_scene_options<Mesh, typename Mesh::Vertex_index, typename Mesh::Edge_index, typename Mesh::Face_index> Mesh_Scene_Options;
typedef CGAL::Graphics_scene Graphics_scene;

class Presentation
{
public:
    void static present(const Mesh &shape, const Mesh &supports, Graphics_scene &gs, bool showPrintBed, bool showSupports, bool showMesh);
    void static addPrintBed(Graphics_scene &gs, const Mesh &shape);
    void static addSupports(const Mesh &supports, Graphics_scene &gs);
};

struct Colored_faces_given_angle : public Mesh_Scene_Options
{
    Colored_faces_given_angle(const Mesh &sm)
    {
        if (sm.is_empty())
            return;

        this->colored_face = [](const Mesh &, typename Mesh::Face_index) -> bool
        { return true; };

        this->face_color = [](const Mesh &sm, typename Mesh::Face_index fi) -> CGAL::IO::Color
        {
            if (SupportsCalc::needsSupport(sm, fi))
            {
                // for (Face f : sm.faces())
                // {
                //     if (SupportsCalc::doesOverhang(sm, fi, f)) return CGAL::IO::Color(0xFF, 0xFF, 0xFF);
                // }
                return CGAL::IO::Color(0xFF, 0x74, 0x44);
            }
            return CGAL::IO::Color(0x7E, 0x8B, 0x9E);
        };
    }
};

struct Printbed_Scene_Options : public Mesh_Scene_Options
{
    Printbed_Scene_Options()
    {
        this->colored_face = [](const Mesh &, typename Mesh::Face_index) -> bool
        { return true; };

        this->face_color = [](const Mesh &sm, typename Mesh::Face_index fi) -> CGAL::IO::Color
        {
            return CGAL::IO::Color(0x22, 0x28, 0x31);
        };
    }
};

struct Supports_Scene_Options : public Mesh_Scene_Options
{
    Supports_Scene_Options()
    {
        this->colored_vertex = [](const Mesh &, typename Mesh::Vertex_index) -> bool
        { return true; };
        this->vertex_color = [](const Mesh &sm, typename Mesh::Vertex_index fi) -> CGAL::IO::Color
        {
            return CGAL::IO::Color(0, 0x99, 0);
        };
        this->colored_face = [](const Mesh &, typename Mesh::Face_index) -> bool
        { return true; };

        this->face_color = [](const Mesh &sm, typename Mesh::Face_index fi) -> CGAL::IO::Color
        {
            return CGAL::IO::Color(0x99, 0x99, 0x99);
        };
    }
};

#endif
