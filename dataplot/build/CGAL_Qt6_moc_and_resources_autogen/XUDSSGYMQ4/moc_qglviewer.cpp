/****************************************************************************
** Meta object code from reading C++ file 'qglviewer.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.10.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../../../../CGAL-6.1.1/GraphicsView/include/CGAL/Qt/qglviewer.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'qglviewer.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN4CGAL9QGLViewerE_t {};
} // unnamed namespace

template <> constexpr inline auto CGAL::QGLViewer::qt_create_metaobjectdata<qt_meta_tag_ZN4CGAL9QGLViewerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "CGAL::QGLViewer",
        "viewerInitialized",
        "",
        "drawNeeded",
        "drawFinished",
        "automatic",
        "animateNeeded",
        "helpRequired",
        "axisIsDrawnChanged",
        "drawn",
        "gridIsDrawnChanged",
        "FPSIsDisplayedChanged",
        "displayed",
        "textIsEnabledChanged",
        "enabled",
        "cameraIsEditedChanged",
        "edited",
        "pointSelected",
        "const QMouseEvent*",
        "e",
        "mouseGrabberChanged",
        "qglviewer::MouseGrabber*",
        "mouseGrabber",
        "contextIsDestroyed",
        "needNewContext",
        "setAxisIsDrawn",
        "draw",
        "setGridIsDrawn",
        "setFPSIsDisplayed",
        "display",
        "setTextIsEnabled",
        "enable",
        "setCameraIsEdited",
        "edit",
        "toggleAxisIsDrawn",
        "toggleGridIsDrawn",
        "toggleFPSIsDisplayed",
        "toggleTextIsEnabled",
        "toggleCameraIsEdited",
        "setBackgroundColor",
        "QColor",
        "color",
        "setForegroundColor",
        "setSceneRadius",
        "radius",
        "setSceneCenter",
        "qglviewer::Vec",
        "center",
        "setSceneBoundingBox",
        "min",
        "max",
        "showEntireScene",
        "setCamera",
        "qglviewer::Camera*",
        "camera",
        "setManipulatedFrame",
        "qglviewer::ManipulatedFrame*",
        "frame",
        "setMouseGrabber",
        "setFullScreen",
        "fullScreen",
        "toggleFullScreen",
        "toggleCameraMode",
        "copyBufferToTexture",
        "GLint",
        "GLenum",
        "setAnimationPeriod",
        "period",
        "startAnimation",
        "stopAnimation",
        "animate",
        "toggleAnimation",
        "help",
        "aboutQGLViewer",
        "select",
        "event",
        "QPoint",
        "point",
        "setSelectBufferSize",
        "size",
        "setSelectRegionWidth",
        "width",
        "setSelectRegionHeight",
        "height",
        "setSelectedName",
        "id",
        "setShortcut",
        "qglviewer::KeyboardAction",
        "action",
        "QKeyCombination",
        "key",
        "::Qt::Modifier",
        "modifier",
        "::Qt::Key",
        "setKeyDescription",
        "description",
        "::Qt::KeyboardModifier",
        "clearShortcuts",
        "setPathKey",
        "index",
        "setPlayPathKeyboardModifiers",
        "::Qt::KeyboardModifiers",
        "modifiers",
        "setAddKeyFrameKeyboardModifiers",
        "setMouseBinding",
        "::Qt::MouseButton",
        "buttons",
        "qglviewer::MouseHandler",
        "handler",
        "qglviewer::MouseAction",
        "withConstraint",
        "button",
        "qglviewer::ClickAction",
        "doubleClick",
        "::Qt::MouseButtons",
        "buttonsBefore",
        "setWheelBinding",
        "setMouseBindingDescription",
        "clearMouseBindings",
        "resetVisualHints",
        "delayedFullScreen",
        "hideMessage"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'viewerInitialized'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'drawNeeded'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'drawFinished'
        QtMocHelpers::SignalData<void(bool)>(4, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 5 },
        }}),
        // Signal 'animateNeeded'
        QtMocHelpers::SignalData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'helpRequired'
        QtMocHelpers::SignalData<void()>(7, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'axisIsDrawnChanged'
        QtMocHelpers::SignalData<void(bool)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 9 },
        }}),
        // Signal 'gridIsDrawnChanged'
        QtMocHelpers::SignalData<void(bool)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 9 },
        }}),
        // Signal 'FPSIsDisplayedChanged'
        QtMocHelpers::SignalData<void(bool)>(11, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 12 },
        }}),
        // Signal 'textIsEnabledChanged'
        QtMocHelpers::SignalData<void(bool)>(13, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 14 },
        }}),
        // Signal 'cameraIsEditedChanged'
        QtMocHelpers::SignalData<void(bool)>(15, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 16 },
        }}),
        // Signal 'pointSelected'
        QtMocHelpers::SignalData<void(const QMouseEvent *)>(17, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 18, 19 },
        }}),
        // Signal 'mouseGrabberChanged'
        QtMocHelpers::SignalData<void(qglviewer::MouseGrabber *)>(20, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 21, 22 },
        }}),
        // Signal 'contextIsDestroyed'
        QtMocHelpers::SignalData<void()>(23, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'needNewContext'
        QtMocHelpers::SignalData<void()>(24, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'setAxisIsDrawn'
        QtMocHelpers::SlotData<void(bool)>(25, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 26 },
        }}),
        // Slot 'setAxisIsDrawn'
        QtMocHelpers::SlotData<void()>(25, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void),
        // Slot 'setGridIsDrawn'
        QtMocHelpers::SlotData<void(bool)>(27, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 26 },
        }}),
        // Slot 'setGridIsDrawn'
        QtMocHelpers::SlotData<void()>(27, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void),
        // Slot 'setFPSIsDisplayed'
        QtMocHelpers::SlotData<void(bool)>(28, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 29 },
        }}),
        // Slot 'setFPSIsDisplayed'
        QtMocHelpers::SlotData<void()>(28, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void),
        // Slot 'setTextIsEnabled'
        QtMocHelpers::SlotData<void(bool)>(30, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 31 },
        }}),
        // Slot 'setTextIsEnabled'
        QtMocHelpers::SlotData<void()>(30, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void),
        // Slot 'setCameraIsEdited'
        QtMocHelpers::SlotData<void(bool)>(32, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 33 },
        }}),
        // Slot 'setCameraIsEdited'
        QtMocHelpers::SlotData<void()>(32, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void),
        // Slot 'toggleAxisIsDrawn'
        QtMocHelpers::SlotData<void()>(34, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'toggleGridIsDrawn'
        QtMocHelpers::SlotData<void()>(35, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'toggleFPSIsDisplayed'
        QtMocHelpers::SlotData<void()>(36, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'toggleTextIsEnabled'
        QtMocHelpers::SlotData<void()>(37, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'toggleCameraIsEdited'
        QtMocHelpers::SlotData<void()>(38, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'setBackgroundColor'
        QtMocHelpers::SlotData<void(const QColor &)>(39, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 40, 41 },
        }}),
        // Slot 'setForegroundColor'
        QtMocHelpers::SlotData<void(const QColor &)>(42, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 40, 41 },
        }}),
        // Slot 'setSceneRadius'
        QtMocHelpers::SlotData<void(qreal)>(43, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QReal, 44 },
        }}),
        // Slot 'setSceneCenter'
        QtMocHelpers::SlotData<void(const qglviewer::Vec &)>(45, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 46, 47 },
        }}),
        // Slot 'setSceneBoundingBox'
        QtMocHelpers::SlotData<void(const qglviewer::Vec &, const qglviewer::Vec &)>(48, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 46, 49 }, { 0x80000000 | 46, 50 },
        }}),
        // Slot 'showEntireScene'
        QtMocHelpers::SlotData<void()>(51, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'setCamera'
        QtMocHelpers::SlotData<void(qglviewer::Camera * const)>(52, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 53, 54 },
        }}),
        // Slot 'setManipulatedFrame'
        QtMocHelpers::SlotData<void(qglviewer::ManipulatedFrame *)>(55, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 56, 57 },
        }}),
        // Slot 'setMouseGrabber'
        QtMocHelpers::SlotData<void(qglviewer::MouseGrabber *)>(58, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 21, 22 },
        }}),
        // Slot 'setFullScreen'
        QtMocHelpers::SlotData<void(bool)>(59, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 60 },
        }}),
        // Slot 'setFullScreen'
        QtMocHelpers::SlotData<void()>(59, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void),
        // Slot 'toggleFullScreen'
        QtMocHelpers::SlotData<void()>(61, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'toggleCameraMode'
        QtMocHelpers::SlotData<void()>(62, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'copyBufferToTexture'
        QtMocHelpers::SlotData<void(GLint, GLenum)>(63, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 64, 2 }, { 0x80000000 | 65, 2 },
        }}),
        // Slot 'copyBufferToTexture'
        QtMocHelpers::SlotData<void(GLint)>(63, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { 0x80000000 | 64, 2 },
        }}),
        // Slot 'setAnimationPeriod'
        QtMocHelpers::SlotData<void(int)>(66, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 67 },
        }}),
        // Slot 'startAnimation'
        QtMocHelpers::SlotData<void()>(68, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'stopAnimation'
        QtMocHelpers::SlotData<void()>(69, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'animate'
        QtMocHelpers::SlotData<void()>(70, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'toggleAnimation'
        QtMocHelpers::SlotData<void()>(71, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'help'
        QtMocHelpers::SlotData<void()>(72, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'aboutQGLViewer'
        QtMocHelpers::SlotData<void()>(73, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'select'
        QtMocHelpers::SlotData<void(const QMouseEvent *)>(74, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 18, 75 },
        }}),
        // Slot 'select'
        QtMocHelpers::SlotData<void(const QPoint &)>(74, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 76, 77 },
        }}),
        // Slot 'setSelectBufferSize'
        QtMocHelpers::SlotData<void(int)>(78, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 79 },
        }}),
        // Slot 'setSelectRegionWidth'
        QtMocHelpers::SlotData<void(int)>(80, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 81 },
        }}),
        // Slot 'setSelectRegionHeight'
        QtMocHelpers::SlotData<void(int)>(82, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 83 },
        }}),
        // Slot 'setSelectedName'
        QtMocHelpers::SlotData<void(int)>(84, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 85 },
        }}),
        // Slot 'setShortcut'
        QtMocHelpers::SlotData<void(qglviewer::KeyboardAction, QKeyCombination)>(86, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 87, 88 }, { 0x80000000 | 89, 90 },
        }}),
        // Slot 'setShortcut'
        QtMocHelpers::SlotData<void(qglviewer::KeyboardAction, ::Qt::Modifier, ::Qt::Key)>(86, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 87, 88 }, { 0x80000000 | 91, 92 }, { 0x80000000 | 93, 90 },
        }}),
        // Slot 'setKeyDescription'
        QtMocHelpers::SlotData<void(QKeyCombination, QString)>(94, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 89, 90 }, { QMetaType::QString, 95 },
        }}),
        // Slot 'setKeyDescription'
        QtMocHelpers::SlotData<void(::Qt::KeyboardModifier, ::Qt::Key, QString)>(94, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 96, 92 }, { 0x80000000 | 93, 90 }, { QMetaType::QString, 95 },
        }}),
        // Slot 'setKeyDescription'
        QtMocHelpers::SlotData<void(::Qt::Modifier, ::Qt::Key, QString)>(94, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 91, 92 }, { 0x80000000 | 93, 90 }, { QMetaType::QString, 95 },
        }}),
        // Slot 'clearShortcuts'
        QtMocHelpers::SlotData<void()>(97, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'setPathKey'
        QtMocHelpers::SlotData<void(int, unsigned int)>(98, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 90 }, { QMetaType::UInt, 99 },
        }}),
        // Slot 'setPathKey'
        QtMocHelpers::SlotData<void(int)>(98, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { QMetaType::Int, 90 },
        }}),
        // Slot 'setPlayPathKeyboardModifiers'
        QtMocHelpers::SlotData<void(::Qt::KeyboardModifiers)>(100, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 101, 102 },
        }}),
        // Slot 'setAddKeyFrameKeyboardModifiers'
        QtMocHelpers::SlotData<void(::Qt::KeyboardModifiers)>(103, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 101, 102 },
        }}),
        // Slot 'setMouseBinding'
        QtMocHelpers::SlotData<void(::Qt::KeyboardModifiers, ::Qt::MouseButton, qglviewer::MouseHandler, qglviewer::MouseAction, bool)>(104, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 101, 102 }, { 0x80000000 | 105, 106 }, { 0x80000000 | 107, 108 }, { 0x80000000 | 109, 88 },
            { QMetaType::Bool, 110 },
        }}),
        // Slot 'setMouseBinding'
        QtMocHelpers::SlotData<void(::Qt::KeyboardModifiers, ::Qt::MouseButton, qglviewer::MouseHandler, qglviewer::MouseAction)>(104, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { 0x80000000 | 101, 102 }, { 0x80000000 | 105, 106 }, { 0x80000000 | 107, 108 }, { 0x80000000 | 109, 88 },
        }}),
        // Slot 'setMouseBinding'
        QtMocHelpers::SlotData<void(::Qt::KeyboardModifiers, ::Qt::MouseButton, qglviewer::ClickAction, bool, ::Qt::MouseButtons)>(104, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 101, 102 }, { 0x80000000 | 105, 111 }, { 0x80000000 | 112, 88 }, { QMetaType::Bool, 113 },
            { 0x80000000 | 114, 115 },
        }}),
        // Slot 'setMouseBinding'
        QtMocHelpers::SlotData<void(::Qt::KeyboardModifiers, ::Qt::MouseButton, qglviewer::ClickAction, bool)>(104, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { 0x80000000 | 101, 102 }, { 0x80000000 | 105, 111 }, { 0x80000000 | 112, 88 }, { QMetaType::Bool, 113 },
        }}),
        // Slot 'setMouseBinding'
        QtMocHelpers::SlotData<void(::Qt::KeyboardModifiers, ::Qt::MouseButton, qglviewer::ClickAction)>(104, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { 0x80000000 | 101, 102 }, { 0x80000000 | 105, 111 }, { 0x80000000 | 112, 88 },
        }}),
        // Slot 'setWheelBinding'
        QtMocHelpers::SlotData<void(::Qt::KeyboardModifiers, qglviewer::MouseHandler, qglviewer::MouseAction, bool)>(116, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 101, 102 }, { 0x80000000 | 107, 108 }, { 0x80000000 | 109, 88 }, { QMetaType::Bool, 110 },
        }}),
        // Slot 'setWheelBinding'
        QtMocHelpers::SlotData<void(::Qt::KeyboardModifiers, qglviewer::MouseHandler, qglviewer::MouseAction)>(116, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { 0x80000000 | 101, 102 }, { 0x80000000 | 107, 108 }, { 0x80000000 | 109, 88 },
        }}),
        // Slot 'setMouseBindingDescription'
        QtMocHelpers::SlotData<void(::Qt::KeyboardModifiers, ::Qt::MouseButton, QString, bool, ::Qt::MouseButtons)>(117, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 101, 102 }, { 0x80000000 | 105, 111 }, { QMetaType::QString, 95 }, { QMetaType::Bool, 113 },
            { 0x80000000 | 114, 115 },
        }}),
        // Slot 'setMouseBindingDescription'
        QtMocHelpers::SlotData<void(::Qt::KeyboardModifiers, ::Qt::MouseButton, QString, bool)>(117, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { 0x80000000 | 101, 102 }, { 0x80000000 | 105, 111 }, { QMetaType::QString, 95 }, { QMetaType::Bool, 113 },
        }}),
        // Slot 'setMouseBindingDescription'
        QtMocHelpers::SlotData<void(::Qt::KeyboardModifiers, ::Qt::MouseButton, QString)>(117, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { 0x80000000 | 101, 102 }, { 0x80000000 | 105, 111 }, { QMetaType::QString, 95 },
        }}),
        // Slot 'setMouseBinding'
        QtMocHelpers::SlotData<void(::Qt::Key, ::Qt::KeyboardModifiers, ::Qt::MouseButton, qglviewer::MouseHandler, qglviewer::MouseAction, bool)>(104, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 93, 90 }, { 0x80000000 | 101, 102 }, { 0x80000000 | 105, 106 }, { 0x80000000 | 107, 108 },
            { 0x80000000 | 109, 88 }, { QMetaType::Bool, 110 },
        }}),
        // Slot 'setMouseBinding'
        QtMocHelpers::SlotData<void(::Qt::Key, ::Qt::KeyboardModifiers, ::Qt::MouseButton, qglviewer::MouseHandler, qglviewer::MouseAction)>(104, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { 0x80000000 | 93, 90 }, { 0x80000000 | 101, 102 }, { 0x80000000 | 105, 106 }, { 0x80000000 | 107, 108 },
            { 0x80000000 | 109, 88 },
        }}),
        // Slot 'setMouseBinding'
        QtMocHelpers::SlotData<void(::Qt::Key, ::Qt::KeyboardModifiers, ::Qt::MouseButton, qglviewer::ClickAction, bool, ::Qt::MouseButtons)>(104, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 93, 90 }, { 0x80000000 | 101, 102 }, { 0x80000000 | 105, 111 }, { 0x80000000 | 112, 88 },
            { QMetaType::Bool, 113 }, { 0x80000000 | 114, 115 },
        }}),
        // Slot 'setMouseBinding'
        QtMocHelpers::SlotData<void(::Qt::Key, ::Qt::KeyboardModifiers, ::Qt::MouseButton, qglviewer::ClickAction, bool)>(104, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { 0x80000000 | 93, 90 }, { 0x80000000 | 101, 102 }, { 0x80000000 | 105, 111 }, { 0x80000000 | 112, 88 },
            { QMetaType::Bool, 113 },
        }}),
        // Slot 'setMouseBinding'
        QtMocHelpers::SlotData<void(::Qt::Key, ::Qt::KeyboardModifiers, ::Qt::MouseButton, qglviewer::ClickAction)>(104, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { 0x80000000 | 93, 90 }, { 0x80000000 | 101, 102 }, { 0x80000000 | 105, 111 }, { 0x80000000 | 112, 88 },
        }}),
        // Slot 'setWheelBinding'
        QtMocHelpers::SlotData<void(::Qt::Key, ::Qt::KeyboardModifiers, qglviewer::MouseHandler, qglviewer::MouseAction, bool)>(116, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 93, 90 }, { 0x80000000 | 101, 102 }, { 0x80000000 | 107, 108 }, { 0x80000000 | 109, 88 },
            { QMetaType::Bool, 110 },
        }}),
        // Slot 'setWheelBinding'
        QtMocHelpers::SlotData<void(::Qt::Key, ::Qt::KeyboardModifiers, qglviewer::MouseHandler, qglviewer::MouseAction)>(116, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { 0x80000000 | 93, 90 }, { 0x80000000 | 101, 102 }, { 0x80000000 | 107, 108 }, { 0x80000000 | 109, 88 },
        }}),
        // Slot 'setMouseBindingDescription'
        QtMocHelpers::SlotData<void(::Qt::Key, ::Qt::KeyboardModifiers, ::Qt::MouseButton, QString, bool, ::Qt::MouseButtons)>(117, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 93, 90 }, { 0x80000000 | 101, 102 }, { 0x80000000 | 105, 111 }, { QMetaType::QString, 95 },
            { QMetaType::Bool, 113 }, { 0x80000000 | 114, 115 },
        }}),
        // Slot 'setMouseBindingDescription'
        QtMocHelpers::SlotData<void(::Qt::Key, ::Qt::KeyboardModifiers, ::Qt::MouseButton, QString, bool)>(117, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { 0x80000000 | 93, 90 }, { 0x80000000 | 101, 102 }, { 0x80000000 | 105, 111 }, { QMetaType::QString, 95 },
            { QMetaType::Bool, 113 },
        }}),
        // Slot 'setMouseBindingDescription'
        QtMocHelpers::SlotData<void(::Qt::Key, ::Qt::KeyboardModifiers, ::Qt::MouseButton, QString)>(117, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { 0x80000000 | 93, 90 }, { 0x80000000 | 101, 102 }, { 0x80000000 | 105, 111 }, { QMetaType::QString, 95 },
        }}),
        // Slot 'clearMouseBindings'
        QtMocHelpers::SlotData<void()>(118, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'resetVisualHints'
        QtMocHelpers::SlotData<void()>(119, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'delayedFullScreen'
        QtMocHelpers::SlotData<void()>(120, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'hideMessage'
        QtMocHelpers::SlotData<void()>(121, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<QGLViewer, qt_meta_tag_ZN4CGAL9QGLViewerE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject CGAL::QGLViewer::staticMetaObject = { {
    QMetaObject::SuperData::link<QOpenGLWidget::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN4CGAL9QGLViewerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN4CGAL9QGLViewerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN4CGAL9QGLViewerE_t>.metaTypes,
    nullptr
} };

void CGAL::QGLViewer::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<QGLViewer *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->viewerInitialized(); break;
        case 1: _t->drawNeeded(); break;
        case 2: _t->drawFinished((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 3: _t->animateNeeded(); break;
        case 4: _t->helpRequired(); break;
        case 5: _t->axisIsDrawnChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 6: _t->gridIsDrawnChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 7: _t->FPSIsDisplayedChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 8: _t->textIsEnabledChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 9: _t->cameraIsEditedChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 10: _t->pointSelected((*reinterpret_cast<std::add_pointer_t<const QMouseEvent*>>(_a[1]))); break;
        case 11: _t->mouseGrabberChanged((*reinterpret_cast<std::add_pointer_t<qglviewer::MouseGrabber*>>(_a[1]))); break;
        case 12: _t->contextIsDestroyed(); break;
        case 13: _t->needNewContext(); break;
        case 14: _t->setAxisIsDrawn((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 15: _t->setAxisIsDrawn(); break;
        case 16: _t->setGridIsDrawn((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 17: _t->setGridIsDrawn(); break;
        case 18: _t->setFPSIsDisplayed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 19: _t->setFPSIsDisplayed(); break;
        case 20: _t->setTextIsEnabled((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 21: _t->setTextIsEnabled(); break;
        case 22: _t->setCameraIsEdited((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 23: _t->setCameraIsEdited(); break;
        case 24: _t->toggleAxisIsDrawn(); break;
        case 25: _t->toggleGridIsDrawn(); break;
        case 26: _t->toggleFPSIsDisplayed(); break;
        case 27: _t->toggleTextIsEnabled(); break;
        case 28: _t->toggleCameraIsEdited(); break;
        case 29: _t->setBackgroundColor((*reinterpret_cast<std::add_pointer_t<QColor>>(_a[1]))); break;
        case 30: _t->setForegroundColor((*reinterpret_cast<std::add_pointer_t<QColor>>(_a[1]))); break;
        case 31: _t->setSceneRadius((*reinterpret_cast<std::add_pointer_t<qreal>>(_a[1]))); break;
        case 32: _t->setSceneCenter((*reinterpret_cast<std::add_pointer_t<qglviewer::Vec>>(_a[1]))); break;
        case 33: _t->setSceneBoundingBox((*reinterpret_cast<std::add_pointer_t<qglviewer::Vec>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<qglviewer::Vec>>(_a[2]))); break;
        case 34: _t->showEntireScene(); break;
        case 35: _t->setCamera((*reinterpret_cast<std::add_pointer_t<qglviewer::Camera*>>(_a[1]))); break;
        case 36: _t->setManipulatedFrame((*reinterpret_cast<std::add_pointer_t<qglviewer::ManipulatedFrame*>>(_a[1]))); break;
        case 37: _t->setMouseGrabber((*reinterpret_cast<std::add_pointer_t<qglviewer::MouseGrabber*>>(_a[1]))); break;
        case 38: _t->setFullScreen((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 39: _t->setFullScreen(); break;
        case 40: _t->toggleFullScreen(); break;
        case 41: _t->toggleCameraMode(); break;
        case 42: _t->copyBufferToTexture((*reinterpret_cast<std::add_pointer_t<GLint>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<GLenum>>(_a[2]))); break;
        case 43: _t->copyBufferToTexture((*reinterpret_cast<std::add_pointer_t<GLint>>(_a[1]))); break;
        case 44: _t->setAnimationPeriod((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 45: _t->startAnimation(); break;
        case 46: _t->stopAnimation(); break;
        case 47: _t->animate(); break;
        case 48: _t->toggleAnimation(); break;
        case 49: _t->help(); break;
        case 50: _t->aboutQGLViewer(); break;
        case 51: _t->select((*reinterpret_cast<std::add_pointer_t<const QMouseEvent*>>(_a[1]))); break;
        case 52: _t->select((*reinterpret_cast<std::add_pointer_t<QPoint>>(_a[1]))); break;
        case 53: _t->setSelectBufferSize((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 54: _t->setSelectRegionWidth((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 55: _t->setSelectRegionHeight((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 56: _t->setSelectedName((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 57: _t->setShortcut((*reinterpret_cast<std::add_pointer_t<qglviewer::KeyboardAction>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QKeyCombination>>(_a[2]))); break;
        case 58: _t->setShortcut((*reinterpret_cast<std::add_pointer_t<qglviewer::KeyboardAction>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::Modifier>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<::Qt::Key>>(_a[3]))); break;
        case 59: _t->setKeyDescription((*reinterpret_cast<std::add_pointer_t<QKeyCombination>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 60: _t->setKeyDescription((*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifier>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::Key>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3]))); break;
        case 61: _t->setKeyDescription((*reinterpret_cast<std::add_pointer_t<::Qt::Modifier>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::Key>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3]))); break;
        case 62: _t->clearShortcuts(); break;
        case 63: _t->setPathKey((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<uint>>(_a[2]))); break;
        case 64: _t->setPathKey((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 65: _t->setPlayPathKeyboardModifiers((*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[1]))); break;
        case 66: _t->setAddKeyFrameKeyboardModifiers((*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[1]))); break;
        case 67: _t->setMouseBinding((*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButton>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<qglviewer::MouseHandler>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<qglviewer::MouseAction>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[5]))); break;
        case 68: _t->setMouseBinding((*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButton>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<qglviewer::MouseHandler>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<qglviewer::MouseAction>>(_a[4]))); break;
        case 69: _t->setMouseBinding((*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButton>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<qglviewer::ClickAction>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButtons>>(_a[5]))); break;
        case 70: _t->setMouseBinding((*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButton>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<qglviewer::ClickAction>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[4]))); break;
        case 71: _t->setMouseBinding((*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButton>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<qglviewer::ClickAction>>(_a[3]))); break;
        case 72: _t->setWheelBinding((*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<qglviewer::MouseHandler>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<qglviewer::MouseAction>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[4]))); break;
        case 73: _t->setWheelBinding((*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<qglviewer::MouseHandler>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<qglviewer::MouseAction>>(_a[3]))); break;
        case 74: _t->setMouseBindingDescription((*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButton>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButtons>>(_a[5]))); break;
        case 75: _t->setMouseBindingDescription((*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButton>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[4]))); break;
        case 76: _t->setMouseBindingDescription((*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButton>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3]))); break;
        case 77: _t->setMouseBinding((*reinterpret_cast<std::add_pointer_t<::Qt::Key>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButton>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<qglviewer::MouseHandler>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<qglviewer::MouseAction>>(_a[5])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[6]))); break;
        case 78: _t->setMouseBinding((*reinterpret_cast<std::add_pointer_t<::Qt::Key>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButton>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<qglviewer::MouseHandler>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<qglviewer::MouseAction>>(_a[5]))); break;
        case 79: _t->setMouseBinding((*reinterpret_cast<std::add_pointer_t<::Qt::Key>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButton>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<qglviewer::ClickAction>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[5])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButtons>>(_a[6]))); break;
        case 80: _t->setMouseBinding((*reinterpret_cast<std::add_pointer_t<::Qt::Key>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButton>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<qglviewer::ClickAction>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[5]))); break;
        case 81: _t->setMouseBinding((*reinterpret_cast<std::add_pointer_t<::Qt::Key>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButton>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<qglviewer::ClickAction>>(_a[4]))); break;
        case 82: _t->setWheelBinding((*reinterpret_cast<std::add_pointer_t<::Qt::Key>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<qglviewer::MouseHandler>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<qglviewer::MouseAction>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[5]))); break;
        case 83: _t->setWheelBinding((*reinterpret_cast<std::add_pointer_t<::Qt::Key>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<qglviewer::MouseHandler>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<qglviewer::MouseAction>>(_a[4]))); break;
        case 84: _t->setMouseBindingDescription((*reinterpret_cast<std::add_pointer_t<::Qt::Key>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButton>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[5])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButtons>>(_a[6]))); break;
        case 85: _t->setMouseBindingDescription((*reinterpret_cast<std::add_pointer_t<::Qt::Key>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButton>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[5]))); break;
        case 86: _t->setMouseBindingDescription((*reinterpret_cast<std::add_pointer_t<::Qt::Key>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<::Qt::KeyboardModifiers>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<::Qt::MouseButton>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4]))); break;
        case 87: _t->clearMouseBindings(); break;
        case 88: _t->resetVisualHints(); break;
        case 89: _t->delayedFullScreen(); break;
        case 90: _t->hideMessage(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (QGLViewer::*)()>(_a, &QGLViewer::viewerInitialized, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (QGLViewer::*)()>(_a, &QGLViewer::drawNeeded, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (QGLViewer::*)(bool )>(_a, &QGLViewer::drawFinished, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (QGLViewer::*)()>(_a, &QGLViewer::animateNeeded, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (QGLViewer::*)()>(_a, &QGLViewer::helpRequired, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (QGLViewer::*)(bool )>(_a, &QGLViewer::axisIsDrawnChanged, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (QGLViewer::*)(bool )>(_a, &QGLViewer::gridIsDrawnChanged, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (QGLViewer::*)(bool )>(_a, &QGLViewer::FPSIsDisplayedChanged, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (QGLViewer::*)(bool )>(_a, &QGLViewer::textIsEnabledChanged, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (QGLViewer::*)(bool )>(_a, &QGLViewer::cameraIsEditedChanged, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (QGLViewer::*)(const QMouseEvent * )>(_a, &QGLViewer::pointSelected, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (QGLViewer::*)(qglviewer::MouseGrabber * )>(_a, &QGLViewer::mouseGrabberChanged, 11))
            return;
        if (QtMocHelpers::indexOfMethod<void (QGLViewer::*)()>(_a, &QGLViewer::contextIsDestroyed, 12))
            return;
        if (QtMocHelpers::indexOfMethod<void (QGLViewer::*)()>(_a, &QGLViewer::needNewContext, 13))
            return;
    }
}

const QMetaObject *CGAL::QGLViewer::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CGAL::QGLViewer::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN4CGAL9QGLViewerE_t>.strings))
        return static_cast<void*>(this);
    if (!strcmp(_clname, "QOpenGLFunctions"))
        return static_cast< QOpenGLFunctions*>(this);
    return QOpenGLWidget::qt_metacast(_clname);
}

int CGAL::QGLViewer::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QOpenGLWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 91)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 91;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 91)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 91;
    }
    return _id;
}

// SIGNAL 0
void CGAL::QGLViewer::viewerInitialized()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void CGAL::QGLViewer::drawNeeded()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void CGAL::QGLViewer::drawFinished(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void CGAL::QGLViewer::animateNeeded()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void CGAL::QGLViewer::helpRequired()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void CGAL::QGLViewer::axisIsDrawnChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void CGAL::QGLViewer::gridIsDrawnChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}

// SIGNAL 7
void CGAL::QGLViewer::FPSIsDisplayedChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}

// SIGNAL 8
void CGAL::QGLViewer::textIsEnabledChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 8, nullptr, _t1);
}

// SIGNAL 9
void CGAL::QGLViewer::cameraIsEditedChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 9, nullptr, _t1);
}

// SIGNAL 10
void CGAL::QGLViewer::pointSelected(const QMouseEvent * _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 10, nullptr, _t1);
}

// SIGNAL 11
void CGAL::QGLViewer::mouseGrabberChanged(qglviewer::MouseGrabber * _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 11, nullptr, _t1);
}

// SIGNAL 12
void CGAL::QGLViewer::contextIsDestroyed()
{
    QMetaObject::activate(this, &staticMetaObject, 12, nullptr);
}

// SIGNAL 13
void CGAL::QGLViewer::needNewContext()
{
    QMetaObject::activate(this, &staticMetaObject, 13, nullptr);
}
QT_WARNING_POP
