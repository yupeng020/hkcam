/*
 * 文件名称：CameraManager.cpp
 * 文件用途：
 *   1. 实现相机管理器。
 *   2. 当前版本枚举并创建真实海康工业相机。
 *   3. 后续在此文件中增加 Basler 等其他品牌相机的枚举入口。
 *
 * 开发者：moon
 * 邮箱：qust.moon@gmail.com
 * 公司：星晟软件
 */

#include "CameraManager.h"

#ifdef HKCAM_ENABLE_HIKVISION_CAMERA
#include "camera/hikvision/HikCamera.h"
#endif

CameraManager::CameraManager()
{
}

QList<CameraInfo> CameraManager::enumerateCameras()
{
    QList<CameraInfo> cameras;

#ifdef HKCAM_ENABLE_HIKVISION_CAMERA
    /*
     * 枚举海康工业相机。
     *
     * 这里不直接写 MV_CC_EnumDevices，而是交给 HikCamera::enumerateDevices。
     * 这样 CameraManager 只负责“管理”，具体 SDK 细节放在品牌驱动里。
     */
    QString hikError;
    const QList<CameraInfo> hikCameras = HikCamera::enumerateDevices(&hikError);
    cameras.append(hikCameras);
#endif

    /*
     * Basler 相机枚举预留位置：
     *
     * 后续可以添加：
     *
     * #ifdef HKCAM_ENABLE_BASLER_CAMERA
     *     cameras.append(BaslerCamera::enumerateDevices(...));
     * #endif
     */

    return cameras;
}

std::unique_ptr<ICamera> CameraManager::createCamera(const CameraInfo &info)
{
#ifdef HKCAM_ENABLE_HIKVISION_CAMERA
    if (info.brand == CameraBrand::Hikvision) {
        return std::unique_ptr<ICamera>(new HikCamera(info));
    }
#endif

    /*
     * 后续扩展示例：
     *
     * if (info.brand == CameraBrand::Basler) {
     *     return std::unique_ptr<ICamera>(new BaslerCamera(info));
     * }
     */

    return nullptr;
}
