# hkcam 开发指南

## 1. 开发环境

| 项目 | 版本 |
| --- | --- |
| 操作系统 | macOS 12.7.6 |
| Qt | Qt 5.15.2 |
| 构建系统 | qmake |
| C++ 标准 | C++17 |

## 2. 推荐开发顺序

### 第一步：运行 Mock 版本

先不接真实相机，确认程序可以正常启动和显示 Mock 图像。

### 第二步：接入海康 SDK

在 `hkcam.pro` 中添加海康 SDK include 和 lib 路径。

### 第三步：实现 HikCamera

新增：

```text
src/camera/hikvision/HikCamera.h
src/camera/hikvision/HikCamera.cpp
```

并让 `HikCamera` 实现 `ICamera` 接口。

### 第四步：在 CameraManager 中接入海康枚举

在 `CameraManager::enumerateCameras()` 中调用海康 SDK 枚举接口。

### 第五步：增加图像格式转换

工业相机常见输出格式包括：

1. Mono8；
2. BayerRG8；
3. BayerGB8；
4. RGB8；
5. BGR8。

Qt 显示通常需要转换成 `QImage::Format_Grayscale8` 或 `QImage::Format_RGB888`。

## 3. 代码规范

1. 每个文件开头必须有中文文件说明；
2. 注释尽量写清楚为什么这样设计；
3. 不要把 SDK 调用写到界面层；
4. 不要把 SDK 路径写到 C++ 业务代码里；
5. 错误信息尽量返回中文；
6. 所有资源释放函数必须可以重复安全调用。

## 4. Git 提交建议

每完成一个小功能提交一次：

```bash
git add .
git commit -m "添加 Mock 相机拍照显示功能"
```

不要等大量代码写完后一次性提交。
