#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QUdpSocket>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
private:
    Ui::MainWindow *ui;

    QUdpSocket *mUdpSocket;

    QLabel * mLabSocketState;

    QHostAddress mGroupAddress; // 组播地址

    QString mLocalIP;

private:
    QString getLocalIP();

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void closeEvent(QCloseEvent *event) Q_DECL_OVERRIDE;

private slots:
    void onSocketStateChange(QAbstractSocket::SocketState state);

    void onSocketReadyRead();

    void on_actJoin_triggered();

    void on_actLeave_triggered();

    void on_actClear_triggered();


    void on_btnSend_clicked();
};
#endif // MAINWINDOW_H
