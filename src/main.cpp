/*
 * 文件名称：main.cpp
 * 文件用途：
 *   1. Qt 程序入口文件。
 *   2. 创建 QApplication 对象。
 *   3. 创建并显示 MainWindow 主窗口。
 *
 * 开发者：moon
 * 邮箱：qust.moon@gmail.com
 * 公司：星晟软件
 *
 * 说明：
 *   本文件尽量保持简单，不在入口文件中编写业务逻辑。
 *   相机枚举、打开、拍照、保存等逻辑放到 MainWindow 和 CameraManager 中处理。
 */

#include <QApplication>
#include "ui/MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QApplication::setApplicationName("hkcam");
    QApplication::setOrganizationName("星晟软件");
    QApplication::setApplicationDisplayName("星晟工业相机采集测试程序");

    MainWindow window;
    window.show();

    return app.exec();
}
