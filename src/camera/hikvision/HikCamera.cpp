/*
 * 文件名称：HikCamera.cpp
 * 文件用途：
 *   1. 实现海康工业相机驱动。
 *   2. 调用海康 MVS SDK 完成相机枚举、打开、软触发拍照、图像格式转换。
 *
 * 开发者：moon
 * 邮箱：qust.moon@gmail.com
 * 公司：星晟软件
 */

#include "HikCamera.h"
#include "HikvisionError.h"

#include <QDateTime>
#include <QImage>
#include <QString>
#include <QVector>
#include <cstring>

#include "MvCameraControl.h"

namespace {

/*
 * cStringToQString：
 *   将 SDK 中的 char 数组转换为 QString。
 *
 * 说明：
 *   海康 SDK 的设备名称、序列号等字段通常是 char 数组。
 *   这里做一个统一转换，避免乱码和尾部垃圾字符。
 */
QString cStringToQString(const char *text)
{
    if (!text) {
        return QString();
    }

    return QString::fromLocal8Bit(text).trimmed();
}

/*
 * ipToString：
 *   将海康 GigE 相机的整数 IP 转换为点分十进制字符串。
 */
QString ipToString(unsigned int ip)
{
    return QString("%1.%2.%3.%4")
        .arg((ip & 0xff000000) >> 24)
        .arg((ip & 0x00ff0000) >> 16)
        .arg((ip & 0x0000ff00) >> 8)
        .arg(ip & 0x000000ff);
}

/*
 * copyDeviceInfoToByteArray：
 *   将 MV_CC_DEVICE_INFO 拷贝到 QByteArray。
 *
 * 设计原因：
 *   CameraInfo 不能直接依赖海康 SDK 类型，
 *   因此用 QByteArray 保存原始设备信息。
 */
QByteArray copyDeviceInfoToByteArray(const MV_CC_DEVICE_INFO *deviceInfo)
{
    if (!deviceInfo) {
        return QByteArray();
    }

    return QByteArray(reinterpret_cast<const char *>(deviceInfo), static_cast<int>(sizeof(MV_CC_DEVICE_INFO)));
}

/*
 * restoreDeviceInfoFromByteArray：
 *   从 CameraInfo::nativeDeviceInfo 还原 MV_CC_DEVICE_INFO。
 */
bool restoreDeviceInfoFromByteArray(const QByteArray &data, MV_CC_DEVICE_INFO *deviceInfo)
{
    if (!deviceInfo) {
        return false;
    }

    if (data.size() != static_cast<int>(sizeof(MV_CC_DEVICE_INFO))) {
        return false;
    }

    std::memset(deviceInfo, 0, sizeof(MV_CC_DEVICE_INFO));
    std::memcpy(deviceInfo, data.constData(), sizeof(MV_CC_DEVICE_INFO));
    return true;
}

/*
 * makeHikCameraInfo：
 *   将海康 SDK 设备信息转换为本项目通用的 CameraInfo。
 */
CameraInfo makeHikCameraInfo(const MV_CC_DEVICE_INFO *deviceInfo, int index)
{
    CameraInfo info;
    info.brand = CameraBrand::Hikvision;
    info.nativeDeviceInfo = copyDeviceInfoToByteArray(deviceInfo);

    QString modelName;
    QString serialNumber;
    QString userDefinedName;
    QString ipAddress;

    if (!deviceInfo) {
        info.id = QString("hikvision-invalid-%1").arg(index);
        info.displayName = "无效海康相机";
        return info;
    }

    if (deviceInfo->nTLayerType == MV_GIGE_DEVICE) {
        const MV_GIGE_DEVICE_INFO &gigeInfo = deviceInfo->SpecialInfo.stGigEInfo;
        modelName = cStringToQString(reinterpret_cast<const char *>(gigeInfo.chModelName));
        serialNumber = cStringToQString(reinterpret_cast<const char *>(gigeInfo.chSerialNumber));
        userDefinedName = cStringToQString(reinterpret_cast<const char *>(gigeInfo.chUserDefinedName));
        ipAddress = ipToString(gigeInfo.nCurrentIp);
    } else if (deviceInfo->nTLayerType == MV_USB_DEVICE) {
        const MV_USB3_DEVICE_INFO &usbInfo = deviceInfo->SpecialInfo.stUsb3VInfo;
        modelName = cStringToQString(reinterpret_cast<const char *>(usbInfo.chModelName));
        serialNumber = cStringToQString(reinterpret_cast<const char *>(usbInfo.chSerialNumber));
        userDefinedName = cStringToQString(reinterpret_cast<const char *>(usbInfo.chUserDefinedName));
    } else {
        modelName = "Unknown Hikvision Camera";
    }

    if (modelName.isEmpty()) {
        modelName = "Hikvision Camera";
    }

    info.serialNumber = serialNumber;
    info.ipAddress = ipAddress;
    info.userDefinedName = userDefinedName;

    if (!serialNumber.isEmpty()) {
        info.id = QString("hikvision-%1").arg(serialNumber);
    } else {
        info.id = QString("hikvision-index-%1").arg(index);
    }

    if (!userDefinedName.isEmpty()) {
        info.displayName = QString("%1（%2）").arg(userDefinedName, modelName);
    } else {
        info.displayName = modelName;
    }

    return info;
}

} // namespace

