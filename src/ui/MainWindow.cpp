/*
 * 文件名称：MainWindow.cpp
 * 文件用途：
 *   1. 实现程序主窗口。
 *   2. 实现真实相机枚举、打开、关闭、拍照、图像显示、图像保存。
 *   3. 当前版本默认调用海康工业相机驱动，不再使用 Mock 虚拟相机。
 *
 * 开发者：moon
 * 邮箱：qust.moon@gmail.com
 * 公司：星晟软件
 */

#include "MainWindow.h"

#include <QApplication>
#include <QComboBox>
#include <QDateTime>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPixmap>
#include <QPushButton>
#include <QScrollArea>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    buildUi();
    updateButtonState();

    /*
     * 程序启动后自动枚举一次真实相机。
     *
     * 如果这里枚举不到相机，优先检查：
     *   1. 海康 MVS 软件能否发现相机；
     *   2. 相机电源是否正常；
     *   3. USB3 或网线是否连接正常；
     *   4. GigE 相机 IP 是否和电脑网卡同网段；
     *   5. 相机是否被 MVS 客户端或其他程序占用；
     *   6. macOS 防火墙/权限是否影响网络相机发现。
     */
    onRefreshCameras();
}

MainWindow::~MainWindow()
{
    if (m_currentCamera) {
        m_currentCamera->close();
    }
}

void MainWindow::buildUi()
{
    setWindowTitle("星晟工业相机采集测试程序 - hkcam - 海康真实相机版");
    resize(1200, 800);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    /*
     * 顶部工具栏区域。
     */
    QHBoxLayout *topLayout = new QHBoxLayout();

    QLabel *cameraLabel = new QLabel("相机：", this);
    m_cameraComboBox = new QComboBox(this);

    m_refreshButton = new QPushButton("刷新相机", this);
    m_openButton = new QPushButton("打开相机", this);
    m_closeButton = new QPushButton("关闭相机", this);
    m_captureButton = new QPushButton("拍照", this);
    m_saveButton = new QPushButton("保存图像", this);

    topLayout->addWidget(cameraLabel);
    topLayout->addWidget(m_cameraComboBox, 1);
    topLayout->addWidget(m_refreshButton);
    topLayout->addWidget(m_openButton);
    topLayout->addWidget(m_closeButton);
    topLayout->addWidget(m_captureButton);
    topLayout->addWidget(m_saveButton);

    mainLayout->addLayout(topLayout);

    /*
     * 图像显示区域。
     */
    m_imageLabel = new QLabel(this);
    m_imageLabel->setAlignment(Qt::AlignCenter);
    m_imageLabel->setMinimumSize(800, 450);
    m_imageLabel->setText("暂无图像，请先刷新并打开海康相机");
    m_imageLabel->setStyleSheet("QLabel { background-color: #202020; color: #dddddd; border: 1px solid #555555; }");

    m_imageScrollArea = new QScrollArea(this);
    m_imageScrollArea->setWidget(m_imageLabel);
    m_imageScrollArea->setWidgetResizable(true);

    mainLayout->addWidget(m_imageScrollArea, 1);

    /*
     * 日志区域。
     */
    m_logTextEdit = new QTextEdit(this);
    m_logTextEdit->setReadOnly(true);
    m_logTextEdit->setMinimumHeight(170);
    mainLayout->addWidget(m_logTextEdit);

    connect(m_refreshButton, &QPushButton::clicked, this, &MainWindow::onRefreshCameras);
    connect(m_openButton, &QPushButton::clicked, this, &MainWindow::onOpenCamera);
    connect(m_closeButton, &QPushButton::clicked, this, &MainWindow::onCloseCamera);
    connect(m_captureButton, &QPushButton::clicked, this, &MainWindow::onCaptureOne);
    connect(m_saveButton, &QPushButton::clicked, this, &MainWindow::onSaveImage);
}

void MainWindow::onRefreshCameras()
{
    /*
     * 如果当前已经打开相机，刷新前先关闭。
     */
    if (m_currentCamera) {
        m_currentCamera->close();
        m_currentCamera.reset();
    }

    m_cameraComboBox->clear();
    m_cameraInfos = m_cameraManager.enumerateCameras();

    for (const CameraInfo &info : m_cameraInfos) {
        QString text = info.displayName;

        if (!info.serialNumber.isEmpty()) {
            text += QString("  SN:%1").arg(info.serialNumber);
        }

        if (!info.ipAddress.isEmpty()) {
            text += QString("  IP:%1").arg(info.ipAddress);
        }

        if (!info.userDefinedName.isEmpty()) {
            text += QString("  用户名:%1").arg(info.userDefinedName);
        }

        m_cameraComboBox->addItem(text);
    }

    appendLog(QString("真实相机枚举完成，共发现 %1 台相机。").arg(m_cameraInfos.size()));

    if (m_cameraInfos.isEmpty()) {
        appendLog("没有发现海康相机。请确认 MVS 客户端能否看到相机，以及 SDK 路径、网卡 IP、USB/网线连接是否正常。");
    }

    updateButtonState();
}

