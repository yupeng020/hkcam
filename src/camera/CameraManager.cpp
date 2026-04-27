/*
 * 文件名称：CameraManager.cpp
 * 文件用途：
 *   1. 实现相机管理器。
 *   2. 当前版本枚举并创建 Mock 相机。
 *   3. 后续在此文件中增加海康、巴斯勒等真实相机的枚举入口。
 *
 * 开发者：moon
 * 邮箱：qust.moon@gmail.com
 * 公司：星晟软件
 */

#include "CameraManager.h"

#ifdef HKCAM_ENABLE_MOCK_CAMERA
#include "camera/mock/MockCamera.h"
#endif

CameraManager::CameraManager()
{
}

QList<CameraInfo> CameraManager::enumerateCameras()
{
    QList<CameraInfo> cameras;

#ifdef HKCAM_ENABLE_MOCK_CAMERA
    /*
     * 当前先添加一台 Mock 相机。
     *
     * 这样即使没有真实相机，也可以测试：
     *   1. 枚举流程；
     *   2. 打开流程；
     *   3. 拍照流程；
     *   4. 图像显示；
     *   5. 图像保存。
     */
    CameraInfo mockInfo;
    mockInfo.id = "mock-camera-001";
    mockInfo.displayName = "Mock 虚拟相机 001";
    mockInfo.brand = CameraBrand::Mock;
    mockInfo.serialNumber = "MOCK-001";
    mockInfo.ipAddress = "127.0.0.1";
    mockInfo.userDefinedName = "开发测试相机";
    cameras.append(mockInfo);
#endif

    /*
     * 海康相机枚举预留位置：
     *
     * 后续接入 MVS SDK 时，可以在这里调用：
     *   MV_CC_EnumDevices(...)
     *
     * 然后把海康 SDK 的设备信息转换成 CameraInfo。
     */

    /*
     * Basler 相机枚举预留位置：
     *
     * 后续接入 pylon SDK 时，可以在这里调用：
     *   Pylon::CTlFactory::GetInstance().EnumerateDevices(...)
     *
     * 然后把 Basler 的设备信息转换成 CameraInfo。
     */

    return cameras;
}

std::unique_ptr<ICamera> CameraManager::createCamera(const CameraInfo &info)
{
#ifdef HKCAM_ENABLE_MOCK_CAMERA
    if (info.brand == CameraBrand::Mock) {
        return std::unique_ptr<ICamera>(new MockCamera(info));
    }
#endif

    /*
     * 后续扩展示例：
     *
     * if (info.brand == CameraBrand::Hikvision) {
     *     return std::unique_ptr<ICamera>(new HikCamera(info));
     * }
     *
     * if (info.brand == CameraBrand::Basler) {
     *     return std::unique_ptr<ICamera>(new BaslerCamera(info));
     * }
     */

    return nullptr;
}
