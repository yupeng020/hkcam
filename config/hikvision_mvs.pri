# ============================================================
# 文件名称：hikvision_mvs.pri
# 文件用途：
#   1. 统一管理海康 MVS SDK 的 include 和 lib 路径。
#   2. 避免在 C++ 代码里硬编码 SDK 路径。
#   3. 支持通过环境变量 MVS_ROOT 指定 SDK 安装目录。
#
# 开发者：moon
# 邮箱：qust.moon@gmail.com
# 公司：星晟软件
#
# 使用说明：
#   如果自动路径识别失败，请在终端中设置：
#
#   export MVS_ROOT=/Applications/MVS
#
#   或：
#
#   export MVS_ROOT=/opt/MVS
#
#   然后重新运行 qmake。
# ============================================================

MVS_ROOT = $$getenv(MVS_ROOT)

# ------------------------------------------------------------
# 自动识别常见安装路径。
#
# 海康不同版本 MVS SDK 在 macOS/Linux 上目录可能不同。
# 常见情况：
#   /Applications/MVS/Development/Includes
#   /Applications/MVS/Development/Libraries
#   /opt/MVS/include
#   /opt/MVS/lib/64
# ------------------------------------------------------------
isEmpty(MVS_ROOT) {
    exists(/Applications/MVS/Development/Includes/MvCameraControl.h) {
        MVS_ROOT = /Applications/MVS
    }
}

isEmpty(MVS_ROOT) {
    exists(/opt/MVS/include/MvCameraControl.h) {
        MVS_ROOT = /opt/MVS
    }
}

isEmpty(MVS_ROOT) {
    warning("没有自动找到海康 MVS SDK。请安装 MVS SDK，或设置环境变量 MVS_ROOT。")
}

# macOS MVS SDK 常见路径
exists($$MVS_ROOT/Development/Includes/MvCameraControl.h) {
    INCLUDEPATH += $$MVS_ROOT/Development/Includes
}

exists($$MVS_ROOT/Development/Libraries) {
    LIBS += -L$$MVS_ROOT/Development/Libraries
}

# Linux / 部分 macOS 包常见路径
exists($$MVS_ROOT/include/MvCameraControl.h) {
    INCLUDEPATH += $$MVS_ROOT/include
}

exists($$MVS_ROOT/lib/64) {
    LIBS += -L$$MVS_ROOT/lib/64
}

exists($$MVS_ROOT/lib) {
    LIBS += -L$$MVS_ROOT/lib
}

# ------------------------------------------------------------
# 链接海康相机控制库。
#
# 常见库名：
#   libMvCameraControl.dylib
#   libMvCameraControl.so
#
# qmake 使用 -lMvCameraControl。
# ------------------------------------------------------------
LIBS += -lMvCameraControl

message("MVS_ROOT = $$MVS_ROOT")
message("Hikvision MVS INCLUDEPATH = $$INCLUDEPATH")
message("Hikvision MVS LIBS = $$LIBS")
