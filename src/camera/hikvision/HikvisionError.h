/*
 * 文件名称：HikvisionError.h
 * 文件用途：
 *   1. 声明海康 MVS SDK 错误码转换函数。
 *   2. 将 SDK 返回的数字错误码转换成便于排查问题的中文说明。
 *
 * 开发者：moon
 * 邮箱：qust.moon@gmail.com
 * 公司：星晟软件
 */

#ifndef HIKVISIONERROR_H
#define HIKVISIONERROR_H

#include <QString>

/*
 * hikvisionErrorToString：
 *   把海康 MVS SDK 返回值转换成中文字符串。
 *
 * 参数：
 *   code:
 *     海康 SDK 返回值，例如 MV_OK、MV_E_HANDLE 等。
 *
 * 返回：
 *   中文错误说明。
 */
QString hikvisionErrorToString(int code);

/*
 * hikvisionFormatError：
 *   生成更适合日志显示的错误字符串。
 *
 * 参数：
 *   operation:
 *     当前执行的操作名称，例如“枚举设备”“打开设备”。
 *
 *   code:
 *     海康 SDK 返回值。
 */
QString hikvisionFormatError(const QString &operation, int code);

#endif // HIKVISIONERROR_H
