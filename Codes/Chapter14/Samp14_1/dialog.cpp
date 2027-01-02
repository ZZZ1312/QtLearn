#include "dialog.h"
#include "./ui_dialog.h"

#include <QHostInfo>
#include <QNetworkInterface>


Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);
}

Dialog::~Dialog()
{
    delete ui;
}



QString Dialog::protocolName(QAbstractSocket::NetworkLayerProtocol protocol)
{
    switch (protocol)
    {
    case QAbstractSocket::IPv4Protocol:
        return "IPv4 Protocol";
    case QAbstractSocket::IPv6Protocol:
        return "IPv6 Protocol";
    case QAbstractSocket::AnyIPProtocol:
        return "Any IP Protocol";
    default:
        return "Unknow Network Layer Protocol";
    }
}

void Dialog::on_btnClearText_clicked()
{
    ui->plainTextEdit->clear();
}


void Dialog::on_btnLocalHostIP_clicked()
{
    // QHostInfo 获取主机信息
    QString hostName = QHostInfo::localHostName(); // 本地主机名
    ui->plainTextEdit->appendPlainText(QString("本地主机名:").append(hostName).append("\n"));
    QHostInfo hostInfo = QHostInfo::fromName(hostName); // 本机IP地址

    QList<QHostAddress> addList = hostInfo.addresses(); // IP地址列表
    if (!addList.isEmpty())
    {
        for (int i = 0; i < addList.count(); ++i)
        {
            QHostAddress aHost = addList.at(i);
            bool show = ui->chkOnlyIPv4->isChecked();
            if (show)
                show = (QAbstractSocket::IPv4Protocol == aHost.protocol());
            else
                show = true;
            if (show)
            {
                ui->plainTextEdit->appendPlainText(
                    QString("协议:").append(protocolName(aHost.protocol())));
                ui->plainTextEdit->appendPlainText(
                    QString("本机IP地址:").append(aHost.toString()));
                ui->plainTextEdit->appendPlainText(
                    QString(""));
            }
        }
    }
}


void Dialog::on_btnGetIPFromDomain_clicked()
{
    // 查找主机信息
    QString hostName = ui->editDomain->text();
    ui->plainTextEdit->appendPlainText(QString("正在查找主机信息:").append(hostName));
    QHostInfo::lookupHost(hostName, this, SLOT(lookedUpHostInfo(QHostInfo)));
}


void Dialog::lookedUpHostInfo(const QHostInfo &info)
{
    // 查找主机信息的槽函数
    QList<QHostAddress> addList = info.addresses();
    if (!addList.isEmpty())
    {
        for (int i = 0; i < addList.count(); ++i)
        {
            QHostAddress aHost = addList.at(i);
            bool show = ui->chkOnlyIPv4->isChecked();
            if (show)
            {
                show = (QAbstractSocket::IPv4Protocol == aHost.protocol());
            }
            else
            {
                show = true;
            }
            if (show)
            {
                ui->plainTextEdit->appendPlainText(QString("协议:").append(protocolName(aHost.protocol())));
                ui->plainTextEdit->appendPlainText(aHost.toString());
            }
        }
    }
}


void Dialog::on_btnAllAddresses_clicked()
{
    // QNetworkInterface::allAddresses() 的使用
    QList<QHostAddress> addList = QNetworkInterface::allAddresses();
    if (!addList.isEmpty())
    {
        for (int i = 0; i < addList.count(); ++i)
        {
            QHostAddress aHost = addList.at(i);
            bool show = ui->chkOnlyIPv4->isChecked();
            if (show)
                show = (QAbstractSocket::IPv4Protocol == aHost.protocol());
            else
                show = true;
            if (show)
            {
                ui->plainTextEdit->appendPlainText(
                    QString("协议:").append(protocolName(aHost.protocol())));
                ui->plainTextEdit->appendPlainText(
                    QString("IP地址:").append(aHost.toString()));
                ui->plainTextEdit->appendPlainText(QString(""));
            }
        }
    }
}


void Dialog::on_btnAllInterfaces_clicked()
{
    // QNetworkInterface::allInterfaces() 函数的使用
    QList<QNetworkInterface> list = QNetworkInterface::allInterfaces();
    for (int i = 0; i < list.count(); ++i)
    {
        QNetworkInterface aInterface = list.at(i);
        if (!aInterface.isValid())
        {
            continue;
        }

        ui->plainTextEdit->appendPlainText(
            QString("设备名称:").append(aInterface.humanReadableName()));
        ui->plainTextEdit->appendPlainText(
            QString("硬件地址:").append(aInterface.hardwareAddress()));
        QList<QNetworkAddressEntry> entryList = aInterface.addressEntries();
        for (int j = 0; j < entryList.count(); ++j)
        {
            QNetworkAddressEntry aEntry = entryList.at(j);
            ui->plainTextEdit->appendPlainText(
                QString("\tIP 地址:").append(aEntry.ip().toString()));
            ui->plainTextEdit->appendPlainText(
                QString("\t子网掩码:").append(aEntry.netmask().toString()));
            ui->plainTextEdit->appendPlainText(
                QString("\t广播地址:").append(aEntry.broadcast().toString()));
            ui->plainTextEdit->appendPlainText(QString(""));
        }
    }
}

