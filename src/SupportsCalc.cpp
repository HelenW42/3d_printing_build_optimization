#include "SupportsCalc.h"
#include "Presentation.h"

typedef CGAL::Graphics_scene_options<Mesh, typename Mesh::Vertex_index, typename Mesh::Edge_index, typename Mesh::Face_index> Mesh_Scene_Options;

///////////////////////////////////////////////////////////////////////////////////////////////////////////
// STATIC MEMBER FUNCTIONS
///////////////////////////////////////////////////////////////////////////////////////////////////////////

// rotate the point theta rad about the x axis
void SupportsCalc::rotateX(Point_3 &p, double theta)
{
    p = Point_3(p.x(), p.y() * cos(theta) - p.z() * sin(theta), p.y() * sin(theta) + p.z() * cos(theta));
}

// rotate the point phi rad about the y axis
void SupportsCalc::rotateY(Point_3 &p, double phi)
{
    p = Point_3(p.x() * cos(phi) + p.z() * sin(phi), p.y(), p.x() * (-sin(phi)) + p.z() * cos(phi));
}

// rotate the vector theta rad about the x axis
void SupportsCalc::rotateX(Vector_3 &p, double theta)
{
    p = Vector_3(p.x(), p.y() * cos(theta) - p.z() * sin(theta), p.y() * sin(theta) + p.z() * cos(theta));
}

// rotate the point phi rad about the y axis
void SupportsCalc::rotateY(Vector_3 &p, double phi)
{
    p = Vector_3(p.x() * cos(phi) + p.z() * sin(phi), p.y(), p.x() * (-sin(phi)) + p.z() * cos(phi));
}

Transform SupportsCalc::constructChangeOfBasisFromStandard(const std::vector<Vector_3> &newBasis)
{
    assert(newBasis.size() == 3);
    return Transform(newBasis[0].x(), newBasis[1].x(), newBasis[2].x(),
                     newBasis[0].y(), newBasis[1].y(), newBasis[2].y(),
                     newBasis[0].z(), newBasis[1].z(), newBasis[2].z());
}

// scale the mesh by a factor
void SupportsCalc::scale(Mesh &sm, double scalingFactor)
{
    for (Vertex v : sm.vertices())
    {
        Point_3 p = sm.point(v);
        Vector_3 pointVec(p.x(), p.y(), p.z());
        Vector_3 scaledVec = scalingFactor * pointVec;
        Vector_3 offset = scaledVec - pointVec;
        sm.point(v) += offset;
    }
}

// rotate the mesh theta rad about the x axis
// and phi rad about the y axis
void SupportsCalc::rotate(Mesh &sm, double theta, double phi)
{
    for (Vertex v : sm.vertices())
    {
        rotateX(sm.point(v), theta);
        rotateY(sm.point(v), phi);
    }
}

// translate the mesh by vector v = (x,y,z)
void SupportsCalc::translate(Mesh &sm, double x, double y, double z)
{
    Vector_3 translation(x, y, z);
    translate(sm, translation);
}

// translate the mesh by vec
void SupportsCalc::translate(Mesh &sm, const Vector_3 &vec)
{
    for (Vertex v : sm.vertices())
    {
        sm.point(v) += vec;
    }
}

// translate the mesh such that the lowest
// point lies on the print bed
void SupportsCalc::tare(Mesh &sm)
{
    double lowestZ = INFINITY;

    for (Vertex v : sm.vertices())
    {
        if (sm.point(v).z() < lowestZ)
            lowestZ = sm.point(v).z();
    }

    translate(sm, 0, 0, -lowestZ);
}

void SupportsCalc::transform(Mesh &sm, const Transform &t)
{
    for (Vertex v : sm.vertices())
    {
        sm.point(v) = t(sm.point(v));
    }
}

