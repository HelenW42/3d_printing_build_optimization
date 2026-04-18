#include "SupportsCalc.h"

typedef CGAL::Graphics_scene_options<Mesh, typename Mesh::Vertex_index, typename Mesh::Edge_index, typename Mesh::Face_index> Mesh_Scene_Options;

void SupportsCalc::rotate(double theta, double phi)
{
}

void SupportsCalc::translate(Mesh& sm, double x, double y, double z)
{
    Vector_3 translation(x, y, z);
    translate(sm, translation);
}

void SupportsCalc::translate(Mesh& sm, const Vector_3 &vec)
{
    Transform translation(CGAL::TRANSLATION, vec);
    for (Vertex v : sm.vertices())
    {
        sm.point(v) += vec;
    }
}

void SupportsCalc::tare(Mesh& sm)
{
    double lowestZ = INFINITY;

    for (Vertex v : sm.vertices())
    {
        if (sm.point(v).z() < lowestZ)
            lowestZ = sm.point(v).z();
    }

    translate(sm, 0, 0, -lowestZ);
}

double SupportsCalc::faceAngle(const Mesh& sm, const Face &f)
{
    Vector_3 norm = CGAL::Polygon_mesh_processing::compute_face_normal(f, sm);
    return CGAL::approximate_angle(norm, Vector_3(0, 0, 1));
}

bool SupportsCalc::onPrintBed(const Mesh& sm, const Face &f)
{
    for (Vertex v : sm.vertices_around_face(sm.halfedge(f)))
    {
        if (sm.point(v).z() > tol)
            return false;
    }
    return true;
}

/**
 * Returns true if the given face makes an angle greater than 45 degrees with
 * the horizontal and is not on the print bed.
 */
bool SupportsCalc::needsSupport(const Mesh& sm, const Face &f)
{
    if (onPrintBed(sm, f))
        return false;
    double angle = faceAngle(sm, f);
    if (angle < 135)
        return false;
    if (fabs(angle - 180) > tol)
        return true;

    return true;
}

bool intersect(const Triangle_2 &t1, const Triangle_2 &t2)
{
    CGAL::Object obj = CGAL::intersection(t1, t2);
    Triangle_2 triInt;
    std::vector<Point_2> pointsInt;
    if (CGAL::assign(triInt, obj))
        return true;
    if (CGAL::assign(pointsInt, obj))
        return true;

    return false;
}

std::vector<Point_2> SupportsCalc::doIntersect(const Triangle_2 &t1, const Triangle_2 &t2) const
{
    CGAL::Object obj = CGAL::intersection(t1, t2);
    Triangle_2 triInt;
    std::vector<Point_2> pointsInt;
    if (CGAL::assign(triInt, obj))
    {
        for (int i = 0; i < 3; i++)
        {
            pointsInt.push_back(triInt[i]);
            return pointsInt;
        }
    }
    if (CGAL::assign(pointsInt, obj))
        return pointsInt;

    assert(false);
    return {};
}

bool SupportsCalc::doesOverhang(const Face &face1, const Face &face2) const
{
    std::vector<Point_3> face1Verts = getVertsOfFace(sm, face1), face2Verts = getVertsOfFace(sm, face2);

    assert(face1Verts.size() == face2Verts.size());
    std::vector<Point_2> flatFace1 = flatten(face1Verts), flatFace2 = flatten(face2Verts);

    if (!intersect(Triangle_2(flatFace1[0], flatFace1[1], flatFace1[2]), Triangle_2(flatFace2[0], flatFace2[1], flatFace2[2])))
        return false;

    Point_3 high = *std::max_element(face1Verts.begin(), face1Verts.end(), [](auto a, auto b)
                                     { return a.z() < b.z(); });
    Point_3 low = *std::min_element(face2Verts.begin(), face2Verts.end(), [](auto a, auto b)
                                    { return a.z() < b.z(); });
    Plane_3 plane1(high, Vector_3(0, 0, CGAL::Polygon_mesh_processing::compute_face_normal(face1, sm).z()));
    Plane_3 plane2(low, Vector_3(0, 0, CGAL::Polygon_mesh_processing::compute_face_normal(face2, sm).z()));

    Mesh_Scene_Options mso;
    mso.colored_face = [](const Mesh &, typename Mesh::Face_index) -> bool
    { return true; };
    mso.face_color = [face1, face2](const Mesh &sm, typename Mesh::Face_index fi) -> CGAL::IO::Color
    {
        if (fi == face1)
            return CGAL::IO::Color(0xFF, 0, 0);
        if (fi == face2)
            return CGAL::IO::Color(0, 0xFF, 0);
        return CGAL::IO::Color(0x99, 0x99, 0x99);
    };
    mso.ignore_all_edges(true);
    // CGAL::draw(sm, mso);

    assert(CGAL::Polygon_mesh_processing::compute_face_normal(face1, sm).z() <= 0);

    for (int i = 0; i < face1Verts.size(); i++)
    {
        if (!plane1.has_on_positive_side(face2Verts[i]))
            return false;
        if (!plane2.has_on_positive_side(face1Verts[i]))
            return false;
    }

    std::cout << "succeeded" << face1 << " " << face2 << std::endl;
    return true;
}

