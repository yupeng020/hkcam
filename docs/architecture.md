# hkcam 架构设计说明

## 1. 当前架构

当前版本已经切换为真实海康工业相机版本。

```text
MainWindow
    ↓
CameraManager
    ↓
ICamera
    ↓
HikCamera
    ↓
海康 MVS SDK
```

## 2. 为什么不在 MainWindow 中直接调用海康 SDK

不推荐：

```cpp
MV_CC_EnumDevices(...);
MV_CC_OpenDevice(...);
MV_CC_GetOneFrameTimeout(...);
```

直接写在 `MainWindow` 中。

原因：

1. 界面层和 SDK 强耦合；
2. 后续接入 Basler 时会大改界面；
3. 单元测试困难；
4. 错误处理分散；
5. 后续支持多相机时管理混乱。

当前推荐：

```text
MainWindow 只负责界面
CameraManager 负责相机管理
HikCamera 负责海康 SDK 调用
ICamera 作为统一接口
```

## 3. CameraInfo 中 nativeDeviceInfo 的作用

海康 SDK 打开相机时需要 `MV_CC_DEVICE_INFO`。

但是 `CameraTypes.h` 不应该直接包含 `MvCameraControl.h`，否则所有上层文件都会被迫依赖海康 SDK。

因此当前做法是：

```text
HikCamera::enumerateDevices
    ↓
MV_CC_DEVICE_INFO
    ↓
拷贝为 QByteArray
    ↓
CameraInfo::nativeDeviceInfo
    ↓
HikCamera::open 时再还原
```

这样可以保持上层接口干净。

## 4. 当前采集模式

当前采用软件触发单帧采集：

```text
open()
    ↓
TriggerMode = On
TriggerSource = Software
StartGrabbing
    ↓
captureOne()
    ↓
TriggerSoftware
GetOneFrameTimeout
    ↓
QImage
```

## 5. 后续连续采集设计

后续如果做连续采集，不建议在 UI 线程中循环取图。

推荐增加：

```text
GrabThread
    ↓
HikCamera::startContinuousGrabbing()
    ↓
frameReady(CameraFrame)
    ↓
MainWindow
```

## 6. 多品牌扩展

后续接入 Basler 时，新增：

```text
src/camera/basler/BaslerCamera.h
src/camera/basler/BaslerCamera.cpp
config/basler_pylon.pri
```

并让 `BaslerCamera` 实现 `ICamera`。
