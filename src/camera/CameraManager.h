/*
 * 文件名称：CameraManager.h
 * 文件用途：
 *   1. 定义相机管理器类。
 *   2. 负责统一枚举相机、创建相机对象。
 *   3. 屏蔽不同品牌相机 SDK 的差异。
 *
 * 开发者：moon
 * 邮箱：qust.moon@gmail.com
 * 公司：星晟软件
 */

#ifndef CAMERAMANAGER_H
#define CAMERAMANAGER_H

#include <QList>
#include <memory>
#include "CameraTypes.h"
#include "ICamera.h"

/*
 * CameraManager：
 *   相机管理器。
 *
 * 当前职责：
 *   1. 枚举 Mock 相机；
 *   2. 根据 CameraInfo 创建 ICamera 实例。
 *
 * 后续职责：
 *   1. 枚举海康相机；
 *   2. 枚举 Basler 相机；
 *   3. 按品牌创建对应驱动对象；
 *   4. 管理多个相机实例。
 */
class CameraManager
{
public:
    CameraManager();

    /*
     * enumerateCameras：
     *   枚举当前系统可用相机。
     *
     * 返回：
     *   相机信息列表。
     */
    QList<CameraInfo> enumerateCameras();

    /*
     * createCamera：
     *   根据相机信息创建相机驱动对象。
     *
     * 参数：
     *   info:
     *     enumerateCameras 返回的某一个相机信息。
     *
     * 返回：
     *   成功返回 ICamera 智能指针；
     *   失败返回空指针。
     */
    std::unique_ptr<ICamera> createCamera(const CameraInfo &info);
};

#endif // CAMERAMANAGER_H
