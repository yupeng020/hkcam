# 海康相机驱动目录

本目录存放海康 MVS SDK 驱动封装。

当前文件：

```text
HikCamera.h
HikCamera.cpp
HikvisionError.h
HikvisionError.cpp
```

## 1. HikCamera

职责：

1. 调用 `MV_CC_EnumDevices` 枚举相机；
2. 调用 `MV_CC_CreateHandle` 创建句柄；
3. 调用 `MV_CC_OpenDevice` 打开相机；
4. 配置软件触发；
5. 调用 `MV_CC_StartGrabbing` 开始取流；
6. 点击拍照时调用 `MV_CC_SetCommandValue("TriggerSoftware")`；
7. 调用 `MV_CC_GetOneFrameTimeout` 获取图像；
8. 将图像转换成 `QImage`；
9. 关闭相机并释放句柄。

## 2. HikvisionError

职责：

1. 将海康 SDK 错误码转换成中文说明；
2. 统一生成日志和弹窗错误信息。

## 3. 设计要求

1. 不允许 MainWindow 直接调用海康 SDK；
2. 不允许把 SDK 路径写进 C++ 代码；
3. 所有 SDK 错误必须尽量转换成中文；
4. close 函数必须可以重复安全调用。
