# hkcam

`hkcam` 是星晟软件用于工业相机采集测试的 Qt 桌面程序。

当前版本已经从 Mock 虚拟相机切换为 **海康工业相机真实采集版本**。程序运行后会调用海康 MVS SDK 枚举相机、打开相机、配置软件触发、执行单帧拍照、显示图像并支持保存图像。

---

## 1. 项目信息

| 项目 | 内容 |
| --- | --- |
| 项目名称 | hkcam |
| 公司 | 星晟软件 |
| 开发者 | moon |
| 邮箱 | qust.moon@gmail.com |
| 系统 | macOS 12.7.6 |
| 框架 | Qt 5.15.2 |
| 构建方式 | qmake |
| 当前版本 | 海康真实相机采集版 |
| 当前功能 | 海康相机枚举、打开、软触发拍照、显示、保存 |
| 后续扩展 | Basler pylon SDK、大恒、迈德威视等相机品牌 |

---

## 2. 当前架构

```text
Qt Widgets 界面层 MainWindow
    ↓
CameraManager 相机管理层
    ↓
ICamera 统一相机接口
    ↓
HikCamera 海康相机驱动
```

虽然当前版本只启用海康相机，但仍然保留统一接口设计。后续接入巴斯勒时，不需要推翻主界面和业务层。

---

## 3. 当前功能

1. 启动 Qt Widgets 程序；
2. 调用海康 MVS SDK 枚举 GigE / USB3 工业相机；
3. 显示相机型号、序列号、IP、用户自定义名称；
4. 打开选中的海康相机；
5. 自动配置软件触发模式；
6. 点击“拍照”执行一次 `TriggerSoftware`；
7. 使用 `MV_CC_GetOneFrameTimeout` 获取一帧图像；
8. 支持 Mono8、RGB8、BGR8 直接显示；
9. 对 Bayer 等其他格式尝试调用 `MV_CC_ConvertPixelType` 转为 RGB8；
10. 支持保存 PNG / JPG / BMP 图像；
11. 日志窗口显示关键操作和错误信息。

---

## 4. 目录结构

```text
hkcam/
├── hkcam.pro
├── README.md
├── config/
│   └── hikvision_mvs.pri
├── docs/
│   ├── architecture.md
│   ├── development-guide.md
│   └── hikvision-sdk-notes.md
├── resources/
└── src/
    ├── main.cpp
    ├── camera/
    │   ├── CameraManager.cpp
    │   ├── CameraManager.h
    │   ├── CameraTypes.h
    │   ├── ICamera.h
    │   ├── basler/
    │   │   └── README.md
    │   ├── hikvision/
    │   │   ├── HikCamera.cpp
    │   │   ├── HikCamera.h
    │   │   ├── HikvisionError.cpp
    │   │   ├── HikvisionError.h
    │   │   └── README.md
    │   └── mock/
    │       ├── MockCamera.cpp
    │       └── MockCamera.h
    ├── ui/
    │   ├── MainWindow.cpp
    │   └── MainWindow.h
    └── utils/
```

说明：

- `mock` 目录保留源码，但当前版本不编译；
- 当前 `hkcam.pro` 只启用 `HKCAM_ENABLE_HIKVISION_CAMERA`；
- 海康 SDK 路径统一写在 `config/hikvision_mvs.pri`。

---

## 5. 编译前准备

### 5.1 安装海康 MVS SDK

你需要先确认本机已经安装海康 MVS SDK，并且 MVS 客户端可以正常发现相机。

如果 MVS 客户端都发现不了相机，本程序也大概率枚举不到。

### 5.2 确认 SDK 路径

本项目会自动尝试识别：

```text
/Applications/MVS/Development/Includes/MvCameraControl.h
/opt/MVS/include/MvCameraControl.h
```

如果你的 SDK 不在这些路径，需要设置环境变量：

```bash
export MVS_ROOT=/Applications/MVS
```

或者：

```bash
export MVS_ROOT=/opt/MVS
```

然后重新运行 qmake。

---

## 6. 编译方式

### 6.1 Qt Creator 编译

1. 打开 Qt Creator；
2. 选择 `Open Project`；
3. 打开 `hkcam.pro`；
4. Kit 选择 Qt 5.15.2；
5. 确认构建环境能找到 `MVS_ROOT`；
6. 点击构建和运行。

### 6.2 命令行编译

```bash
cd hkcam
export MVS_ROOT=/Applications/MVS
/Applications/Qt/5.15.2/clang_64/bin/qmake hkcam.pro
make -j4
```

如果你的 Qt qmake 不在这个路径，先查找：

```bash
find /Applications/Qt/5.15.2 -name qmake
```

---

## 7. 常见问题

### 7.1 编译提示找不到 MvCameraControl.h

说明 SDK 头文件路径没有配置正确。

检查：

```bash
find /Applications /opt -name MvCameraControl.h 2>/dev/null
```

找到后设置：

```bash
export MVS_ROOT=你的MVS根目录
```

### 7.2 编译提示找不到 libMvCameraControl

说明 SDK 库路径没有配置正确。

检查：

```bash
find /Applications /opt -name "libMvCameraControl*" 2>/dev/null
```

如果库文件目录不在默认识别范围，需要修改 `config/hikvision_mvs.pri`。

### 7.3 程序启动后枚举不到相机

优先检查：

1. MVS 客户端能否发现相机；
2. 相机是否被其他程序占用；
3. USB3 相机是否连接到 USB3 接口；
4. GigE 相机 IP 是否和电脑网卡同网段；
5. macOS 防火墙是否影响网络发现；
6. 是否有多个网卡导致 GigE 枚举异常。

### 7.4 打开相机失败，提示访问被拒绝

通常表示相机正在被 MVS 客户端或其他程序占用。

关闭其他程序后重新运行。

### 7.5 拍照超时

检查：

1. 相机是否支持软件触发；
2. 曝光时间是否过长；
3. 触发模式是否被相机参数锁定；
4. GigE 网络是否稳定；
5. 是否有防火墙或权限问题。

---

## 8. 后续开发计划

### 阶段一：海康真实相机单帧拍照

- [x] 引入海康 MVS SDK 配置；
- [x] 实现海康相机枚举；
- [x] 实现海康相机打开；
- [x] 实现海康相机软件触发；
- [x] 实现单帧取图；
- [x] 实现 Mono8 / RGB8 / BGR8 / Bayer 转换；
- [x] 实现图像显示；
- [x] 实现图像保存。

### 阶段二：增强采集能力

- [ ] 增加曝光时间设置；
- [ ] 增加增益设置；
- [ ] 增加触发模式选择：软触发 / 外触发 / 连续采集；
- [ ] 增加 1:1 显示、缩放、拖拽；
- [ ] 增加采集线程，避免 UI 卡顿；
- [ ] 增加相机参数保存和恢复。

### 阶段三：扩展 Basler

- [ ] 创建 BaslerCamera；
- [ ] 接入 pylon SDK；
- [ ] 实现 Basler 相机枚举；
- [ ] 实现 Basler 软触发拍照；
- [ ] 与现有 ICamera 接口对齐。

---

## 9. 版权说明

本项目由星晟软件内部开发维护。

开发者：moon  
邮箱：qust.moon@gmail.com
