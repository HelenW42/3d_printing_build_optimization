#ifndef INCLUDE_H
#define INCLUDE_H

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

typedef CGAL::Simple_cartesian<double> Kernel;
typedef Kernel::Point_3 Point_3;
typedef Kernel::Point_2 Point_2;
typedef CGAL::Polygon_2<Kernel> Polygon_2;
typedef CGAL::Surface_mesh<Point_3> Mesh;
typedef CGAL::Graphics_scene_options<Mesh, typename Mesh::Vertex_index, typename Mesh::Halfedge_index, typename Mesh::Face_index> Mesh_Scene_Options;
typedef CGAL::Graphics_scene Graphics_scene;

#include <CGAL/Simple_cartesian.h>
#include <CGAL/Surface_mesh.h>

typedef CGAL::Simple_cartesian<double> Kernel;
typedef Kernel::Point_3 Point_3;
typedef Kernel::Plane_3 Plane_3;
typedef Kernel::Triangle_3 Triangle_3;
typedef Kernel::Circle_3 Circle_3;
typedef CGAL::Surface_mesh<Point_3> Mesh;



#endif