HikCamera::HikCamera(const CameraInfo &info)
    : m_info(info)
{
}

HikCamera::~HikCamera()
{
    close();
}

QList<CameraInfo> HikCamera::enumerateDevices(QString *errorMessage)
{
    QList<CameraInfo> cameras;

    MV_CC_DEVICE_INFO_LIST deviceList;
    std::memset(&deviceList, 0, sizeof(MV_CC_DEVICE_INFO_LIST));

    /*
     * MV_GIGE_DEVICE：
     *   枚举 GigE 工业相机。
     *
     * MV_USB_DEVICE：
     *   枚举 USB3 工业相机。
     */
    const int ret = MV_CC_EnumDevices(MV_GIGE_DEVICE | MV_USB_DEVICE, &deviceList);
    if (ret != MV_OK) {
        if (errorMessage) {
            *errorMessage = hikvisionFormatError("枚举海康相机", ret);
        }
        return cameras;
    }

    for (unsigned int i = 0; i < deviceList.nDeviceNum; ++i) {
        const MV_CC_DEVICE_INFO *deviceInfo = deviceList.pDeviceInfo[i];
        if (!deviceInfo) {
            continue;
        }

        cameras.append(makeHikCameraInfo(deviceInfo, static_cast<int>(i)));
    }

    if (errorMessage) {
        errorMessage->clear();
    }

    return cameras;
}

CameraBrand HikCamera::brand() const
{
    return CameraBrand::Hikvision;
}

CameraInfo HikCamera::info() const
{
    return m_info;
}

bool HikCamera::open(CameraOpenMode mode, QString *errorMessage)
{
    Q_UNUSED(mode)

    if (m_isOpen) {
        if (errorMessage) {
            errorMessage->clear();
        }
        return true;
    }

    MV_CC_DEVICE_INFO deviceInfo;
    if (!restoreDeviceInfoFromByteArray(m_info.nativeDeviceInfo, &deviceInfo)) {
        if (errorMessage) {
            *errorMessage = "海康相机原始设备信息无效，无法创建相机句柄。请重新刷新相机列表后再打开。";
        }
        return false;
    }

    int ret = MV_CC_CreateHandle(&m_handle, &deviceInfo);
    if (ret != MV_OK) {
        if (errorMessage) {
            *errorMessage = hikvisionFormatError("创建海康相机句柄", ret);
        }
        m_handle = nullptr;
        return false;
    }

    ret = MV_CC_OpenDevice(m_handle);
    if (ret != MV_OK) {
        if (errorMessage) {
            *errorMessage = hikvisionFormatError("打开海康相机", ret);
        }
        MV_CC_DestroyHandle(m_handle);
        m_handle = nullptr;
        return false;
    }

    m_isOpen = true;

    /*
     * 对于 GigE 相机，开启最优包大小通常可以提升传输稳定性和速度。
     * 如果失败，不直接作为致命错误，因为某些环境或设备可能不支持。
     */
    if (deviceInfo.nTLayerType == MV_GIGE_DEVICE) {
        const int packetSize = MV_CC_GetOptimalPacketSize(m_handle);
        if (packetSize > 0) {
            MV_CC_SetIntValue(m_handle, "GevSCPSPacketSize", static_cast<unsigned int>(packetSize));
        }
    }

    if (!readPayloadSize(&m_payloadSize, errorMessage)) {
        close();
        return false;
    }

    if (!configureForSoftwareTrigger(errorMessage)) {
        close();
        return false;
    }

    ret = MV_CC_StartGrabbing(m_handle);
    if (ret != MV_OK) {
        if (errorMessage) {
            *errorMessage = hikvisionFormatError("海康相机开始取流", ret);
        }
        close();
        return false;
    }

    m_isGrabbing = true;

    if (errorMessage) {
        errorMessage->clear();
    }

    return true;
}

