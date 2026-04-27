/*
 * 文件名称：HikvisionError.cpp
 * 文件用途：
 *   1. 实现海康 MVS SDK 错误码转换。
 *   2. 为界面日志和弹窗提供中文错误信息。
 *
 * 开发者：moon
 * 邮箱：qust.moon@gmail.com
 * 公司：星晟软件
 */

#include "HikvisionError.h"

#include "MvCameraControl.h"

QString hikvisionErrorToString(int code)
{
    if (code == MV_OK) {
        return "成功";
    }

    switch (code) {
    case MV_E_HANDLE:
        return "错误或无效的句柄";
    case MV_E_SUPPORT:
        return "不支持的功能";
    case MV_E_BUFOVER:
        return "缓存已满";
    case MV_E_CALLORDER:
        return "函数调用顺序错误";
    case MV_E_PARAMETER:
        return "参数错误";
    case MV_E_RESOURCE:
        return "资源申请失败";
    case MV_E_NODATA:
        return "无数据";
    case MV_E_PRECONDITION:
        return "前置条件错误，或运行环境已改变";
    case MV_E_VERSION:
        return "版本不匹配";
    case MV_E_NOENOUGH_BUF:
        return "传入的内存空间不足";
    case MV_E_ABNORMAL_IMAGE:
        return "异常图像，可能是不完整图像";
    case MV_E_LOAD_LIBRARY:
        return "动态库加载失败";
    case MV_E_NOOUTBUF:
        return "没有可输出的缓存";
    case MV_E_ENCRYPT:
        return "加密错误";
    case MV_E_UNKNOW:
        return "未知错误";
    case MV_E_GC_GENERIC:
        return "GenICam 通用错误";
    case MV_E_GC_ARGUMENT:
        return "GenICam 参数错误";
    case MV_E_GC_RANGE:
        return "GenICam 参数超出范围";
    case MV_E_GC_PROPERTY:
        return "GenICam 属性错误";
    case MV_E_GC_RUNTIME:
        return "GenICam 运行时错误";
    case MV_E_GC_LOGICAL:
        return "GenICam 逻辑错误";
    case MV_E_GC_ACCESS:
        return "GenICam 访问错误";
    case MV_E_GC_TIMEOUT:
        return "GenICam 超时";
    case MV_E_GC_DYNAMICCAST:
        return "GenICam 类型转换错误";
    case MV_E_NOT_IMPLEMENTED:
        return "命令未实现";
    case MV_E_NOT_SUPPORTED:
        return "命令不支持";
    case MV_E_ACCESS_DENIED:
        return "访问被拒绝，设备可能已经被其他程序占用";
    case MV_E_BUSY:
        return "设备忙，或网络忙";
    case MV_E_NETER:
        return "网络错误";
    default:
        return QString("未在转换表中的错误码：0x%1").arg(static_cast<unsigned int>(code), 8, 16, QLatin1Char('0'));
    }
}

QString hikvisionFormatError(const QString &operation, int code)
{
    return QString("%1失败，错误码：0x%2，说明：%3")
        .arg(operation)
        .arg(static_cast<unsigned int>(code), 8, 16, QLatin1Char('0'))
        .arg(hikvisionErrorToString(code));
}
