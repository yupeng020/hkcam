/*
 * 文件名称：ICamera.h
 * 文件用途：
 *   1. 定义所有工业相机驱动必须实现的统一接口。
 *   2. 让上层界面和业务逻辑不直接依赖海康、巴斯勒等具体 SDK。
 *   3. 为后续扩展多品牌相机提供稳定抽象。
 *
 * 开发者：moon
 * 邮箱：qust.moon@gmail.com
 * 公司：星晟软件
 */

#ifndef ICAMERA_H
#define ICAMERA_H

#include <QString>
#include "CameraTypes.h"

/*
 * ICamera：
 *   工业相机统一接口类。
 *
 * 设计说明：
 *   1. 本接口不继承 QObject，先保持简单。
 *   2. 后续如果要支持连续采集信号，可以再设计 QObject 版接口或回调接口。
 *   3. 所有品牌驱动都必须通过此接口对外暴露能力。
 */
class ICamera
{
public:
    virtual ~ICamera() {}

    /*
     * brand：
     *   返回相机品牌。
     */
    virtual CameraBrand brand() const = 0;

    /*
     * info：
     *   返回当前相机基本信息。
     */
    virtual CameraInfo info() const = 0;

    /*
     * open：
     *   打开相机。
     *
     * 参数：
     *   mode:
     *     打开模式。当前只使用默认模式。
     *
     *   errorMessage:
     *     如果打开失败，函数内部应写入中文错误信息，方便界面显示。
     *
     * 返回：
     *   true  表示打开成功；
     *   false 表示打开失败。
     */
    virtual bool open(CameraOpenMode mode, QString *errorMessage) = 0;

    /*
     * close：
     *   关闭相机。
     *
     * 说明：
     *   无论当前相机是否已经打开，close 都应该可以安全调用。
     */
    virtual void close() = 0;

    /*
     * isOpen：
     *   返回当前相机是否处于打开状态。
     */
    virtual bool isOpen() const = 0;

    /*
     * captureOne：
     *   采集单帧图像。
     *
     * 参数：
     *   frame:
     *     输出图像帧。
     *
     *   errorMessage:
     *     如果采集失败，写入中文错误信息。
     *
     * 返回：
     *   true  表示采集成功；
     *   false 表示采集失败。
     */
    virtual bool captureOne(CameraFrame *frame, QString *errorMessage) = 0;
};

#endif // ICAMERA_H
