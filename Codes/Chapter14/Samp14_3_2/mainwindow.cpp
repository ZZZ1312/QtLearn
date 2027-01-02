#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QNetworkDatagram>
#include <QHostInfo>
#include <QNetworkInterface>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , mUdpSocket(nullptr)
{
    ui->setupUi(this);

    mLabSocketState = new QLabel(this);
    mLabSocketState->setMinimumWidth(200);
    ui->statusbar->addWidget(mLabSocketState);

    QString localIP = getLocalIP();
    this->setWindowTitle(this->windowTitle() + QStringLiteral("-----本机") + localIP);

    mUdpSocket = new QUdpSocket(this);
    mUdpSocket->setSocketOption(QAbstractSocket::MulticastTtlOption, 1);

    connect(mUdpSocket, SIGNAL(stateChanged(QAbstractSocket::SocketState)),
            this, SLOT(onSocketStateChange(QAbstractSocket::SocketState)));
    onSocketStateChange(mUdpSocket->state());
    connect(mUdpSocket, SIGNAL(readyRead()),
            this, SLOT(onSocketReadyRead()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (mUdpSocket && QAbstractSocket::UnconnectedState == mUdpSocket->state())
    {
        mUdpSocket->abort();
    }
    QMainWindow::closeEvent(event);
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
            foreach (const auto &addr, addrList)
            {
                if (QAbstractSocket::IPv4Protocol == addr.protocol())
                {
                    mLocalIP = addr.toString();
                    break;
                }
            }
        }
    }

    return mLocalIP;
}


void MainWindow::onSocketStateChange(QAbstractSocket::SocketState state)
{
    QString text = QStringLiteral("当前状态:");
    switch (state)
    {
    case QAbstractSocket::UnconnectedState:
    {
        text.append(QStringLiteral("未连接"));
        break;
    }
    case QAbstractSocket::BoundState:
    {
        text.append(QStringLiteral("已连接"));
        break;
    }
    default:
        text.append(QStringLiteral("未知"));
    }
    mLabSocketState->setText(text);
}

void MainWindow::onSocketReadyRead()
{
    while (mUdpSocket && mUdpSocket->hasPendingDatagrams())
    {
        auto datagram = mUdpSocket->receiveDatagram();
        QString peer = QStringLiteral("[From %1:%2]")
                           .arg(datagram.senderAddress().toString(),
                                QString::number(datagram.senderPort()));
        ui->plainTextEdit->appendPlainText(peer + QString::fromUtf8(datagram.data()));
    }
}

void MainWindow::on_actJoin_triggered()
{
    // 加入组播
    QString IP = ui->editAddress->text();
    mGroupAddress = QHostAddress(IP);
    quint16 groupPort = ui->spinPort->value();
    if (mUdpSocket->bind(QHostAddress::AnyIPv4, groupPort, QUdpSocket::ShareAddress))
    {
        mUdpSocket->joinMulticastGroup(mGroupAddress);
        QString str = QStringLiteral("**加入组播成功\n"
                                     "**组播地址IP:%1\n"
                                     "**绑定端口:%2")
                          .arg(IP, QString::number(groupPort));
        ui->plainTextEdit->appendPlainText(str);
    }
    else
    {
        ui->plainTextEdit->appendPlainText(QStringLiteral("**绑定端口失败"));
    }

}


void MainWindow::on_actLeave_triggered()
{
    // 退出组播
    mUdpSocket->leaveMulticastGroup(mGroupAddress);
    mUdpSocket->abort();
    ui->plainTextEdit->appendPlainText(QStringLiteral("**已退出组播"));
}


void MainWindow::on_actClear_triggered()
{
    ui->plainTextEdit->clear();
}


void MainWindow::on_btnSend_clicked()
{
    quint16 groupPort = ui->spinPort->value();
    QString msg = ui->editMsg->text();
    QByteArray data = msg.toUtf8();
    mUdpSocket->writeDatagram(data, mGroupAddress, groupPort);
    ui->plainTextEdit->appendPlainText(QStringLiteral("[out]") + msg);
    ui->editMsg->clear();
    ui->editMsg->setFocus();
}