void SupportsCalc::addFace(Mesh &mesh, const std::vector<Vertex> &face, bool reverse) const
{
    if (face.size() <= 1)
        return;

    if (reverse)
    {
        for (int i = 1; i < face.size() - 1; i++)
        {
            mesh.add_face(face[0], face[i + 1], face[i]);
        }
        return;
    }
    for (int i = 1; i < face.size() - 1; i++)
    {
        mesh.add_face(face[0], face[i], face[i + 1]);
    }
}

void SupportsCalc::addSupportForRay(Mesh& support, const Ray_3& query) const
{
    std::optional<Point_3> inter = meshBVH.intersectBVH(query);
    Point_3 source = query.source();
    Point_3 actualInt;
    if (inter)
    {
        actualInt = *inter;
    } else
    {
        actualInt = Point_3(source.x(), source.y(), 0);
    }

    std::vector<Vertex> upperFace = {support.add_vertex(Point_3(source.x() + supportsGridXOffset/2.0, source.y() + supportsGridYOffset/2.0, source.z())),
                                     support.add_vertex(Point_3(source.x() + supportsGridXOffset/2.0, source.y() - supportsGridYOffset/2.0, source.z())),
                                     support.add_vertex(Point_3(source.x() - supportsGridXOffset/2.0, source.y() - supportsGridYOffset/2.0, source.z())),
                                     support.add_vertex(Point_3(source.x() - supportsGridXOffset/2.0, source.y() + supportsGridYOffset/2.0, source.z()))};
    
    std::vector<Vertex> lowerFace = {support.add_vertex(Point_3(actualInt.x() + supportsGridXOffset/2.0, actualInt.y() + supportsGridYOffset/2.0, actualInt.z())),
                                     support.add_vertex(Point_3(actualInt.x() + supportsGridXOffset/2.0, actualInt.y() - supportsGridYOffset/2.0, actualInt.z())),
                                     support.add_vertex(Point_3(actualInt.x() - supportsGridXOffset/2.0, actualInt.y() - supportsGridYOffset/2.0, actualInt.z())),
                                     support.add_vertex(Point_3(actualInt.x() - supportsGridXOffset/2.0, actualInt.y() + supportsGridYOffset/2.0, actualInt.z()))};
    
    addFace(support, upperFace, true);
    addFace(support, lowerFace, false);

    formPrism(support, upperFace, lowerFace);
}

std::vector<Ray_3> SupportsCalc::getFaceQueries(const Face& f) const
{
    std::vector<Ray_3> queries;
    std::vector<Point_3> faceVerts = getVertsOfFace(sm, f);
    std::vector<Halfplane> faceHps = getFaceHalfplanes(sm, faceVerts);
    Triangle_3 faceTri(faceVerts[0], faceVerts[1], faceVerts[2]);

    CGAL::Bbox_3 bbox = faceTri.bbox();
    for (double x = bbox.xmin() + supportsGridXOffset/2.0; x < bbox.xmax(); x += supportsGridXOffset)
    {
        for (double y = bbox.ymin() + supportsGridYOffset/2.0; y < bbox.ymax(); y += supportsGridYOffset)
        {
            Point_3 sampleCenter(x, y, getPlaneZ(faceTri.supporting_plane(), x, y));
            if (faceHps[0].contains(sampleCenter) && faceHps[1].contains(sampleCenter) && faceHps[2].contains(sampleCenter))
            {
                sampleCenter += Vector_3(0, 0, -0.001);
                queries.emplace_back(sampleCenter, Vector_3(0, 0, -1));
            }
        }
    }

    return queries;
}

