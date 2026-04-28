/****************************************************************************
** Meta object code from reading C++ file 'camera.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.10.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../../../../CGAL-6.1.1/GraphicsView/include/CGAL/Qt/camera.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'camera.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.10.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN4CGAL9qglviewer6CameraE_t {};
} // unnamed namespace

template <> constexpr inline auto CGAL::qglviewer::Camera::qt_create_metaobjectdata<qt_meta_tag_ZN4CGAL9qglviewer6CameraE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "CGAL::qglviewer::Camera",
        "setPosition",
        "",
        "Vec",
        "pos",
        "setOrientation",
        "Quaternion",
        "q",
        "theta",
        "phi",
        "setUpVector",
        "up",
        "noMove",
        "setViewDirection",
        "direction",
        "lookAt",
        "target",
        "showEntireScene",
        "fitSphere",
        "center",
        "radius",
        "fitBoundingBox",
        "min",
        "max",
        "fitScreenRegion",
        "QRect",
        "rectangle",
        "centerScene",
        "interpolateToZoomOnPixel",
        "QPoint",
        "pixel",
        "interpolateToFitScene",
        "interpolateTo",
        "Frame",
        "fr",
        "duration",
        "setType",
        "Type",
        "type",
        "setFieldOfView",
        "fov",
        "setHorizontalFieldOfView",
        "hfov",
        "setFOVToFitScene",
        "setAspectRatio",
        "aspect",
        "setScreenWidthAndHeight",
        "width",
        "height",
        "devicePixelRatio",
        "setZNearCoefficient",
        "coef",
        "setZClippingCoefficient",
        "setOrthoZNear",
        "z",
        "orthoZNear",
        "setSceneRadius",
        "setSceneCenter",
        "setSceneCenterFromPixel",
        "setSceneBoundingBox",
        "setPivotPoint",
        "point",
        "setPivotPointFromPixel",
        "setFrame",
        "ManipulatedCameraFrame*",
        "mcf",
        "setKeyFrameInterpolator",
        "i",
        "KeyFrameInterpolator*",
        "kfi",
        "addKeyFrameToPath",
        "playPath",
        "deletePath",
        "resetPath",
        "setFlySpeed",
        "speed",
        "onFrameModified"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'setPosition'
        QtMocHelpers::SlotData<void(const Vec &)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Slot 'setOrientation'
        QtMocHelpers::SlotData<void(const Quaternion &)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 6, 7 },
        }}),
        // Slot 'setOrientation'
        QtMocHelpers::SlotData<void(qreal, qreal)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QReal, 8 }, { QMetaType::QReal, 9 },
        }}),
        // Slot 'setUpVector'
        QtMocHelpers::SlotData<void(const Vec &, bool)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 11 }, { QMetaType::Bool, 12 },
        }}),
        // Slot 'setUpVector'
        QtMocHelpers::SlotData<void(const Vec &)>(10, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { 0x80000000 | 3, 11 },
        }}),
        // Slot 'setViewDirection'
        QtMocHelpers::SlotData<void(const Vec &)>(13, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 14 },
        }}),
        // Slot 'lookAt'
        QtMocHelpers::SlotData<void(const Vec &)>(15, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 16 },
        }}),
        // Slot 'showEntireScene'
        QtMocHelpers::SlotData<void()>(17, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'fitSphere'
        QtMocHelpers::SlotData<void(const Vec &, qreal)>(18, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 19 }, { QMetaType::QReal, 20 },
        }}),
        // Slot 'fitBoundingBox'
        QtMocHelpers::SlotData<void(const Vec &, const Vec &)>(21, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 22 }, { 0x80000000 | 3, 23 },
        }}),
        // Slot 'fitScreenRegion'
        QtMocHelpers::SlotData<void(const QRect &)>(24, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 25, 26 },
        }}),
        // Slot 'centerScene'
        QtMocHelpers::SlotData<void()>(27, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'interpolateToZoomOnPixel'
        QtMocHelpers::SlotData<void(const QPoint &)>(28, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 29, 30 },
        }}),
        // Slot 'interpolateToFitScene'
        QtMocHelpers::SlotData<void()>(31, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'interpolateTo'
        QtMocHelpers::SlotData<void(const Frame &, qreal)>(32, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 33, 34 }, { QMetaType::QReal, 35 },
        }}),
        // Slot 'setType'
        QtMocHelpers::SlotData<void(enum Type)>(36, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 37, 38 },
        }}),
        // Slot 'setFieldOfView'
        QtMocHelpers::SlotData<void(qreal)>(39, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QReal, 40 },
        }}),
        // Slot 'setHorizontalFieldOfView'
        QtMocHelpers::SlotData<void(qreal)>(41, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QReal, 42 },
        }}),
        // Slot 'setFOVToFitScene'
        QtMocHelpers::SlotData<void()>(43, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'setAspectRatio'
        QtMocHelpers::SlotData<void(qreal)>(44, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QReal, 45 },
        }}),
        // Slot 'setScreenWidthAndHeight'
        QtMocHelpers::SlotData<void(int, int, qreal)>(46, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 47 }, { QMetaType::Int, 48 }, { QMetaType::QReal, 49 },
        }}),
        // Slot 'setScreenWidthAndHeight'
        QtMocHelpers::SlotData<void(int, int)>(46, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { QMetaType::Int, 47 }, { QMetaType::Int, 48 },
        }}),
        // Slot 'setZNearCoefficient'
        QtMocHelpers::SlotData<void(qreal)>(50, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QReal, 51 },
        }}),
        // Slot 'setZClippingCoefficient'
        QtMocHelpers::SlotData<void(qreal)>(52, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QReal, 51 },
        }}),
        // Slot 'setOrthoZNear'
        QtMocHelpers::SlotData<void(qreal)>(53, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QReal, 54 },
        }}),
        // Slot 'orthoZNear'
        QtMocHelpers::SlotData<qreal()>(55, 2, QMC::AccessPublic, QMetaType::QReal),
        // Slot 'setSceneRadius'
        QtMocHelpers::SlotData<void(qreal)>(56, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QReal, 20 },
        }}),
        // Slot 'setSceneCenter'
        QtMocHelpers::SlotData<void(const Vec &)>(57, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 19 },
        }}),
        // Slot 'setSceneCenterFromPixel'
        QtMocHelpers::SlotData<bool(const QPoint &)>(58, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { 0x80000000 | 29, 30 },
        }}),
        // Slot 'setSceneBoundingBox'
        QtMocHelpers::SlotData<void(const Vec &, const Vec &)>(59, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 22 }, { 0x80000000 | 3, 23 },
        }}),
        // Slot 'setPivotPoint'
        QtMocHelpers::SlotData<void(const Vec &)>(60, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 61 },
        }}),
        // Slot 'setPivotPointFromPixel'
        QtMocHelpers::SlotData<bool(const QPoint &)>(62, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { 0x80000000 | 29, 30 },
        }}),
        // Slot 'setFrame'
        QtMocHelpers::SlotData<void(ManipulatedCameraFrame * const)>(63, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 64, 65 },
        }}),
        // Slot 'setKeyFrameInterpolator'
        QtMocHelpers::SlotData<void(unsigned int, KeyFrameInterpolator * const)>(66, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::UInt, 67 }, { 0x80000000 | 68, 69 },
        }}),
        // Slot 'addKeyFrameToPath'
        QtMocHelpers::SlotData<void(unsigned int)>(70, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::UInt, 67 },
        }}),
        // Slot 'playPath'
        QtMocHelpers::SlotData<void(unsigned int)>(71, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::UInt, 67 },
        }}),
        // Slot 'deletePath'
        QtMocHelpers::SlotData<void(unsigned int)>(72, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::UInt, 67 },
        }}),
        // Slot 'resetPath'
        QtMocHelpers::SlotData<void(unsigned int)>(73, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::UInt, 67 },
        }}),
        // Slot 'setFlySpeed'
        QtMocHelpers::SlotData<void(qreal)>(74, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QReal, 75 },
        }}),
        // Slot 'onFrameModified'
        QtMocHelpers::SlotData<void()>(76, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<Camera, qt_meta_tag_ZN4CGAL9qglviewer6CameraE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject CGAL::qglviewer::Camera::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN4CGAL9qglviewer6CameraE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN4CGAL9qglviewer6CameraE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN4CGAL9qglviewer6CameraE_t>.metaTypes,
    nullptr
} };

void CGAL::qglviewer::Camera::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<Camera *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->setPosition((*reinterpret_cast<std::add_pointer_t<Vec>>(_a[1]))); break;
        case 1: _t->setOrientation((*reinterpret_cast<std::add_pointer_t<Quaternion>>(_a[1]))); break;
        case 2: _t->setOrientation((*reinterpret_cast<std::add_pointer_t<qreal>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<qreal>>(_a[2]))); break;
        case 3: _t->setUpVector((*reinterpret_cast<std::add_pointer_t<Vec>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 4: _t->setUpVector((*reinterpret_cast<std::add_pointer_t<Vec>>(_a[1]))); break;
        case 5: _t->setViewDirection((*reinterpret_cast<std::add_pointer_t<Vec>>(_a[1]))); break;
        case 6: _t->lookAt((*reinterpret_cast<std::add_pointer_t<Vec>>(_a[1]))); break;
        case 7: _t->showEntireScene(); break;
        case 8: _t->fitSphere((*reinterpret_cast<std::add_pointer_t<Vec>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<qreal>>(_a[2]))); break;
        case 9: _t->fitBoundingBox((*reinterpret_cast<std::add_pointer_t<Vec>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<Vec>>(_a[2]))); break;
        case 10: _t->fitScreenRegion((*reinterpret_cast<std::add_pointer_t<QRect>>(_a[1]))); break;
        case 11: _t->centerScene(); break;
        case 12: _t->interpolateToZoomOnPixel((*reinterpret_cast<std::add_pointer_t<QPoint>>(_a[1]))); break;
        case 13: _t->interpolateToFitScene(); break;
        case 14: _t->interpolateTo((*reinterpret_cast<std::add_pointer_t<Frame>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<qreal>>(_a[2]))); break;
        case 15: _t->setType((*reinterpret_cast<std::add_pointer_t<enum Type>>(_a[1]))); break;
        case 16: _t->setFieldOfView((*reinterpret_cast<std::add_pointer_t<qreal>>(_a[1]))); break;
        case 17: _t->setHorizontalFieldOfView((*reinterpret_cast<std::add_pointer_t<qreal>>(_a[1]))); break;
        case 18: _t->setFOVToFitScene(); break;
        case 19: _t->setAspectRatio((*reinterpret_cast<std::add_pointer_t<qreal>>(_a[1]))); break;
        case 20: _t->setScreenWidthAndHeight((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<qreal>>(_a[3]))); break;
        case 21: _t->setScreenWidthAndHeight((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 22: _t->setZNearCoefficient((*reinterpret_cast<std::add_pointer_t<qreal>>(_a[1]))); break;
        case 23: _t->setZClippingCoefficient((*reinterpret_cast<std::add_pointer_t<qreal>>(_a[1]))); break;
        case 24: _t->setOrthoZNear((*reinterpret_cast<std::add_pointer_t<qreal>>(_a[1]))); break;
        case 25: { qreal _r = _t->orthoZNear();
            if (_a[0]) *reinterpret_cast<qreal*>(_a[0]) = std::move(_r); }  break;
        case 26: _t->setSceneRadius((*reinterpret_cast<std::add_pointer_t<qreal>>(_a[1]))); break;
        case 27: _t->setSceneCenter((*reinterpret_cast<std::add_pointer_t<Vec>>(_a[1]))); break;
        case 28: { bool _r = _t->setSceneCenterFromPixel((*reinterpret_cast<std::add_pointer_t<QPoint>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 29: _t->setSceneBoundingBox((*reinterpret_cast<std::add_pointer_t<Vec>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<Vec>>(_a[2]))); break;
        case 30: _t->setPivotPoint((*reinterpret_cast<std::add_pointer_t<Vec>>(_a[1]))); break;
        case 31: { bool _r = _t->setPivotPointFromPixel((*reinterpret_cast<std::add_pointer_t<QPoint>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 32: _t->setFrame((*reinterpret_cast<std::add_pointer_t<ManipulatedCameraFrame*>>(_a[1]))); break;
        case 33: _t->setKeyFrameInterpolator((*reinterpret_cast<std::add_pointer_t<uint>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<KeyFrameInterpolator*>>(_a[2]))); break;
        case 34: _t->addKeyFrameToPath((*reinterpret_cast<std::add_pointer_t<uint>>(_a[1]))); break;
        case 35: _t->playPath((*reinterpret_cast<std::add_pointer_t<uint>>(_a[1]))); break;
        case 36: _t->deletePath((*reinterpret_cast<std::add_pointer_t<uint>>(_a[1]))); break;
        case 37: _t->resetPath((*reinterpret_cast<std::add_pointer_t<uint>>(_a[1]))); break;
        case 38: _t->setFlySpeed((*reinterpret_cast<std::add_pointer_t<qreal>>(_a[1]))); break;
        case 39: _t->onFrameModified(); break;
        default: ;
        }
    }
}

const QMetaObject *CGAL::qglviewer::Camera::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CGAL::qglviewer::Camera::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN4CGAL9qglviewer6CameraE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int CGAL::qglviewer::Camera::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 40)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 40;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 40)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 40;
    }
    return _id;
}
QT_WARNING_POP