// computes the face normal
// world frame
Vector_3 faceNormal(const Mesh &sm, const Face &f)
{
    return CGAL::Polygon_mesh_processing::compute_face_normal(f, sm);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////
// NON-STATIC MEMBER FUNCTIONS
///////////////////////////////////////////////////////////////////////////////////////////////////////////

// adds the face to the mesh
// face must be a triangle
// world frame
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

// computes the support column for the ray
// world frame -> rotated frame (? TODO: figure out if this should happen in the rotated frame or world frame)
void SupportsCalc::addSupportForRay(Mesh &support, const Ray_3 &query) const
{
    std::optional<Point_3> inter = meshBVH.intersectBVH(query);
    Point_3 source = transform(query.source());
    Point_3 actualInt;
    if (inter)
    {
        actualInt = *inter;
        actualInt = transform(actualInt);
    }
    else
    {
        actualInt = Point_3(source.x(), source.y(), 0);
    }

    std::vector<Vertex> upperFace = {support.add_vertex(inverseTransform(Point_3(source.x() + supportsGridXOffset / 2.0, source.y() + supportsGridYOffset / 2.0, source.z()))),
                                     support.add_vertex(inverseTransform(Point_3(source.x() + supportsGridXOffset / 2.0, source.y() - supportsGridYOffset / 2.0, source.z()))),
                                     support.add_vertex(inverseTransform(Point_3(source.x() - supportsGridXOffset / 2.0, source.y() - supportsGridYOffset / 2.0, source.z()))),
                                     support.add_vertex(inverseTransform(Point_3(source.x() - supportsGridXOffset / 2.0, source.y() + supportsGridYOffset / 2.0, source.z())))};

    std::vector<Vertex> lowerFace = {support.add_vertex(inverseTransform(Point_3(actualInt.x() + supportsGridXOffset / 2.0, actualInt.y() + supportsGridYOffset / 2.0, actualInt.z()))),
                                     support.add_vertex(inverseTransform(Point_3(actualInt.x() + supportsGridXOffset / 2.0, actualInt.y() - supportsGridYOffset / 2.0, actualInt.z()))),
                                     support.add_vertex(inverseTransform(Point_3(actualInt.x() - supportsGridXOffset / 2.0, actualInt.y() - supportsGridYOffset / 2.0, actualInt.z()))),
                                     support.add_vertex(inverseTransform(Point_3(actualInt.x() - supportsGridXOffset / 2.0, actualInt.y() + supportsGridYOffset / 2.0, actualInt.z())))};

    addFace(support, upperFace, true);
    addFace(support, lowerFace, false);

    formPrism(support, upperFace, lowerFace);
}

// get triangle face samples
// rotated frame -> world frame (BVH in standard)
std::vector<Ray_3> SupportsCalc::getFaceQueries(const Face &f) const
{
    // in rotated reference frame
    std::vector<Ray_3> queries;
    std::vector<Point_3> faceVerts = getVertsOfFace(sm, f);
    Triangle_3 faceTri(faceVerts[0], faceVerts[1], faceVerts[2]);

    Triangle_2 flatFace(Point_2(faceVerts[0].x(), faceVerts[0].y()),
                        Point_2(faceVerts[1].x(), faceVerts[1].y()),
                        Point_2(faceVerts[2].x(), faceVerts[2].y()));

    CGAL::Bbox_3 bbox = faceTri.bbox();

    for (double x = bbox.xmin() + supportsGridXOffset / 2.0; x < bbox.xmax(); x += supportsGridXOffset)
    {
        for (double y = bbox.ymin() + supportsGridYOffset / 2.0; y < bbox.ymax(); y += supportsGridYOffset)
        {
            Point_3 sampleCenter(x, y, getPlaneZ(faceTri.supporting_plane(), x, y));
            Point_2 sampleCenter2D(x, y);
            if (flatFace.bounded_side(sampleCenter2D) == CGAL::ON_BOUNDED_SIDE)
            {
                Vector_3 rayDir = inverseTransform(Point_3(x, y, 0) - sampleCenter);
                sampleCenter = inverseTransform(sampleCenter);
                queries.emplace_back(sampleCenter, rayDir);
            }
        }
    }

    // if (queries.empty())
    // {
    //     Point_3 faceCenter((faceVerts[0].x() + faceVerts[1].x() + faceVerts[2].x()) / 3,
    //                        (faceVerts[0].y() + faceVerts[1].y() + faceVerts[2].y()) / 3,
    //                        (faceVerts[0].z() + faceVerts[1].z() + faceVerts[2].z()) / 3);
    //     faceCenter = inverseTransform(faceCenter);
    //     queries.emplace_back(faceCenter, rayDir);
    // }

    return queries;
}

// calculate supports for face
// rotated frame (? BVH in standard, but supports in face)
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

// total supports for mesh
// world frame
Mesh SupportsCalc::totalSupports(int &numSupported) const
{
    Mesh supportsMesh;
    Mesh_Scene_Options mso;
    mso.ignore_all_edges(true);
    mso.colored_face = [](const Mesh &, typename Mesh::Face_index) -> bool
    { return true; };

    mso.face_color = [this](const Mesh &sm, typename Mesh::Face_index fi) -> CGAL::IO::Color
    {
        if (this->needsSupport(fi))
        {
            // #4dd0e1
            return CGAL::IO::Color(0x4d, 0xd0, 0xe1);
        }
        // #81909d
        return CGAL::IO::Color(0x7E, 0x8B, 0x9E);
    };

    // CGAL::Graphics_scene gs;
    // gs.add_segment(transform(Point_3(0, 0, 0)), transform(Point_3(10, 0, 0)));
    // gs.add_segment(transform(Point_3(0, 0, 0)), transform(Point_3(0, 10, 0)));
    // gs.add_segment(transform(Point_3(0, 0, 0)), transform(Point_3(0, 0, 10)));
    // CGAL::add_to_graphics_scene(sm, gs, mso);
    // CGAL::draw_graphics_scene(gs);_needs_support_viewer

    for (Face f : sm.faces())
    {
        if (needsSupport(f))
        {
            numSupported++;
            supportsMesh.join(supports(f));
        }
    }

    return supportsMesh;
}

// calculate volume of mesh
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

// generate prism for support columns
// world frame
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

// gives points in rotated frame
std::vector<Point_3> SupportsCalc::getVertsOfFace(const Mesh &sm, const Face &f) const
{
    std::vector<Point_3> verts;

    for (Vertex vert : sm.vertices_around_face(sm.halfedge(f)))
    {
        verts.push_back(transform(sm.point(vert)));
    }

    return verts;
}

Point_3 SupportsCalc::faceCenter(const Face &f) const
{
    double faceX = 0;
    double faceY = 0;
    double faceZ = 0;
    std::vector<Point_3> faceVerts = getVertsOfFace(sm, f);\

    for (Point_3 p : faceVerts)
    {
        faceX += p.x();
        faceY += p.y();
        faceZ += p.z();
    }

    faceX /= faceVerts.size();
    faceY /= faceVerts.size();
    faceZ /= faceVerts.size();
    return Point_3(faceX, faceY, faceZ);
}

// gets angle from pos. z axis of face normal
// rotated frame
double SupportsCalc::faceAngle(const Face &f) const
{
    Point_3 center = faceCenter(f);
    return CGAL::approximate_angle(faceNormal(f), center - Point_3(center.x(), center.y(), 0));
}

// compute face normal in rotated frame
// rotated frame
Vector_3 SupportsCalc::faceNormal(const Face &f) const
{
    std::vector<Point_3> faceVerts = getVertsOfFace(sm, f);
    assert(faceVerts.size() == 3);
    Vector_3 cross = CGAL::cross_product(faceVerts[1] - faceVerts[0], faceVerts[2] - faceVerts[0]);

    return cross / CGAL::squared_length(cross);
}

// calculates whether the face is on the print bed
// rotated frame
bool SupportsCalc::onPrintBed(const Face &f) const
{
    std::vector<Point_3> faceVerts = getVertsOfFace(sm, f);
    for (Point_3 p : faceVerts)
    {
        if (p.z() > tol)
            return false;
    }
    return true;
}

// calculates whether face needs support
// rotated frame
bool SupportsCalc::needsSupport(const Face &f) const
{
    if (onPrintBed(f))
        return false;
    double angle = faceAngle(f);
    if (angle < 135)
        return false;
    if (fabs(angle - 180) > tol)
        return true;

    return true;
}

// transform from standard to face frame
Point_3 SupportsCalc::transform(const Point_3 &_p) const
{
    return faceBasis.inverse()(_p + originTranslation);
}

// transform from face to standard framerotated frame
Point_3 SupportsCalc::inverseTransform(const Point_3 &transformed) const
{
    return faceBasis(transformed) - originTranslation;
}

// transform from standard to face frame
Vector_3 SupportsCalc::transform(const Vector_3 &_p) const
{
    return faceBasis.inverse()(_p);
}

// transform from face to standard frame
Vector_3 SupportsCalc::inverseTransform(const Vector_3 &transformed) const
{
    return faceBasis(transformed);
}
