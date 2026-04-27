# v2 更新说明：切换为海康真实相机采集版本

## 1. 本次核心变化

上一版是 Mock 虚拟相机版本，本次切换为真实海康相机版本。

本次主要变化：

1. `hkcam.pro` 不再默认编译 MockCamera；
2. 新增 `config/hikvision_mvs.pri`；
3. 新增 `HikCamera.h/.cpp`；
4. 新增 `HikvisionError.h/.cpp`；
5. `CameraManager` 改为枚举海康真实相机；
6. `CameraTypes::CameraInfo` 增加 `nativeDeviceInfo`；
7. `MainWindow` 日志和提示更新为真实相机版本；
8. README 和开发文档更新。

## 2. 编译前必须确认

请先确认本机可以找到：

```bash
find /Applications /opt -name MvCameraControl.h 2>/dev/null
find /Applications /opt -name "libMvCameraControl*" 2>/dev/null
```

如果找不到，需要先安装海康 MVS SDK。

## 3. 推荐首次编译命令

```bash
cd hkcam
export MVS_ROOT=/Applications/MVS
/Applications/Qt/5.15.2/clang_64/bin/qmake hkcam.pro
make -j4
```

如果你的 MVS SDK 在 `/opt/MVS`：

```bash
export MVS_ROOT=/opt/MVS
```

## 4. 首次运行检查

运行后按顺序检查：

1. 日志是否显示发现相机；
2. 点击打开相机是否成功；
3. 点击拍照是否成功；
4. 图像是否正常显示；
5. 保存图像是否成功。

如果失败，把编译输出或程序日志发回来，继续按错误逐项修正。
