# Basler 相机驱动目录

本目录用于后续存放 Basler pylon SDK 驱动封装。

计划文件：

```text
BaslerCamera.h
BaslerCamera.cpp
BaslerError.h
BaslerError.cpp
```

要求：

1. `BaslerCamera` 必须实现 `ICamera` 接口；
2. 不允许在 MainWindow 中直接调用 pylon SDK；
3. 与海康驱动保持同样的上层接口；
4. 便于后续多品牌相机统一管理。
