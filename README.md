# hkcam

`hkcam` 是星晟软件用于工业相机采集测试的 Qt 桌面程序。

当前目标是在 **macOS 12.7.6 + Qt 5.15.2** 环境下，从零开发一个可以调用 **海康工业相机 SDK** 拍照的软件。后续需要支持 **巴斯勒 Basler** 等其他品牌工业相机，因此项目从第一版开始采用：

```text
Qt 界面层
    ↓
CameraManager 相机管理层
    ↓
ICamera 统一相机接口
    ↓
HikCamera / BaslerCamera / MockCamera 品牌驱动层
```

这种设计可以避免把海康 SDK 直接写死到主窗口里，后续扩展其他品牌相机会轻松很多。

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
| 当前版本 | 初始工程骨架 |
| 当前可运行功能 | Mock 相机枚举、打开、拍照、显示、保存 |

---

## 2. 当前功能

第一版工程暂时不直接依赖海康 SDK，而是先使用 Mock 相机跑通主流程：

1. 程序启动；
2. 枚举 Mock 相机；
3. 打开 Mock 相机；
4. 点击“拍照”；
5. 生成一张测试图；
6. 在界面中显示图像；
7. 保存图像到本地。

这样做的原因是：即使当前电脑没有连接真实相机，也没有安装海康 MVS SDK，仍然可以先完成界面和架构开发。

---

## 3. 目录结构

```text
hkcam/
├── hkcam.pro
├── README.md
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
    │   │   └── README.md
    │   └── mock/
    │       ├── MockCamera.cpp
    │       └── MockCamera.h
    ├── ui/
    │   ├── MainWindow.cpp
    │   └── MainWindow.h
    └── utils/
```

---

## 4. 编译方式

### 4.1 Qt Creator 编译

1. 打开 Qt Creator；
2. 选择 `Open Project`；
3. 打开 `hkcam.pro`；
4. Kit 选择 Qt 5.15.2；
5. 点击构建和运行。

### 4.2 命令行编译

如果 qmake 已经加入 PATH：

```bash
qmake hkcam.pro
make -j4
```

如果没有加入 PATH，可以先查找 qmake：

```bash
find /Applications/Qt/5.15.2 -name qmake
```

然后使用实际 qmake 路径：

```bash
/Applications/Qt/5.15.2/clang_64/bin/qmake hkcam.pro
make -j4
```

---

## 5. 后续开发计划

### 阶段一：Mock 相机流程跑通

- [x] 创建 Qt Widgets 工程；
- [x] 创建主窗口；
- [x] 创建统一相机接口；
- [x] 创建相机管理器；
- [x] 创建 Mock 相机；
- [x] 实现拍照显示；
- [x] 实现图像保存。

### 阶段二：接入海康 MVS SDK

- [ ] 配置海康 SDK include 路径；
- [ ] 配置海康 SDK lib 路径；
- [ ] 实现海康相机枚举；
- [ ] 实现海康相机打开；
- [ ] 实现海康相机软触发；
- [ ] 实现海康图像格式转换；
- [ ] 实现海康图像采集错误码转换；
- [ ] 支持真实相机拍照保存。

### 阶段三：扩展 Basler

- [ ] 创建 BaslerCamera；
- [ ] 接入 pylon SDK；
- [ ] 实现 Basler 相机枚举；
- [ ] 实现 Basler 软触发拍照；
- [ ] 与现有 ICamera 接口对齐。

---

## 6. Git 推送参考

如果你把本压缩包解压到本地，可以执行：

```bash
cd hkcam
git init
git branch -M main
git remote add origin git@github.com:yupeng020/hkcam.git
git add .
git commit -m "初始化 Qt 工业相机采集工程骨架"
git push -u origin main
```

如果仓库已经初始化过：

```bash
git add .
git commit -m "初始化 Qt 工业相机采集工程骨架"
git push
```

---

## 7. 设计原则

1. 主窗口不直接调用具体相机 SDK；
2. 所有相机品牌都通过 `ICamera` 接口暴露统一能力；
3. SDK 路径集中配置，不散落在业务代码中；
4. UI 线程不做长时间阻塞操作；
5. 后续连续采集必须考虑采集线程；
6. 所有文件开头保留中文说明注释，方便公司内部维护。

---

## 8. 版权说明

本项目由星晟软件内部开发维护。

开发者：moon  
邮箱：qust.moon@gmail.com
