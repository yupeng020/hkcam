/*
 * 文件名称：MockCamera.h
 * 文件用途：
 *   1. 定义 Mock 虚拟相机类。
 *   2. 用于没有真实工业相机和 SDK 时测试软件主流程。
 *   3. 生成一张带网格、文字和渐变色的测试图像。
 *
 * 开发者：moon
 * 邮箱：qust.moon@gmail.com
 * 公司：星晟软件
 */

#ifndef MOCKCAMERA_H
#define MOCKCAMERA_H

#include "camera/ICamera.h"

/*
 * MockCamera：
 *   虚拟相机实现类。
 *
 * 说明：
 *   Mock 相机不连接任何硬件，只生成测试图像。
 *   它实现 ICamera 接口，因此上层代码不需要区分它和真实相机。
 */
class MockCamera : public ICamera
{
public:
    explicit MockCamera(const CameraInfo &info);
    ~MockCamera() override;

    CameraBrand brand() const override;
    CameraInfo info() const override;

    bool open(CameraOpenMode mode, QString *errorMessage) override;
    void close() override;
    bool isOpen() const override;

    bool captureOne(CameraFrame *frame, QString *errorMessage) override;

private:
    /*
     * createTestImage：
     *   生成一张测试图像。
     */
    QImage createTestImage(int width, int height);

private:
    CameraInfo m_info;       // 当前相机信息
    bool m_isOpen = false;   // 当前是否打开
    qint64 m_frameIndex = 0; // 当前帧编号
};

#endif // MOCKCAMERA_H
