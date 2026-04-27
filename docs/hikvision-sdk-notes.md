# 海康 MVS SDK 接入说明

## 1. 当前状态

当前工程已经接入海康 MVS SDK，并实现真实相机单帧拍照流程。

当前使用的 SDK 关键接口包括：

```text
MV_CC_EnumDevices
MV_CC_CreateHandle
MV_CC_OpenDevice
MV_CC_GetOptimalPacketSize
MV_CC_SetIntValue
MV_CC_GetIntValue
MV_CC_SetEnumValue
MV_CC_SetCommandValue
MV_CC_StartGrabbing
MV_CC_GetOneFrameTimeout
MV_CC_ConvertPixelType
MV_CC_StopGrabbing
MV_CC_CloseDevice
MV_CC_DestroyHandle
```

## 2. 编译配置

海康 SDK 配置集中在：

```text
config/hikvision_mvs.pri
```

如果自动识别失败，请设置：

```bash
export MVS_ROOT=/Applications/MVS
```

或者：

```bash
export MVS_ROOT=/opt/MVS
```

## 3. 当前采集流程

```text
枚举设备
    ↓
创建句柄
    ↓
打开设备
    ↓
GigE 相机设置最佳包大小
    ↓
读取 PayloadSize
    ↓
设置 TriggerMode = On
    ↓
设置 TriggerSource = Software
    ↓
StartGrabbing
    ↓
点击拍照
    ↓
TriggerSoftware
    ↓
GetOneFrameTimeout
    ↓
转换为 QImage
    ↓
显示和保存
```

## 4. 为什么使用软件触发

当前程序是拍照测试程序，不是连续采集程序。

使用软件触发的好处：

1. 每点一次按钮获取一张图；
2. 逻辑清晰；
3. 接近实际检测设备中的“PLC 或软件触发一次，拍一张图”的模式；
4. 后续容易扩展到外触发。

## 5. 图像格式转换

当前支持：

1. `PixelType_Gvsp_Mono8`：直接转 `QImage::Format_Grayscale8`；
2. `PixelType_Gvsp_RGB8_Packed`：直接转 `QImage::Format_RGB888`；
3. `PixelType_Gvsp_BGR8_Packed`：Qt 5.15 支持 `QImage::Format_BGR888`；
4. 其他格式：调用 `MV_CC_ConvertPixelType` 转为 `PixelType_Gvsp_RGB8_Packed`。

## 6. 调试建议

### 6.1 先用 MVS 客户端确认相机

程序调试前，先打开海康 MVS 客户端确认：

1. 是否能发现相机；
2. 是否能打开相机；
3. 是否能软触发拍照；
4. 当前相机是 GigE 还是 USB3；
5. 当前输出像素格式是什么。

### 6.2 GigE 相机检查项

1. 电脑网卡 IP 和相机 IP 是否同网段；
2. 是否有多个网卡干扰；
3. 是否需要关闭 Wi-Fi 后测试；
4. 网线是否为千兆网线；
5. 交换机是否为千兆交换机；
6. macOS 防火墙是否影响发现。

### 6.3 USB3 相机检查项

1. 是否插在 USB3 接口；
2. 线缆是否过长；
3. 是否通过 Hub 连接；
4. 供电是否稳定；
5. MVS 客户端是否已经占用相机。

## 7. 后续建议

1. 增加相机参数设置面板；
2. 支持曝光、增益、帧率设置；
3. 支持软触发、外触发、连续采集切换；
4. 增加采集线程；
5. 增加图像队列；
6. 增加日志文件；
7. 增加相机参数配置文件。
