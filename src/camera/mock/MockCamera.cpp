/*
 * 文件名称：MockCamera.cpp
 * 文件用途：
 *   1. 实现 Mock 虚拟相机。
 *   2. 生成测试图像，帮助开发阶段验证 UI、保存、相机管理流程。
 *
 * 开发者：moon
 * 邮箱：qust.moon@gmail.com
 * 公司：星晟软件
 */

#include "MockCamera.h"

#include <QDateTime>
#include <QPainter>
#include <QPen>
#include <QBrush>

MockCamera::MockCamera(const CameraInfo &info)
    : m_info(info)
{
}

MockCamera::~MockCamera()
{
    close();
}

CameraBrand MockCamera::brand() const
{
    return CameraBrand::Mock;
}

CameraInfo MockCamera::info() const
{
    return m_info;
}

bool MockCamera::open(CameraOpenMode mode, QString *errorMessage)
{
    Q_UNUSED(mode)

    /*
     * Mock 相机没有真实硬件资源需要打开。
     * 这里只需要修改状态即可。
     */
    m_isOpen = true;

    if (errorMessage) {
        errorMessage->clear();
    }

    return true;
}

void MockCamera::close()
{
    /*
     * close 必须可以重复安全调用。
     */
    m_isOpen = false;
}

bool MockCamera::isOpen() const
{
    return m_isOpen;
}

bool MockCamera::captureOne(CameraFrame *frame, QString *errorMessage)
{
    if (!frame) {
        if (errorMessage) {
            *errorMessage = "输出图像帧指针为空，无法采集图像。";
        }
        return false;
    }

    if (!m_isOpen) {
        if (errorMessage) {
            *errorMessage = "Mock 相机尚未打开，无法拍照。";
        }
        return false;
    }

    const int width = 1280;
    const int height = 720;

    QImage image = createTestImage(width, height);

    m_frameIndex++;

    frame->image = image;
    frame->width = width;
    frame->height = height;
    frame->frameIndex = m_frameIndex;
    frame->timestampMs = QDateTime::currentMSecsSinceEpoch();

    if (errorMessage) {
        errorMessage->clear();
    }

    return true;
}

QImage MockCamera::createTestImage(int width, int height)
{
    QImage image(width, height, QImage::Format_RGB888);
    image.fill(Qt::black);

    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing, true);

    /*
     * 绘制渐变背景。
     * 这里不用复杂算法，只是生成明显可见的测试图，方便确认显示正常。
     */
    for (int y = 0; y < height; ++y) {
        int r = static_cast<int>(255.0 * y / height);
        int g = static_cast<int>(180.0 * (height - y) / height);
        int b = 120;
        painter.setPen(QColor(r, g, b));
        painter.drawLine(0, y, width, y);
    }

    /*
     * 绘制网格线。
     */
    QPen gridPen(QColor(255, 255, 255, 80));
    gridPen.setWidth(1);
    painter.setPen(gridPen);

    const int gridSize = 80;
    for (int x = 0; x < width; x += gridSize) {
        painter.drawLine(x, 0, x, height);
    }
    for (int y = 0; y < height; y += gridSize) {
        painter.drawLine(0, y, width, y);
    }

    /*
     * 绘制中心十字。
     */
    QPen crossPen(Qt::yellow);
    crossPen.setWidth(3);
    painter.setPen(crossPen);
    painter.drawLine(width / 2 - 80, height / 2, width / 2 + 80, height / 2);
    painter.drawLine(width / 2, height / 2 - 80, width / 2, height / 2 + 80);

    /*
     * 绘制文字信息。
     */
    painter.setPen(Qt::white);
    QFont font = painter.font();
    font.setPointSize(24);
    font.setBold(true);
    painter.setFont(font);

    const QString title = "星晟软件 hkcam Mock Camera";
    painter.drawText(40, 70, title);

    font.setPointSize(16);
    font.setBold(false);
    painter.setFont(font);

    painter.drawText(40, 120, QString("Frame Index: %1").arg(m_frameIndex + 1));
    painter.drawText(40, 150, QString("Resolution: %1 x %2").arg(width).arg(height));
    painter.drawText(40, 180, QString("Time: %1").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz")));

    painter.end();

    return image;
}
