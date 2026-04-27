# 海康 MVS SDK 接入说明

## 1. 当前状态

当前工程暂未真正链接海康 MVS SDK。

原因是第一阶段先搭建通用框架，确保没有相机和 SDK 也能运行。

## 2. 后续需要确认的信息

接入海康前，需要确认：

1. macOS 12.7.6 上是否已经安装海康 MVS SDK；
2. SDK 头文件路径；
3. SDK 动态库路径；
4. 相机类型：GigE 还是 USB3；
5. 需要软触发还是外触发；
6. 输出图像格式：Mono8、Bayer、RGB 等；
7. 是否需要连续采集。

## 3. 海康 SDK 常用流程

典型流程如下：

```text
MV_CC_EnumDevices
    ↓
MV_CC_CreateHandle
    ↓
MV_CC_OpenDevice
    ↓
MV_CC_SetEnumValue / MV_CC_SetFloatValue / MV_CC_SetIntValue
    ↓
MV_CC_StartGrabbing
    ↓
MV_CC_GetOneFrameTimeout 或回调取图
    ↓
MV_CC_StopGrabbing
    ↓
MV_CC_CloseDevice
    ↓
MV_CC_DestroyHandle
```

## 4. 推荐封装方式

建议创建：

```text
src/camera/hikvision/HikCamera.h
src/camera/hikvision/HikCamera.cpp
src/camera/hikvision/HikvisionError.cpp
src/camera/hikvision/HikvisionError.h
```

其中：

1. `HikCamera` 实现 `ICamera`；
2. `HikvisionError` 专门负责把海康错误码转成中文说明；
3. 不要让 MainWindow 直接 include 海康 SDK 头文件。

## 5. macOS 注意事项

1. 动态库路径可能需要配置 `DYLD_LIBRARY_PATH`；
2. Qt Creator 运行环境和终端运行环境可能不一致；
3. GigE 相机需要确认网卡 IP 与相机 IP 在同一网段；
4. macOS 防火墙可能影响 GigE 发现；
5. 如果枚举不到 GigE 相机，优先检查网络和权限。
