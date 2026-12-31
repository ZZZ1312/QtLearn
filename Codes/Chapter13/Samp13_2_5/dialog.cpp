#include "dialog.h"
#include "./ui_dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);
    connect(&threadConsumer, SIGNAL(newValue(int*,int,int)),
            this, SLOT(onThreadB_newValue(int*,int,int)));
}

Dialog::~Dialog()
{
    delete ui;
}

void Dialog::onThreadB_newValue(int *data, int count, int bufNo)
{
    QString str = QString::asprintf("第 %d 个缓冲区: ", bufNo);
    for (int i = 0; i < count; ++i)
    {
        str.append(QString::asprintf("%d", data[i])).append(" ");
    }
    str.append("\n");
    ui->plainTextEdit->appendPlainText(str);
}

void Dialog::on_btnStart_clicked()
{
    // 启动线程
    threadConsumer.start();
    threadProducer.start();
}


void Dialog::on_btnStop_clicked()
{
    threadConsumer.terminate();
    threadConsumer.wait();
    threadProducer.terminate();
    threadProducer.wait();
}


void Dialog::on_btnClear_clicked()
{
    ui->plainTextEdit->clear();
}

