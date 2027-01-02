#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QHostInfo>

MainWindow::MainWindow(QWidget *parent):
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    tcpClient(nullptr)
{
    ui->setupUi(this);

    tcpClient = new QTcpSocket(this);  // 创建 socket 变量
    labSocketState = new QLabel(QStringLiteral("Socket 状态:"));
    labSocketState->setMinimumWidth(250);
    ui->statusbar->addWidget(labSocketState);

    QString localIP = getLocalIP();
    this->setWindowTitle(this->windowTitle() + QStringLiteral("----本机IP:")+localIP);
    ui->editAddress->setText(localIP);


    connect(tcpClient, SIGNAL(connected()), this, SLOT(onConnected()));
    connect(tcpClient, SIGNAL(disconnected()), this, SLOT(onDisconnected()));
    connect(tcpClient, SIGNAL(stateChanged(QAbstractSocket::SocketState)),
            this, SLOT(onSocketStateChange(QAbstractSocket::SocketState)));
    connect(tcpClient, SIGNAL(readyRead()),this, SLOT(onSocketReadyRead()));

    ui->spinPort->setValue(8080);
}

MainWindow::~MainWindow()
{
    delete ui;
}

QString MainWindow::getLocalIP()
{
    QString hostName = QHostInfo::localHostName();
    QHostInfo hostInfo = QHostInfo::fromName(hostName);
    QString localIP;
    QList<QHostAddress> addList = hostInfo.addresses();
    if (!addList.isEmpty())
    {
        for (int i = 0; i < addList.count(); ++i)
        {
            QHostAddress aHost = addList.at(i);
            if (QAbstractSocket::IPv4Protocol == aHost.protocol())
            {
                localIP = aHost.toString();
                break;
            }
        }
    }
    return localIP;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (tcpClient && QAbstractSocket::UnconnectedState != tcpClient->state() )
    {
        tcpClient->abort();
    }
}


void MainWindow::onConnected()
{
    QString str = QStringLiteral("已连接到服务器\npeer address: %1\npeer port:%2")
        .arg(tcpClient->peerAddress().toString(), QString::number(tcpClient->peerPort()));
    ui->plainTextEdit->appendPlainText(str);
}

void MainWindow::onDisconnected()
{
    QString str = QStringLiteral("断开连接");
    ui->plainTextEdit->appendPlainText(str);
}

void MainWindow::onSocketStateChange(QAbstractSocket::SocketState socketState)
{
    QString text = QStringLiteral("socket 状态:");
    // socket 状态变化
    switch(socketState)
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

void MainWindow::onSocketErrorOccurred(QAbstractSocket::SocketError error)
{
    QString str = QStringLiteral("error occurred:\n\terror:%1\n\tdescription:%2")
        .arg(QString::number(error), tcpClient->errorString());
    ui->plainTextEdit->appendPlainText(str);
}

void MainWindow::onSocketReadyRead()
{
    while(tcpClient && tcpClient->canReadLine())
    {
        ui->plainTextEdit->appendPlainText(QStringLiteral("[in]")+tcpClient->readLine());
    }
}

void MainWindow::on_actConnect_triggered()
{
    // 连接到服务器
    QString addr  = ui->editAddress->text();
    quint16 port = ui->spinPort->value();
    tcpClient->connectToHost(addr, port);

}


void MainWindow::on_actDisconnect_triggered()
{
    // 断开连接
    if (tcpClient && tcpClient->state() == QAbstractSocket::ConnectedState)
    {
        tcpClient->disconnectFromHost();
    }
}


void MainWindow::on_actClear_triggered()
{
    ui->plainTextEdit->clear();
}


void MainWindow::on_btnSend_clicked()
{
    QString msg = ui->editMessage->text();
    ui->plainTextEdit->appendPlainText(QStringLiteral("[out]") + msg);
    ui->editMessage->clear();
    ui->editMessage->setFocus();

    QByteArray data = msg.toUtf8();
    data.append("\n");
    tcpClient->write(data);
}

