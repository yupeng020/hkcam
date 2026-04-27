# ============================================================
# 文件名称：hkcam.pro
# 文件用途：
#   1. Qt 5.15.2 工业相机采集程序的 qmake 工程文件。
#   2. 当前阶段默认启用 Mock 相机，保证没有真实工业相机和 SDK 时也能编译运行。
#   3. 后续接入海康 MVS SDK、Basler pylon SDK 时，在本文件中统一配置头文件和库路径。
#
# 开发者：moon
# 邮箱：qust.moon@gmail.com
# 公司：星晟软件
# 创建说明：
#   本工程面向 macOS 12.7.6 + Qt 5.15.2。
# ============================================================

QT += core gui widgets

CONFIG += c++17
CONFIG += warn_on

TARGET = hkcam
TEMPLATE = app

# ------------------------------------------------------------
# 宏定义说明：
#   HKCAM_ENABLE_MOCK_CAMERA
#       启用 Mock 相机。Mock 相机不依赖任何工业相机 SDK。
#
#   HKCAM_ENABLE_HIKVISION_CAMERA
#       后续接入海康 MVS SDK 时启用。
#
#   HKCAM_ENABLE_BASLER_CAMERA
#       后续接入 Basler pylon SDK 时启用。
# ------------------------------------------------------------
DEFINES += HKCAM_ENABLE_MOCK_CAMERA

INCLUDEPATH += $$PWD/src
INCLUDEPATH += $$PWD/src/camera
INCLUDEPATH += $$PWD/src/camera/mock
INCLUDEPATH += $$PWD/src/ui
INCLUDEPATH += $$PWD/src/utils

SOURCES += \
    src/main.cpp \
    src/ui/MainWindow.cpp \
    src/camera/CameraManager.cpp \
    src/camera/mock/MockCamera.cpp

HEADERS += \
    src/ui/MainWindow.h \
    src/camera/CameraTypes.h \
    src/camera/ICamera.h \
    src/camera/CameraManager.h \
    src/camera/mock/MockCamera.h

# ------------------------------------------------------------
# 海康 MVS SDK 接入预留：
#
# macOS 下实际路径需要以你本机安装位置为准。
# 后续如果安装了海康 MVS SDK，可以类似这样配置：
#
# DEFINES += HKCAM_ENABLE_HIKVISION_CAMERA
# INCLUDEPATH += /opt/MVS/include
# LIBS += -L/opt/MVS/lib/64 -lMvCameraControl
#
# 注意：
#   1. 不要把 SDK 绝对路径写死到业务代码中。
#   2. 如果不同开发机 SDK 路径不一致，建议通过环境变量或单独 pri 文件管理。
# ------------------------------------------------------------

# ------------------------------------------------------------
# Basler pylon SDK 接入预留：
#
# DEFINES += HKCAM_ENABLE_BASLER_CAMERA
# INCLUDEPATH += /Library/Frameworks/pylon.framework/Headers
# LIBS += -F/Library/Frameworks -framework pylon
# ------------------------------------------------------------
