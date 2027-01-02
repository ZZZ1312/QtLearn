#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QTcpServer>
#include <QTcpSocket>


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
    /* 成员变量 */
private:
    Ui::MainWindow *ui;

    QLabel *labListen; // 状态栏标签
    QLabel *labSocketState; // 状态栏标签

    QTcpServer *tcpServer; // TCP 服务器
    QTcpSocket *tcpSocket;

    /* 成员方法 */
private:
    QString getLocalIP(); // 获取本机IP地址

protected:
    void closeEvent(QCloseEvent *event);

public:
    explicit MainWindow(QWidget *parent = nullptr);

    ~MainWindow() override;

private slots:
    void on_actBeginListen_triggered();

    void on_actStopListen_triggered();

    void on_actClear_triggered();

    void onNewConnection(); // QTcpServer 的 newConnection 信号

    void onSocketStateChange(QAbstractSocket::SocketState socketState);

    void onClientConnected(); // Client Socket connected

    void onClientDisconnected(); // Client Socket disconnected

    void onSocketReadyRead(); // 读取 socket 传入的数据

    void on_btnSend_clicked();
};
#endif // MAINWINDOW_H