void HikCamera::close()
{
    /*
     * close 必须可以重复安全调用。
     * 所以每一步都判断状态和句柄是否有效。
     */
    if (m_handle) {
        if (m_isGrabbing) {
            MV_CC_StopGrabbing(m_handle);
            m_isGrabbing = false;
        }

        if (m_isOpen) {
            MV_CC_CloseDevice(m_handle);
            m_isOpen = false;
        }

        MV_CC_DestroyHandle(m_handle);
        m_handle = nullptr;
    }

    m_payloadSize = 0;
}

bool HikCamera::isOpen() const
{
    return m_isOpen && m_handle != nullptr;
}

bool HikCamera::captureOne(CameraFrame *frame, QString *errorMessage)
{
    if (!frame) {
        if (errorMessage) {
            *errorMessage = "输出图像帧指针为空，无法拍照。";
        }
        return false;
    }

    if (!m_handle || !m_isOpen || !m_isGrabbing) {
        if (errorMessage) {
            *errorMessage = "海康相机尚未打开或尚未开始取流，无法拍照。";
        }
        return false;
    }

    if (m_payloadSize == 0) {
        if (!readPayloadSize(&m_payloadSize, errorMessage)) {
            return false;
        }
    }

    /*
     * 软件触发一次。
     *
     * 注意：
     *   当前 open() 中已经把 TriggerMode 设置为 On，
     *   TriggerSource 设置为 Software。
     */
    int ret = MV_CC_SetCommandValue(m_handle, "TriggerSoftware");
    if (ret != MV_OK) {
        if (errorMessage) {
            *errorMessage = hikvisionFormatError("执行海康相机软触发", ret);
        }
        return false;
    }

    QVector<unsigned char> buffer(static_cast<int>(m_payloadSize));

    MV_FRAME_OUT_INFO_EX imageInfo;
    std::memset(&imageInfo, 0, sizeof(MV_FRAME_OUT_INFO_EX));

    /*
     * 等待一帧图像。
     *
     * 超时时间：
     *   3000 ms。
     *
     * 如果经常超时，请检查：
     *   1. 相机是否真的支持软件触发；
     *   2. 曝光时间是否过长；
     *   3. GigE 网络是否正常；
     *   4. 相机是否被其他程序占用；
     *   5. 是否有防火墙或权限问题。
     */
    ret = MV_CC_GetOneFrameTimeout(
        m_handle,
        buffer.data(),
        m_payloadSize,
        &imageInfo,
        3000);

    if (ret != MV_OK) {
        if (errorMessage) {
            *errorMessage = hikvisionFormatError("海康相机获取单帧图像", ret);
        }
        return false;
    }

    QImage image;
    if (!convertFrameToQImage(buffer.data(), imageInfo.nFrameLen, &imageInfo, &image, errorMessage)) {
        return false;
    }

    m_frameIndex++;

    frame->image = image;
    frame->width = static_cast<int>(imageInfo.nWidth);
    frame->height = static_cast<int>(imageInfo.nHeight);
    frame->frameIndex = m_frameIndex;
    frame->timestampMs = QDateTime::currentMSecsSinceEpoch();

    if (errorMessage) {
        errorMessage->clear();
    }

    return true;
}

bool HikCamera::configureForSoftwareTrigger(QString *errorMessage)
{
    if (!m_handle) {
        if (errorMessage) {
            *errorMessage = "海康相机句柄为空，无法配置软件触发。";
        }
        return false;
    }

    /*
     * 设置触发模式。
     *
     * TriggerMode:
     *   0 = Off
     *   1 = On
     *
     * TriggerSource:
     *   7 通常表示 Software。
     *
     * 说明：
     *   不同 SDK 版本也可以用字符串枚举接口设置，
     *   但整数枚举方式在海康示例中比较常见。
     */
    int ret = MV_CC_SetEnumValue(m_handle, "TriggerMode", 1);
    if (ret != MV_OK) {
        if (errorMessage) {
            *errorMessage = hikvisionFormatError("设置海康相机 TriggerMode=On", ret);
        }
        return false;
    }

    ret = MV_CC_SetEnumValue(m_handle, "TriggerSource", 7);
    if (ret != MV_OK) {
        if (errorMessage) {
            *errorMessage = hikvisionFormatError("设置海康相机 TriggerSource=Software", ret);
        }
        return false;
    }

    if (errorMessage) {
        errorMessage->clear();
    }

    return true;
}

