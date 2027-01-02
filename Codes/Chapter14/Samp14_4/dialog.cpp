#include "dialog.h"
#include "./ui_dialog.h"
#include <QMessageBox>

#include <QDir>
#include <QDesktopServices>
#include <QDebug>


Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);

    ui->progressBar->setValue(0);
}

Dialog::~Dialog()
{
    delete ui;
}


void Dialog::on_btnDownload_clicked()
{
    ui->progressBar->setRange(0, 0);
    QString urlSpec = ui->editURL->text().trimmed();
    if (urlSpec.isEmpty())
    {
        QMessageBox::information(this, QStringLiteral("错误"), QStringLiteral("请指定需要下载的URL"));
        return;
    }

    QUrl newUrl = QUrl::fromUserInput(urlSpec);
    if (!newUrl.isValid())
    {
        QMessageBox::information(this, QStringLiteral("错误"),
                                 QStringLiteral("无效 URL:%1 \n 错误信息: %2")
                                     .arg(urlSpec, newUrl.errorString()));
        return;
    }

    QString tempDir = ui->editSavePath->text().trimmed();
    if (tempDir.isEmpty())
    {
        QMessageBox::information(this, QStringLiteral("错误"),
                                 QStringLiteral("请指定保存下载文件的目录"));
        return;
    }

    QString fullFileName = tempDir + newUrl.fileName();
    if (QFile::exists(fullFileName))
        QFile::remove(fullFileName);

    downloadedFile = new QFile(fullFileName);
    if (!downloadedFile->open(QIODevice::WriteOnly))
    {
        QMessageBox::information(this, QStringLiteral("错误"),
                                 QStringLiteral("临时文件打开错误"));
        return;
    }
    ui->btnDownload->setEnabled(false);
    reply = networkManager.get(QNetworkRequest(newUrl));
    connect(reply, SIGNAL(finished()), this, SLOT(on_finished()));
    connect(reply, SIGNAL(readyRead()), this, SLOT(on_readyRead()));
    connect(reply, SIGNAL(downloadProgress(qint64,qint64)),
            this, SLOT(on_downloadProgress(qint64,qint64)));
}


void Dialog::on_btnDefaultPath_clicked()
{
    // 默认路径 按钮
    QString curPath = QDir::currentPath();
    QDir dir(curPath);
    QString sub = QStringLiteral("temp");
    dir.mkdir(sub);
    ui->editSavePath->setText(curPath + QStringLiteral("/%1/")
                                            .arg(sub) );


}

void Dialog::on_finished()
{

    // 网络响应结束
    QFileInfo fileInfo ;
    fileInfo.setFile(downloadedFile->fileName());

    downloadedFile->close();
    delete downloadedFile;
    downloadedFile = nullptr;

    if (ui->checkBox->isChecked())
    {
        QString dirPath = fileInfo.absolutePath();

        // 2. 构造标准的本地文件 URL (自动处理路径分隔符和特殊字符)
        QUrl dirUrl = QUrl::fromLocalFile(dirPath);

        // 3. 调用系统默认文件管理器打开
        QDesktopServices::openUrl(dirUrl);
    }
}

void Dialog::on_readyRead()
{
    downloadedFile->write(reply->readAll());
}

void Dialog::on_downloadProgress(qint64 bytesRead, qint64 totalBytes)
{
    if (totalBytes > 0) {
        // 偶然拿到总大小，切确定模式
        if (ui->progressBar->maximum() != totalBytes) {
            ui->progressBar->setRange(0, static_cast<int>(totalBytes));
        }
        ui->progressBar->setValue(static_cast<int>(bytesRead));
    }
    ui->progressBar->setMaximum(totalBytes);
    ui->progressBar->setValue(bytesRead);
}
