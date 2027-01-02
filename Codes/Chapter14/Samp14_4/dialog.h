#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QFile>

QT_BEGIN_NAMESPACE
namespace Ui {
class Dialog;
}
QT_END_NAMESPACE

class Dialog : public QDialog
{
    Q_OBJECT
private:
    Ui::Dialog *ui;

    QNetworkAccessManager networkManager;
    QNetworkReply *reply;
    QFile *downloadedFile;

public:
    explicit Dialog(QWidget *parent = nullptr);

    ~Dialog() override;

private slots:
    void on_finished();

    void on_readyRead();

    void on_downloadProgress(qint64 bytesRead, qint64 totalBytes);

    void on_btnDownload_clicked();
    void on_btnDefaultPath_clicked();
};
#endif // DIALOG_H
