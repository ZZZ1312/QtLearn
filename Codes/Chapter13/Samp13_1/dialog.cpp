#include "dialog.h"
#include "./ui_dialog.h"



Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);
    ui->labThreadStatus->clear();
    connect(&diceThread, SIGNAL(started()),this, SLOT(onDiceThreadStarted()));
    connect(&diceThread, SIGNAL(finished()), this, SLOT(onDiceThreadFinished()));
    connect(&diceThread, SIGNAL(newValue(int,int)), this, SLOT(onDiceThreadNewValue(int,int)));

    updateButtonStatus(ButtonStatus::DEFAULT);
}

Dialog::~Dialog()
{
    delete ui;
}
void Dialog::closeEvent(QCloseEvent *event)
{
    if (diceThread.isRunning())
    {
        diceThread.stopThread();
        diceThread.wait();
    }
    event->accept();
}

void Dialog::onDiceThreadStarted()
{
    // 线程的 started() 信号的响应槽函数
    ui->labThreadStatus->setText("Thread状态： started");
}

void Dialog::onDiceThreadFinished()
{
    ui->labThreadStatus->setText("Thread状态：finished");
}

void Dialog::onDiceThreadNewValue(int seq, int diceValue)
{
    QString str = QString::asprintf("第%d次掷骰子，点数为:%d", seq, diceValue);
    ui->plainTextEdit->appendPlainText(str);
}

void Dialog::updateButtonStatus( ButtonStatus status)
{
    bool start = false;
    bool resume = false;
    bool paused = false;
    bool stop = false;

    switch (status)
    {
    case ButtonStatus::DEFAULT: start = true; break;
    case ButtonStatus::THREAD_RUNNING:
        paused = true;
        stop = true;
        break;
    case ButtonStatus::THREAD_PAUSED:
        resume = true;
        stop = true;
    }

    ui->btnStart->setEnabled(start);
    ui->btnContinue->setEnabled(resume);
    ui->btnPause->setEnabled(paused);
    ui->btnStop->setEnabled(stop);
}

void Dialog::on_btnStart_clicked()
{
    diceThread.start();
    diceThread.diceBegin();
    updateButtonStatus(ButtonStatus::THREAD_RUNNING);
}


void Dialog::on_btnPause_clicked()
{
    diceThread.dicePause();
    updateButtonStatus(ButtonStatus::THREAD_PAUSED);
}


void Dialog::on_btnContinue_clicked()
{
    diceThread.diceBegin();
    updateButtonStatus(ButtonStatus::THREAD_RUNNING);
}


void Dialog::on_btnStop_clicked()
{
    diceThread.stopThread();
    diceThread.wait();
    updateButtonStatus(ButtonStatus::DEFAULT);
}


void Dialog::on_btnClearText_clicked()
{
    ui->plainTextEdit->clear();
}

