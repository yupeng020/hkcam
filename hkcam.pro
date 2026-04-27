# ============================================================
# 文件名称：hkcam.pro
# 文件用途：
#   1. Qt 5.15.2 工业相机采集程序的 qmake 工程文件。
#   2. 当前版本切换为真实海康工业相机版本，不再默认编译 Mock 相机。
#   3. 通过 config/hikvision_mvs.pri 统一配置海康 MVS SDK 的头文件和动态库路径。
#   4. 后续接入 Basler pylon SDK 时，也建议单独建立 config/basler_pylon.pri。
#
# 开发者：moon
# 邮箱：qust.moon@gmail.com
# 公司：星晟软件
# 开发环境：
#   macOS 12.7.6
#   Qt 5.15.2
# ============================================================

QT += core gui widgets

CONFIG += c++17
CONFIG += warn_on

TARGET = hkcam
TEMPLATE = app

# ------------------------------------------------------------
# 当前版本启用真实海康相机。
#
# 注意：
#   1. 本版本不再默认启用 HKCAM_ENABLE_MOCK_CAMERA。
#   2. 编译前需要安装海康 MVS SDK。
#   3. 如果 SDK 路径不是默认路径，请设置环境变量 MVS_ROOT。
#
# 示例：
#   export MVS_ROOT=/Applications/MVS
#   或
#   export MVS_ROOT=/opt/MVS
# ------------------------------------------------------------
DEFINES += HKCAM_ENABLE_HIKVISION_CAMERA

INCLUDEPATH += $$PWD/src
INCLUDEPATH += $$PWD/src/camera
INCLUDEPATH += $$PWD/src/camera/hikvision
INCLUDEPATH += $$PWD/src/ui
INCLUDEPATH += $$PWD/src/utils

# 海康 MVS SDK 配置
include($$PWD/config/hikvision_mvs.pri)

SOURCES += \
    src/main.cpp \
    src/ui/MainWindow.cpp \
    src/camera/CameraManager.cpp \
    src/camera/hikvision/HikCamera.cpp \
    src/camera/hikvision/HikvisionError.cpp

HEADERS += \
    src/ui/MainWindow.h \
    src/camera/CameraTypes.h \
    src/camera/ICamera.h \
    src/camera/CameraManager.h \
    src/camera/hikvision/HikCamera.h \
    src/camera/hikvision/HikvisionError.h

# ------------------------------------------------------------
# Mock 相机说明：
#
# 之前的 MockCamera 文件仍保留在 src/camera/mock 下，
# 但当前版本不加入 SOURCES/HEADERS，也不定义 HKCAM_ENABLE_MOCK_CAMERA。
# 这样可以确保程序真正走海康 SDK，而不是虚拟图像。
# ------------------------------------------------------------

# ------------------------------------------------------------
# Basler pylon SDK 接入预留：
#
# 后续可以建立：
#   config/basler_pylon.pri
#
# 然后增加：
#   DEFINES += HKCAM_ENABLE_BASLER_CAMERA
#   include($$PWD/config/basler_pylon.pri)
#   SOURCES += src/camera/basler/BaslerCamera.cpp
#   HEADERS += src/camera/basler/BaslerCamera.h
# ------------------------------------------------------------
