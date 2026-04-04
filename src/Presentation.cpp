#include "Presentation.h"

struct Colored_faces_given_angle : public CGAL::Graphics_scene_options<Mesh,
                                                                       typename Mesh::Vertex_index,
                                                                       typename Mesh::Edge_index,
                                                                       typename Mesh::Face_index>
{
    Colored_faces_given_angle(const Mesh &sm)
    {
        if (sm.is_empty())
            return;

        this->colored_face = [](const Mesh &, typename Mesh::Face_index) -> bool
        { return true; };

        this->face_color = [](const Mesh &sm, typename Mesh::Face_index fi) -> CGAL::IO::Color
        {
            if (SupportsCalc::needsSupport(fi, sm))
                return CGAL::IO::Color(0xFF, 0x74, 0x44);
            return CGAL::IO::Color(0x7E, 0x8B, 0x9E);
        };
    }
};

void Presentation::present(const Mesh &shape, const Mesh &supports, Graphics_scene &gs)
{
    Colored_faces_given_angle gso_mesh(shape);
    Mesh_Scene_Options printbed_gso;
    printbed_gso.ignore_all_edges(true);
    gso_mesh.ignore_all_edges(true);
    CGAL::add_to_graphics_scene(shape, gs, gso_mesh);
    
    CGAL::add_to_graphics_scene(SupportsCalc::totalSupports(shape), gs, printbed_gso);

    addPrintBed(gs, shape);
    CGAL::draw_graphics_scene(gs);
}

void Presentation::addSupports(const Mesh &supports, Graphics_scene &gs)
{

}

void Presentation::addPrintBed(Graphics_scene &gs, const Mesh &shape)
{
    Mesh printBed;
    
    Mesh_Scene_Options printbed_gso;
    printbed_gso.ignore_all_edges(true);
    printbed_gso.colored_face = [](const Mesh &, typename Mesh::Face_index) -> bool { return true; };
    printbed_gso.face_color = [](const Mesh &, CGAL::SM_Face_index) -> CGAL::IO::Color { return CGAL::IO::Color(0x22, 0x28, 0x31);};

    std::vector<Mesh::Vertex_index> verts;
    printBed.add_face(CGAL::Iterator_range(verts.begin(), verts.end()));
    CGAL::add_to_graphics_scene(printBed, gs, printbed_gso);
}