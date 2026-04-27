/*
 * 文件名称：CameraTypes.h
 * 文件用途：
 *   1. 定义相机模块中通用的数据结构和枚举类型。
 *   2. 避免界面层直接依赖某一个品牌 SDK 的数据结构。
 *   3. 为海康、巴斯勒等不同相机驱动提供统一的数据表达方式。
 *
 * 开发者：moon
 * 邮箱：qust.moon@gmail.com
 * 公司：星晟软件
 */

#ifndef CAMERATYPES_H
#define CAMERATYPES_H

#include <QByteArray>
#include <QString>
#include <QImage>

/*
 * CameraBrand：
 *   相机品牌枚举。
 *
 * 说明：
 *   后续接入新品牌时，只需要在这里增加枚举值，
 *   同时增加对应的 ICamera 实现类。
 */
enum class CameraBrand
{
    Unknown = 0,     // 未知品牌
    Hikvision,       // 海康工业相机
    Basler,          // 巴斯勒工业相机，后续扩展
    Mock             // Mock 虚拟相机，当前真实相机版本默认不用
};

/*
 * CameraOpenMode：
 *   相机打开模式。
 *
 * 说明：
 *   当前先保留默认模式。
 *   后续可以扩展为独占打开、只读打开、多播打开等模式。
 */
enum class CameraOpenMode
{
    Default = 0
};

/*
 * CameraInfo：
 *   相机枚举结果信息。
 *
 * 字段说明：
 *   id:
 *     程序内部使用的相机唯一标识。
 *
 *   displayName:
 *     显示在界面上的相机名称。
 *
 *   brand:
 *     相机品牌。
 *
 *   serialNumber:
 *     相机序列号。真实相机一般都能读取到序列号。
 *
 *   ipAddress:
 *     GigE 相机的 IP 地址。USB 相机可以为空。
 *
 *   userDefinedName:
 *     用户自定义名称。海康和巴斯勒 SDK 通常都支持类似字段。
 *
 *   nativeDeviceInfo:
 *     原始 SDK 设备信息。
 *
 *     设计原因：
 *       海康 SDK 打开相机时需要使用 MV_CC_DEVICE_INFO。
 *       为了不让 MainWindow 直接依赖海康 SDK，本项目把原始设备信息以 QByteArray 形式保存在这里。
 *
 *     注意：
 *       1. 上层界面不应该解析这个字段；
 *       2. 只有具体品牌驱动类，例如 HikCamera，才应该解释这个字段；
 *       3. 未来接入 Basler 时，也可以用这个字段保存 Basler 设备信息的序列化数据。
 */
struct CameraInfo
{
    QString id;
    QString displayName;
    CameraBrand brand = CameraBrand::Unknown;
    QString serialNumber;
    QString ipAddress;
    QString userDefinedName;
    QByteArray nativeDeviceInfo;
};

/*
 * CameraFrame：
 *   相机采集到的一帧图像。
 *
 * 字段说明：
 *   image:
 *     Qt 可直接显示和保存的图像对象。
 *
 *   width / height:
 *     图像宽高。
 *
 *   frameIndex:
 *     帧编号。连续采集时尤其有用。
 *
 *   timestampMs:
 *     时间戳，单位毫秒。
 */
struct CameraFrame
{
    QImage image;
    int width = 0;
    int height = 0;
    qint64 frameIndex = 0;
    qint64 timestampMs = 0;
};

#endif // CAMERATYPES_H
