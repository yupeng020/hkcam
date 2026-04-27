/*
 * 文件名称：MainWindow.h
 * 文件用途：
 *   1. 定义程序主窗口。
 *   2. 提供相机枚举、打开、关闭、拍照、保存等基础操作入口。
 *   3. 当前版本使用纯代码创建 Qt Widgets 界面，不依赖 .ui 文件。
 *
 * 开发者：moon
 * 邮箱：qust.moon@gmail.com
 * 公司：星晟软件
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>
#include <QImage>
#include <memory>

#include "camera/CameraManager.h"

class QLabel;
class QPushButton;
class QComboBox;
class QTextEdit;
class QScrollArea;

/*
 * MainWindow：
 *   程序主窗口类。
 *
 * 界面布局：
 *   顶部：相机选择和操作按钮；
 *   中间：图像显示区域；
 *   底部：日志输出区域。
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    /*
     * onRefreshCameras：
     *   点击“刷新相机”按钮后执行。
     */
    void onRefreshCameras();

    /*
     * onOpenCamera：
     *   点击“打开相机”按钮后执行。
     */
    void onOpenCamera();

    /*
     * onCloseCamera：
     *   点击“关闭相机”按钮后执行。
     */
    void onCloseCamera();

    /*
     * onCaptureOne：
     *   点击“拍照”按钮后执行。
     */
    void onCaptureOne();

    /*
     * onSaveImage：
     *   点击“保存图像”按钮后执行。
     */
    void onSaveImage();

private:
    /*
     * buildUi：
     *   创建界面控件和布局。
     */
    void buildUi();

    /*
     * updateButtonState：
     *   根据当前相机状态更新按钮可用性。
     */
    void updateButtonState();

    /*
     * showImage：
     *   在界面上显示图像。
     */
    void showImage(const QImage &image);

    /*
     * appendLog：
     *   追加日志到日志窗口。
     */
    void appendLog(const QString &message);

private:
    CameraManager m_cameraManager;                  // 相机管理器
    QList<CameraInfo> m_cameraInfos;                // 当前枚举到的相机列表
    std::unique_ptr<ICamera> m_currentCamera;        // 当前打开的相机
    QImage m_lastImage;                              // 最近一次采集到的图像

    QComboBox *m_cameraComboBox = nullptr;
    QPushButton *m_refreshButton = nullptr;
    QPushButton *m_openButton = nullptr;
    QPushButton *m_closeButton = nullptr;
    QPushButton *m_captureButton = nullptr;
    QPushButton *m_saveButton = nullptr;

    QLabel *m_imageLabel = nullptr;
    QScrollArea *m_imageScrollArea = nullptr;
    QTextEdit *m_logTextEdit = nullptr;
};

#endif // MAINWINDOW_H
