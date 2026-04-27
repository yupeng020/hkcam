/*
 * 文件名称：HikCamera.h
 * 文件用途：
 *   1. 定义海康工业相机驱动类。
 *   2. 实现 ICamera 统一相机接口。
 *   3. 对外屏蔽海康 MVS SDK 的具体调用细节。
 *
 * 开发者：moon
 * 邮箱：qust.moon@gmail.com
 * 公司：星晟软件
 */

#ifndef HIKCAMERA_H
#define HIKCAMERA_H

#include <QList>
#include <QByteArray>
#include "camera/ICamera.h"

/*
 * HikCamera：
 *   海康工业相机驱动。
 *
 * 重要说明：
 *   1. 本类负责直接调用海康 MVS SDK。
 *   2. MainWindow 不应该包含 MvCameraControl.h。
 *   3. CameraManager 可以通过本类的静态函数枚举海康设备。
 */
class HikCamera : public ICamera
{
public:
    explicit HikCamera(const CameraInfo &info);
    ~HikCamera() override;

    /*
     * enumerateDevices：
     *   枚举当前电脑连接到的海康工业相机。
     *
     * 参数：
     *   errorMessage:
     *     如果枚举失败，返回中文错误信息。
     *
     * 返回：
     *   相机信息列表。
     */
    static QList<CameraInfo> enumerateDevices(QString *errorMessage);

    CameraBrand brand() const override;
    CameraInfo info() const override;

    bool open(CameraOpenMode mode, QString *errorMessage) override;
    void close() override;
    bool isOpen() const override;

    bool captureOne(CameraFrame *frame, QString *errorMessage) override;

private:
    /*
     * configureForSoftwareTrigger：
     *   配置相机为软件触发模式。
     *
     * 说明：
     *   当前“拍照”按钮使用软触发实现：
     *     1. 打开相机；
     *     2. 开始取流；
     *     3. 点击拍照时发送 TriggerSoftware；
     *     4. 等待一帧图像返回。
     */
    bool configureForSoftwareTrigger(QString *errorMessage);

    /*
     * convertFrameToQImage：
     *   将海康 SDK 返回的原始图像数据转换为 QImage。
     *
     * 说明：
     *   支持 Mono8、RGB8、BGR8。
     *   对 Bayer 或其他格式，优先调用海康 SDK 转换为 RGB8。
     */
    bool convertFrameToQImage(
        unsigned char *data,
        unsigned int dataLength,
        const void *frameInfo,
        QImage *image,
        QString *errorMessage);

    /*
     * readPayloadSize：
     *   读取相机单帧图像所需缓存大小。
     */
    bool readPayloadSize(unsigned int *payloadSize, QString *errorMessage);

private:
    CameraInfo m_info;             // 当前相机基本信息
    void *m_handle = nullptr;       // 海康 SDK 设备句柄，实际类型由 SDK 管理
    bool m_isOpen = false;          // 当前相机是否已经打开
    bool m_isGrabbing = false;      // 当前是否已经开始取流
    qint64 m_frameIndex = 0;        // 本程序内部记录的帧编号
    unsigned int m_payloadSize = 0; // 单帧图像缓存大小
};

#endif // HIKCAMERA_H
