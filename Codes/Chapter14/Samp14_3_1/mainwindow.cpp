#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QHostInfo>
#include <QNetworkInterface>
#include <QRandomGenerator64>
#include <QNetworkDatagram>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    labSocketState = new QLabel(QStringLiteral("Socket 状态:"));
    labSocketState->setMinimumWidth(200);
    ui->statusbar->addWidget(labSocketState);

    auto localIP = getLocalIP();
    this->setWindowTitle(this->windowTitle() + QStringLiteral("----本机IP") + localIP);
    ui->editTargetAddress->setText(localIP);

    udpSocket = new QUdpSocket(this);
    connect(udpSocket, SIGNAL(stateChanged(QAbstractSocket::SocketState)),
            this, SLOT(onSocketStateChange(QAbstractSocket::SocketState)));
    onSocketStateChange(udpSocket->state());
    connect(udpSocket, SIGNAL(readyRead()),
            this, SLOT(onSocketReadyRead()));

    ui->spinBindPort->setValue(QRandomGenerator64::global()->bounded(8000, 8081));
    ui->actBindPort->setEnabled(true);
    ui->actReleaseBind->setEnabled(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onSocketStateChange(QAbstractSocket::SocketState state)
{
    QString text = QStringLiteral("socket 状态:");
    // socket 状态变化
    switch(state)
    {
    case QAbstractSocket::UnconnectedState:
    {
        text.append(QStringLiteral("Unconnected"));
        break;
    }
    case QAbstractSocket::HostLookupState:
    {
        text.append(QStringLiteral("HostLookup"));
        break;
    }
    case QAbstractSocket::ConnectingState:
    {
        text.append(QStringLiteral("Connecting"));
        break;
    }
    case QAbstractSocket::ConnectedState:
    {
        text.append(QStringLiteral("Connected"));
        break;
    }
    case QAbstractSocket::BoundState:
    {
        text.append(QStringLiteral("Bound"));
        break;
    }
    case QAbstractSocket::ClosingState:
    {
        text.append(QStringLiteral("Closing"));
        break;
    }
    case QAbstractSocket::ListeningState:
    {
        text.append(QStringLiteral("Listening"));
        break;
    }
    default:
        text.append(QStringLiteral("Unkonw"));
    }
    labSocketState->setText(text);
}

void MainWindow::onSocketReadyRead()
{
    while (udpSocket->hasPendingDatagrams())
    {
        auto receivedDatagram = udpSocket->receiveDatagram();
        QHostAddress peerAddr = receivedDatagram.senderAddress();
        quint16 peerPort = receivedDatagram.senderPort();
        if (peerAddr.isEqual(udpSocket->localAddress()) && udpSocket->localPort() == peerPort)
        {
            continue;
        }
        auto data = receivedDatagram.data();

        QString peer = QString(QStringLiteral("[From %1:%2] ")).arg(peerAddr.toString(), QString::number(peerPort));
        if (receivedDatagram.destinationAddress().isBroadcast())
        {
            peer.prepend(QStringLiteral("[Broadcast]"));
        }
        ui->plainTextEdit->appendPlainText(peer + QString::fromUtf8(data));
    }
}

QString MainWindow::getLocalIP()
{
    if (mLocalIP.isEmpty())
    {
        auto hostName = QHostInfo::localHostName();
        auto hostInfo = QHostInfo::fromName(hostName);

        auto addrList = hostInfo.addresses();

        if (!addrList.isEmpty())
        {
            foreach (const auto &addr , addrList)
            {
                if  (QAbstractSocket::IPv4Protocol == addr.protocol())
                {
                    mLocalIP = addr.toString();
                    break;
                }
            }
        }
    }

    return mLocalIP;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (udpSocket && QAbstractSocket::UnconnectedState != udpSocket->state())
    {
        udpSocket->abort();
    }

    QMainWindow::closeEvent(event);
}
void MainWindow::on_actBindPort_triggered()
{
    // 绑定端口
    quint16 port = ui->spinBindPort->value();
    if (udpSocket->bind(port))
    {
        QString str = QStringLiteral("**已成功绑定\n**绑定端口:%1")
                          .arg(QString::number(udpSocket->localPort()));
        ui->plainTextEdit->appendPlainText(str);

        ui->actReleaseBind->setEnabled(true);
        ui->actBindPort->setEnabled(false);
    }else
    {
        QString str = QStringLiteral("**绑定失败**\n**失败原因:%1")
                          .arg(udpSocket->errorString());
    }

}


void MainWindow::on_actReleaseBind_triggered()
{
    // 解除绑定
    udpSocket->close();
    ui->actBindPort->setEnabled(true);
    ui->actReleaseBind->setEnabled(false);
    ui->plainTextEdit->appendPlainText(QStringLiteral("**已解除绑定"));
}


void MainWindow::on_btnSend_clicked()
{
    // 发送消息
    QString targetIP = ui->editTargetAddress->text();
    QHostAddress targetAddr(targetIP);
    quint16 targetPort = ui->spinTargetPort->value();
    QString msg = ui->editMessage->text();
    QByteArray data = msg.toUtf8();
    udpSocket->writeDatagram(data, targetAddr,targetPort);
    ui->plainTextEdit->appendPlainText(QStringLiteral("[out]") + msg);
    ui->editMessage->clear();
    ui->editMessage->setFocus();
}


void MainWindow::on_btnBroadcast_clicked()
{
    // 广播消息
    quint16 targetPort = ui->spinTargetPort->value();
    QString msg = ui->editMessage->text();
    QByteArray str = msg.toUtf8();
    udpSocket->writeDatagram(str, QHostAddress::Broadcast, targetPort);
    ui->plainTextEdit->appendPlainText(QStringLiteral("[broadcast]")+msg);
    ui->editMessage->clear();
    ui->editMessage->setFocus();
}

