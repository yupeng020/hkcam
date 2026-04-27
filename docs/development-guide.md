# hkcam 开发指南

## 1. 开发环境

| 项目 | 版本 |
| --- | --- |
| 操作系统 | macOS 12.7.6 |
| Qt | Qt 5.15.2 |
| 构建系统 | qmake |
| C++ 标准 | C++17 |
| 当前相机 SDK | 海康 MVS SDK |

## 2. 当前开发阶段

项目已经从 Mock 版本切换为海康真实相机版本。

当前重点不是复杂界面，而是先验证真实相机链路：

```text
SDK 路径正确
    ↓
程序能编译
    ↓
程序能枚举相机
    ↓
程序能打开相机
    ↓
程序能软触发拍照
    ↓
程序能显示图像
    ↓
程序能保存图像
```

## 3. 推荐调试顺序

### 第一步：确认 MVS 客户端正常

先用海康 MVS 客户端确认相机可用。

### 第二步：确认 SDK 路径

执行：

```bash
find /Applications /opt -name MvCameraControl.h 2>/dev/null
find /Applications /opt -name "libMvCameraControl*" 2>/dev/null
```

### 第三步：设置 MVS_ROOT

例如：

```bash
export MVS_ROOT=/Applications/MVS
```

### 第四步：重新运行 qmake

```bash
/Applications/Qt/5.15.2/clang_64/bin/qmake hkcam.pro
make -j4
```

### 第五步：运行程序

打开程序后观察日志：

1. 枚举到几台相机；
2. 打开是否成功；
3. 拍照是否成功；
4. 是否有错误码。

## 4. 代码规范

1. 每个文件开头必须有中文说明；
2. 注释尽量说明设计原因；
3. MainWindow 不直接调用海康 SDK；
4. 海康 SDK 调用集中在 HikCamera；
5. 错误码转换集中在 HikvisionError；
6. SDK 路径集中在 config/hikvision_mvs.pri；
7. 资源释放函数必须可重复安全调用；
8. 后续连续采集必须使用线程，避免阻塞 UI。

## 5. 下一步建议

当前单帧拍照跑通后，建议按顺序增加：

1. 曝光时间设置；
2. 增益设置；
3. 像素格式显示；
4. 触发模式切换；
5. 连续采集线程；
6. 图像缩放和 1:1 显示；
7. 相机参数保存。
