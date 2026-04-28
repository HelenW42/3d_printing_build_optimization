#include <CGAL/Surface_mesh.h>
#include <CGAL/draw_surface_mesh.h>
#include <boost/math/tools/color_maps.hpp>
#include <unordered_map>
#include <fstream>

typedef CGAL::Simple_cartesian<double> Kernel;
typedef CGAL::Point_3<Kernel> Point_3;
typedef CGAL::Surface_mesh<Point_3> Mesh;
typedef Mesh::Face_index Face;

typedef CGAL::Graphics_scene_options<Mesh, typename Mesh::Vertex_index, typename Mesh::Edge_index, typename Mesh::Face_index> Mesh_Scene_Options;

CGAL::IO::Color volumeToColor(double volume, double minVol, double maxVol)
{
    double normedVolume = (volume - minVol)/(maxVol - minVol);

    std::function<std::array<double, 3>(double)> colorMap = boost::math::tools::plasma<double>;
    std::array<uint8_t, 4UL> color = boost::math::tools::to_8bit_rgba(colorMap(normedVolume));
    return CGAL::IO::Color(color[0], color[1], color[2]);
}

int main(int, char *argv[])
{
    std::ifstream ch_in(argv[1]);
    std::unordered_map<Face, double> faceToVolume;
    Mesh ch;
    double x1, y1, z1, x2, y2, z2, x3, y3, z3, volume;
    double minVolume = INFINITY, maxVolume = 0;
    while (ch_in >> x1 >> y1 >> z1 >> x2 >> y2 >> z2 >> x3 >> y3 >> z3 >> volume)
    {
        if (volume < minVolume) minVolume = volume;
        if (volume > maxVolume) maxVolume = volume;
        faceToVolume[ch.add_face(ch.add_vertex(Point_3(x1, y1, z1)), ch.add_vertex(Point_3(x2, y2, z2)), ch.add_vertex(Point_3(x3, y3, z3)))] = volume;
    }
    Mesh_Scene_Options mso;
    mso.ignore_all_edges(true);
    mso.colored_face = [](const Mesh &, typename Mesh::Face_index) -> bool { return true; };
    mso.face_color = [faceToVolume, minVolume, maxVolume](const Mesh &sm, typename Mesh::Face_index fi) -> CGAL::IO::Color
    {
        return volumeToColor(faceToVolume.at(fi), minVolume, maxVolume);
    };

    CGAL::draw(ch, mso);
}
