# 海康相机驱动目录

本目录用于后续存放海康 MVS SDK 驱动封装。

计划文件：

```text
HikCamera.h
HikCamera.cpp
HikvisionError.h
HikvisionError.cpp
```

要求：

1. `HikCamera` 必须实现 `ICamera` 接口；
2. 不允许在 MainWindow 中直接调用海康 SDK；
3. 错误码必须转换成中文说明；
4. SDK 路径在 `hkcam.pro` 或单独 `.pri` 文件中配置。
