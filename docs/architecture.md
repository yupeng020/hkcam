# hkcam 架构设计说明

## 1. 为什么需要相机抽象层

工业视觉项目中，相机品牌经常变化。一个项目可能用海康，另一个项目可能用巴斯勒，也可能用大恒、迈德威视、映美精等品牌。

如果直接在主窗口中调用具体 SDK，例如直接在 `MainWindow` 中调用海康的：

```cpp
MV_CC_EnumDevices(...);
MV_CC_OpenDevice(...);
MV_CC_GetOneFrameTimeout(...);
```

那么后续接入巴斯勒时，主窗口代码会大量修改，风险很高。

因此本项目采用：

```text
MainWindow
    ↓
CameraManager
    ↓
ICamera
    ↓
MockCamera / HikCamera / BaslerCamera
```

## 2. 各层职责

### 2.1 MainWindow

负责界面交互：

1. 显示相机列表；
2. 打开相机；
3. 关闭相机；
4. 拍照；
5. 显示图像；
6. 保存图像；
7. 输出日志。

MainWindow 不应该直接包含海康 SDK 头文件。

### 2.2 CameraManager

负责统一相机管理：

1. 枚举相机；
2. 把不同 SDK 的设备信息转换成统一的 `CameraInfo`；
3. 根据 `CameraInfo` 创建对应的相机对象。

### 2.3 ICamera

所有相机驱动的统一接口。

目前接口包括：

1. `open`
2. `close`
3. `isOpen`
4. `captureOne`
5. `info`
6. `brand`

### 2.4 MockCamera

虚拟相机，用于没有真实相机时开发。

### 2.5 HikCamera

后续海康相机驱动类。

### 2.6 BaslerCamera

后续巴斯勒相机驱动类。

## 3. 后续连续采集设计

第一版只做单帧拍照。

后续如果要做连续采集，建议增加采集线程：

```text
CameraGrabThread
    ↓
ICamera::startGrabbing()
    ↓
frameReady(CameraFrame)
    ↓
MainWindow 显示
```

不要在 UI 线程中执行长期阻塞的采集循环。