void MainWindow::onOpenCamera()
{
    const int index = m_cameraComboBox->currentIndex();
    if (index < 0 || index >= m_cameraInfos.size()) {
        QMessageBox::warning(this, "提示", "请先刷新并选择一台海康相机。");
        return;
    }

    if (m_currentCamera) {
        m_currentCamera->close();
        m_currentCamera.reset();
    }

    const CameraInfo info = m_cameraInfos.at(index);
    m_currentCamera = m_cameraManager.createCamera(info);

    if (!m_currentCamera) {
        QMessageBox::critical(this, "错误", "创建相机驱动对象失败。");
        appendLog("创建相机驱动对象失败。");
        updateButtonState();
        return;
    }

    QString errorMessage;
    if (!m_currentCamera->open(CameraOpenMode::Default, &errorMessage)) {
        QMessageBox::critical(this, "打开相机失败", errorMessage);
        appendLog("打开相机失败：" + errorMessage);
        m_currentCamera.reset();
        updateButtonState();
        return;
    }

    appendLog("相机打开成功：" + info.displayName);
    appendLog("当前相机已配置为软件触发模式，点击“拍照”会执行一次 TriggerSoftware。");
    updateButtonState();
}

void MainWindow::onCloseCamera()
{
    if (m_currentCamera) {
        const QString name = m_currentCamera->info().displayName;
        m_currentCamera->close();
        m_currentCamera.reset();
        appendLog("相机已关闭：" + name);
    }

    updateButtonState();
}

void MainWindow::onCaptureOne()
{
    if (!m_currentCamera || !m_currentCamera->isOpen()) {
        QMessageBox::warning(this, "提示", "请先打开相机。");
        return;
    }

    CameraFrame frame;
    QString errorMessage;

    if (!m_currentCamera->captureOne(&frame, &errorMessage)) {
        QMessageBox::critical(this, "拍照失败", errorMessage);
        appendLog("拍照失败：" + errorMessage);
        return;
    }

    m_lastImage = frame.image;
    showImage(m_lastImage);

    appendLog(QString("拍照成功：%1 x %2，帧号：%3")
                  .arg(frame.width)
                  .arg(frame.height)
                  .arg(frame.frameIndex));

    updateButtonState();
}

void MainWindow::onSaveImage()
{
    if (m_lastImage.isNull()) {
        QMessageBox::warning(this, "提示", "当前没有可保存的图像。");
        return;
    }

    const QString defaultName = QString("hkcam_hikvision_%1.png")
                                    .arg(QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss_zzz"));

    const QString filePath = QFileDialog::getSaveFileName(
        this,
        "保存图像",
        defaultName,
        "PNG 图像 (*.png);;JPEG 图像 (*.jpg *.jpeg);;BMP 图像 (*.bmp)");

    if (filePath.isEmpty()) {
        appendLog("用户取消保存图像。");
        return;
    }

    if (!m_lastImage.save(filePath)) {
        QMessageBox::critical(this, "保存失败", "图像保存失败，请检查路径和权限。");
        appendLog("图像保存失败：" + filePath);
        return;
    }

    appendLog("图像保存成功：" + filePath);
}

void MainWindow::updateButtonState()
{
    const bool hasCameraInfo = (m_cameraComboBox->count() > 0);
    const bool opened = (m_currentCamera && m_currentCamera->isOpen());
    const bool hasImage = !m_lastImage.isNull();

    m_openButton->setEnabled(hasCameraInfo && !opened);
    m_closeButton->setEnabled(opened);
    m_captureButton->setEnabled(opened);
    m_saveButton->setEnabled(hasImage);
}

void MainWindow::showImage(const QImage &image)
{
    if (image.isNull()) {
        m_imageLabel->setText("图像为空");
        return;
    }

    const QSize targetSize = m_imageScrollArea->viewport()->size();
    QPixmap pixmap = QPixmap::fromImage(image).scaled(
        targetSize,
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation);

    m_imageLabel->setPixmap(pixmap);
}

void MainWindow::appendLog(const QString &message)
{
    const QString time = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz");
    m_logTextEdit->append(QString("[%1] %2").arg(time, message));
}
