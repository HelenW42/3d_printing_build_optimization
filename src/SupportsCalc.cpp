#include "SupportsCalc.h"
#include "Presentation.h"

typedef CGAL::Graphics_scene_options<Mesh, typename Mesh::Vertex_index, typename Mesh::Edge_index, typename Mesh::Face_index> Mesh_Scene_Options;

void SupportsCalc::rotateX(Point_3 &p, double theta)
{
    p = Point_3(p.x(), p.y() * cos(theta) - p.z() * sin(theta), p.y() * sin(theta) + p.z() * cos(theta));
}

void SupportsCalc::rotateY(Point_3 &p, double phi)
{
    p = Point_3(p.x() * cos(phi) + p.z() * sin(phi), p.y(), p.x() * (-sin(phi)) + p.z() * cos(phi));
}

void SupportsCalc::rotateX(Vector_3 &p, double theta)
{
    p = Vector_3(p.x(), p.y() * cos(theta) - p.z() * sin(theta), p.y() * sin(theta) + p.z() * cos(theta));
}

void SupportsCalc::rotateY(Vector_3 &p, double phi)
{
    p = Vector_3(p.x() * cos(phi) + p.z() * sin(phi), p.y(), p.x() * (-sin(phi)) + p.z() * cos(phi));
}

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

void SupportsCalc::rotate(Mesh &sm, double theta, double phi)
{
    for (Vertex v : sm.vertices())
    {
        rotateX(sm.point(v), theta);
        rotateY(sm.point(v), phi);
    }
}

void SupportsCalc::translate(Mesh &sm, double x, double y, double z)
{
    Vector_3 translation(x, y, z);
    translate(sm, translation);
}

void SupportsCalc::translate(Mesh &sm, const Vector_3 &vec)
{
    for (Vertex v : sm.vertices())
    {
        sm.point(v) += vec;
    }
}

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

// rotated frame
Vector_3 faceNormal(const Mesh &sm, const Face &f)
{
    return CGAL::Polygon_mesh_processing::compute_face_normal(f, sm);
}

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

// world frame -> rotated frame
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

// rotated frame -> world frame
std::vector<Ray_3> SupportsCalc::getFaceQueries(const Face &f) const
{
    std::vector<Ray_3> queries;
    std::vector<Point_3> faceVerts = getVertsOfFace(sm, f);
    Triangle_3 faceTri(faceVerts[0], faceVerts[1], faceVerts[2]);

    Triangle_2 flatFace(Point_2(faceVerts[0].x(), faceVerts[0].y()),
                        Point_2(faceVerts[1].x(), faceVerts[1].y()),
                        Point_2(faceVerts[2].x(), faceVerts[2].y()));

    CGAL::Bbox_3 bbox = faceTri.bbox();

    Vector_3 rayDir = inverseTransform(Vector_3(0, 0, -1));
    for (double x = bbox.xmin() + supportsGridXOffset / 2.0; x < bbox.xmax(); x += supportsGridXOffset)
    {
        for (double y = bbox.ymin() + supportsGridYOffset / 2.0; y < bbox.ymax(); y += supportsGridYOffset)
        {
            Point_3 sampleCenter(x, y, getPlaneZ(faceTri.supporting_plane(), x, y));
            Point_2 sampleCenter2D(x, y);
            if (flatFace.bounded_side(sampleCenter2D) == CGAL::ON_BOUNDED_SIDE)
            {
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

// world frame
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

// world frame
Mesh SupportsCalc::totalSupports(int &numSupported) const
{

    Mesh supportsMesh;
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

// world frame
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

// rotated frame
double SupportsCalc::faceAngle(const Face& f) const
{
    return CGAL::approximate_angle(faceNormal(f), Vector_3(0, 0, 1));
}

// rotated frame
Vector_3 SupportsCalc::faceNormal(const Face& f) const
{
    std::vector<Point_3> faceVerts = getVertsOfFace(sm, f);
    Vector_3 norm = CGAL::cross_product(faceVerts[2] - faceVerts[1], faceVerts[0] - faceVerts[1]);
    return norm;
}

// rotated frame
bool SupportsCalc::onPrintBed(const Face& f) const
{
    for (Vertex v : sm.vertices_around_face(sm.halfedge(f)))
    {
        if (sm.point(v).z() > tol)
            return false;
    }
    return true;
}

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

// NA
Point_3 SupportsCalc::transform(const Point_3& p) const
{
    Point_3 transformed = p;
    rotateX(transformed, angleFromX);
    rotateY(transformed, angleFromY);
    transformed -= offsetToXYPlane;
    return transformed;
}

Point_3 SupportsCalc::inverseTransform(const Point_3& transformed) const
{
    Point_3 p = transformed;
    rotateX(p, -angleFromX);
    rotateY(p, -angleFromY);
    p += offsetToXYPlane;
    return p;
}

Vector_3 SupportsCalc::transform(const Vector_3& p) const
{
    Vector_3 transformed = p;
    rotateX(transformed, angleFromX);
    rotateY(transformed, angleFromY);
    transformed -= offsetToXYPlane;
    return transformed;
}

Vector_3 SupportsCalc::inverseTransform(const Vector_3& transformed) const
{
    Vector_3 p = transformed;
    rotateX(p, -angleFromX);
    rotateY(p, -angleFromY);
    p += offsetToXYPlane;
    return p;
}
