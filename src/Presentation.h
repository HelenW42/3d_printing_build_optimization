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
    void static present(const Mesh &shape, const Mesh &supports, Graphics_scene &gs, bool showPrintBed, bool showSupports, bool showMesh, bool ignoreSupportFaces);
    friend struct Colored_faces_given_angle;
private:
    static double faceAngle(const Mesh &sm, const Face &f);
    static bool onPrintBed(const Mesh &sm, const Face &f);
    static bool needsSupport(const Mesh &sm, const Face &f);
    // add to graphics scene
    void static addPrintBed(Graphics_scene &gs, const Mesh &shape);
    void static addSupports(const Mesh &supports, Graphics_scene &gs, bool ignoreSupportFaces);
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
            if (Presentation::needsSupport(sm, fi))
            {
                // #4dd0e1
                return CGAL::IO::Color(0x4d, 0xd0, 0xe1);
            }
            // #81909d
            return CGAL::IO::Color(0x7E, 0x8B, 0x9E);
        };
        this->ignore_all_vertices(true);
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
            // #5d6d7b
            return CGAL::IO::Color(0x5d, 0x6d, 0x7b);
        };
        this->ignore_all_vertices(true);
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
            // #7affd5
            return CGAL::IO::Color(0x7a, 0xff, 0xd5);
        };
        this->colored_face = [](const Mesh &, typename Mesh::Face_index) -> bool
        { return true; };

        this->face_color = [](const Mesh &sm, typename Mesh::Face_index fi) -> CGAL::IO::Color
        {
            // #83c0f3
            return CGAL::IO::Color(0x83, 0xc0, 0xf3);
        };
    }
};

#endif