Mesh SupportsCalc::supports(const Face &f) const
{
    Mesh support;

    std::vector<Ray_3> queries = getFaceQueries(f);
    
    for (Ray_3 query : queries)
    {
        addSupportForRay(support, query);
    }
    
    return support;
}

Mesh SupportsCalc::totalSupports(int &numSupported) const
{
    CGAL::Graphics_scene gs;
    Mesh_Scene_Options mso;
    mso.ignore_all_edges(true);
    CGAL::add_to_graphics_scene(sm, gs, mso);
    
    Mesh supportsMesh;
    for (Face f : sm.faces())
    {
        if (needsSupport(sm, f))
        {
            numSupported++;
            supportsMesh.join(supports(f));
        }
    }
    
    mso.ignore_all_edges(false);
    
    mso.colored_vertex = [](const Mesh &, typename Mesh::Vertex_index fi) -> bool { return true; };
    mso.vertex_color = [](const Mesh &sm, typename Mesh::Vertex_index fi) -> CGAL::IO::Color { return CGAL::IO::Color(0, 0xFF, 0); };
    
    CGAL::add_to_graphics_scene(supportsMesh, gs, mso);
    // CGAL::draw_graphics_scene(gs);

    return supportsMesh;
}

double SupportsCalc::volume(const Mesh &mesh)
{
    double volume = 0;
    for (Face f : mesh.faces())
    {
        std::vector<Vector_3> points;
        for (Vertex v : mesh.vertices_around_face(mesh.halfedge(f)))
        {
            points.push_back(Vector_3(mesh.point(v).x(), mesh.point(v).y(), mesh.point(v).z()));
        }
        assert(points.size() == 3);

        volume += CGAL::scalar_product(points[0], CGAL::cross_product(points[1], points[2])) / 6.0;
    }

    return fabs(volume);
}

void SupportsCalc::formPrism(Mesh &mesh, const std::vector<Vertex> &upperFace, const std::vector<Vertex> &lowerFace) const
{
    std::vector<std::vector<Vertex>> newFaces;

    for (int i = 0; i < std::min(upperFace.size(), lowerFace.size()); i++)
    {
        std::vector<Vertex> face = {lowerFace[(i + 1) % lowerFace.size()], upperFace[i], lowerFace[i]};
        newFaces.push_back(face);
        face = {lowerFace[(i + 1) % lowerFace.size()], upperFace[(i + 1) % upperFace.size()], upperFace[i]};
        newFaces.push_back(face);
    }

    for (int i = 0; i < newFaces.size(); i++)
    {
        mesh.add_face(CGAL::Iterator_range(newFaces[i].rbegin(), newFaces[i].rend()));
    }
}

std::vector<Point_3> SupportsCalc::getVertsOfFace(const Mesh &sm, const Face &f) const
{
    std::vector<Point_3> verts;

    for (Vertex vert : sm.vertices_around_face(sm.halfedge(f)))
    {
        verts.push_back(sm.point(vert));
    }

    return verts;
}

std::vector<Halfplane> SupportsCalc::getFaceHalfplanes(const Mesh& sm, const std::vector<Point_3>& faceVerts) const
{
    std::vector<Halfplane> faceHalfplanes;

    for (int i = 0; i < faceVerts.size(); i++)
    {
        Plane_3 plane(faceVerts[i], faceVerts[(i + 1) % faceVerts.size()],
                      Point_3(faceVerts[i].x(), faceVerts[i].y(), 0));
        faceHalfplanes.emplace_back(plane, faceVerts[(i + 2) % faceVerts.size()]);
    }

    return faceHalfplanes;
}

Halfplane SupportsCalc::getHalfplaneSupportingFace(const Mesh& sm, const Face& f, const std::vector<Point_3>& faceVerts) const
{
    Plane_3 plane(faceVerts[0], faceVerts[1], faceVerts[2]);
    return Halfplane(plane, faceVerts[0] + CGAL::Polygon_mesh_processing::compute_face_normal(f, sm));
}

std::vector<Point_2> SupportsCalc::flatten(const std::vector<Point_3> &pts) const
{
    std::vector<Point_2> flat;

    for (Point_3 p : pts)
    {
        flat.emplace_back(p.x(), p.y());
    }

    return flat;
}