bool HikCamera::convertFrameToQImage(
    unsigned char *data,
    unsigned int dataLength,
    const void *frameInfo,
    QImage *image,
    QString *errorMessage)
{
    if (!data || !frameInfo || !image) {
        if (errorMessage) {
            *errorMessage = "图像转换失败：输入参数为空。";
        }
        return false;
    }

    const MV_FRAME_OUT_INFO_EX *info = static_cast<const MV_FRAME_OUT_INFO_EX *>(frameInfo);

    const int width = static_cast<int>(info->nWidth);
    const int height = static_cast<int>(info->nHeight);

    if (width <= 0 || height <= 0 || dataLength == 0) {
        if (errorMessage) {
            *errorMessage = "图像转换失败：图像宽高或数据长度无效。";
        }
        return false;
    }

    /*
     * 1. Mono8：直接转换为灰度图。
     */
    if (info->enPixelType == PixelType_Gvsp_Mono8) {
        QImage grayImage(data, width, height, width, QImage::Format_Grayscale8);
        *image = grayImage.copy();
        return true;
    }

    /*
     * 2. RGB8：直接转换为 RGB888。
     */
    if (info->enPixelType == PixelType_Gvsp_RGB8_Packed) {
        QImage rgbImage(data, width, height, width * 3, QImage::Format_RGB888);
        *image = rgbImage.copy();
        return true;
    }

#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
    /*
     * 3. BGR8：Qt 5.14 以后支持 Format_BGR888。
     */
    if (info->enPixelType == PixelType_Gvsp_BGR8_Packed) {
        QImage bgrImage(data, width, height, width * 3, QImage::Format_BGR888);
        *image = bgrImage.copy();
        return true;
    }
#endif

    /*
     * 4. 其他格式：
     *    例如 BayerRG8、BayerGB8、BayerGR8、BayerBG8 等，
     *    使用海康 SDK 转换为 RGB8。
     */
    const unsigned int rgbBufferSize = static_cast<unsigned int>(width * height * 3);
    QVector<unsigned char> rgbBuffer(static_cast<int>(rgbBufferSize));

    MV_CC_PIXEL_CONVERT_PARAM convertParam;
    std::memset(&convertParam, 0, sizeof(MV_CC_PIXEL_CONVERT_PARAM));

    convertParam.nWidth = static_cast<unsigned int>(width);
    convertParam.nHeight = static_cast<unsigned int>(height);
    convertParam.pSrcData = data;
    convertParam.nSrcDataLen = dataLength;
    convertParam.enSrcPixelType = info->enPixelType;
    convertParam.enDstPixelType = PixelType_Gvsp_RGB8_Packed;
    convertParam.pDstBuffer = rgbBuffer.data();
    convertParam.nDstBufferSize = rgbBufferSize;

    const int ret = MV_CC_ConvertPixelType(m_handle, &convertParam);
    if (ret != MV_OK) {
        if (errorMessage) {
            *errorMessage = hikvisionFormatError("海康图像像素格式转换为 RGB8", ret);
        }
        return false;
    }

    QImage rgbImage(rgbBuffer.data(), width, height, width * 3, QImage::Format_RGB888);
    *image = rgbImage.copy();

    if (errorMessage) {
        errorMessage->clear();
    }

    return true;
}

bool HikCamera::readPayloadSize(unsigned int *payloadSize, QString *errorMessage)
{
    if (!payloadSize) {
        if (errorMessage) {
            *errorMessage = "PayloadSize 输出指针为空。";
        }
        return false;
    }

    if (!m_handle) {
        if (errorMessage) {
            *errorMessage = "海康相机句柄为空，无法读取 PayloadSize。";
        }
        return false;
    }

    MVCC_INTVALUE payloadValue;
    std::memset(&payloadValue, 0, sizeof(MVCC_INTVALUE));

    const int ret = MV_CC_GetIntValue(m_handle, "PayloadSize", &payloadValue);
    if (ret != MV_OK) {
        if (errorMessage) {
            *errorMessage = hikvisionFormatError("读取海康相机 PayloadSize", ret);
        }
        return false;
    }

    *payloadSize = static_cast<unsigned int>(payloadValue.nCurValue);

    if (*payloadSize == 0) {
        if (errorMessage) {
            *errorMessage = "读取海康相机 PayloadSize 成功，但值为 0。";
        }
        return false;
    }

    if (errorMessage) {
        errorMessage->clear();
    }

    return true;
}
