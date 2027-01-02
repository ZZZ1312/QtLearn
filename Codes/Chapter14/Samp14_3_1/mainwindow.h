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
/* 成员变量 */
private:
    Ui::MainWindow *ui;

    QLabel *labSocketState; // socket 状态显示标签

    QUdpSocket *udpSocket;

    QString mLocalIP;

/* 成员函数 */
private:
    QString getLocalIP();


protected:
    void closeEvent(QCloseEvent *event) Q_DECL_OVERRIDE;

public:
    explicit MainWindow(QWidget *parent = nullptr);

    ~MainWindow() override;

private slots:
    void onSocketStateChange(QAbstractSocket::SocketState state);

    void onSocketReadyRead();

    void on_actBindPort_triggered();
    void on_actReleaseBind_triggered();
    void on_btnSend_clicked();
    void on_btnBroadcast_clicked();
};


#endif // MAINWINDOW_H
