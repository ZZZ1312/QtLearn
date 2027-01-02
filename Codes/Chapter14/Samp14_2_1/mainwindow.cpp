#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QHostInfo>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , tcpServer(nullptr)
    , tcpSocket(nullptr)
{
    ui->setupUi(this);

    labListen = new QLabel("监听状态:");
    labListen->setMinimumWidth(150);
    ui->statusBar->addWidget(labListen);

    labSocketState = new QLabel("Socket 状态:");
    labSocketState->setMidLineWidth(200);
    ui->statusBar->addWidget(labSocketState);

    QString localIP = getLocalIP(); // 获取本机IP
    this->setWindowTitle(this->windowTitle() + "-----本机 IP:"+ localIP);
    ui->editAddress->setText(localIP);
    tcpServer = new QTcpServer(this);
    connect(tcpServer,SIGNAL(newConnection()),
            this,SLOT(onNewConnection()));

    ui->actBeginListen->setEnabled(true);
    ui->actStopListen->setEnabled(false);

    ui->spinPort->setValue(8080);
}

MainWindow::~MainWindow()
{
    delete ui;
}

QString MainWindow::getLocalIP()
{
    // 获取 本机 IPv4 地址
    QString hostName = QHostInfo::localHostName(); // 本地主机名
    QHostInfo hostInfo = QHostInfo::fromName(hostName);
    QString localIP = "";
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
    on_actStopListen_triggered();
    if (tcpSocket)
    {
        tcpSocket->abort();
    }
}

void MainWindow::on_actBeginListen_triggered()
{
    // 开始监听
    QString IP = ui->editAddress->text();
    quint16 port = ui->spinPort->value();
    QHostAddress addr(IP);
    tcpServer->listen(addr, port);
    ui->plainTextEdit->appendPlainText("开始监听");
    ui->plainTextEdit->appendPlainText(QString("服务器地址:")
                                       .append(tcpServer->serverAddress().toString()));
    ui->plainTextEdit->appendPlainText(QString("服务器端口:")
                                           .append(
                                               QString::number(
                                                   tcpServer->serverPort())));
    ui->actBeginListen->setEnabled(false);
    ui->actStopListen->setEnabled(true);
    labListen->setText("监听状态: 正在监听");
}


void MainWindow::on_actStopListen_triggered()
{
    if (tcpServer->isListening())
    {
        tcpServer->close();
        ui->actStopListen->setEnabled(false);
        ui->actBeginListen->setEnabled(true);
        labListen->setText(QStringLiteral("监听状态: 已停止监听"));
    }
    if (tcpSocket && tcpSocket->state() != QAbstractSocket::UnconnectedState)
    {
        tcpSocket->disconnectFromHost();
        tcpSocket = nullptr;
    }
}


void MainWindow::on_actClear_triggered()
{
    ui->plainTextEdit->clear();
}

void MainWindow::onNewConnection()
{
    tcpSocket = tcpServer->nextPendingConnection();
    connect(tcpSocket, SIGNAL(connected()), this, SLOT(onClientConnected()));
    onClientConnected();
    connect(tcpSocket, SIGNAL(disconnected()), this, SLOT(onClientDisconnected()));
    connect(tcpSocket, SIGNAL(stateChanged(QAbstractSocket::SocketState)),
            this, SLOT(onSocketStateChange(QAbstractSocket::SocketState)));
    onSocketStateChange(tcpSocket->state());
    connect(tcpSocket, SIGNAL(readyRead()), this, SLOT(onSocketReadyRead()));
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

void MainWindow::onClientConnected()
{
    ui->plainTextEdit->appendPlainText("client socket connected");
    QString str = QStringLiteral("peer address: %1\npeer port: %2")
                    .arg(tcpSocket->peerAddress().toString())
                    .arg(tcpSocket->peerPort());
    ui->plainTextEdit->appendPlainText(str);
}

void MainWindow::onClientDisconnected()
{
    ui->plainTextEdit->appendPlainText(
        QStringLiteral("client socket disconnected"));
    tcpSocket->deleteLater();
    tcpSocket = nullptr;
}

void MainWindow::onSocketReadyRead()
{
    while (tcpSocket->canReadLine())
    {
        ui->plainTextEdit->appendPlainText(QStringLiteral("[in]") + tcpSocket->readLine());
    }
}


void MainWindow::on_btnSend_clicked()
{
    // 发送一行字符串，以换行符结束
    QString msg = ui->editMessage->text();
    ui->plainTextEdit->appendPlainText(QStringLiteral("[out]") + msg);
    ui->editMessage->clear();
    ui->editMessage->setFocus();

    QByteArray data = msg.toUtf8();
    data.append("\n");
    tcpSocket->write(data);

}

