#include "consumerthread.h"
#include <QMutex>
#include <QWaitCondition>
#include <QDebug>


extern QMutex mutex;
extern QWaitCondition newDataAvailable;
extern int seq;
extern int diceValue;


ConsumerThread::ConsumerThread(QObject *parent)
    : QThread{parent}
{}

void ConsumerThread::run()
{
    m_Stop = false;
    previousSeq = -1;
    while(!m_Stop)
    {
        mutex.lock();
        newDataAvailable.wait(&mutex);
        if (previousSeq != seq)
        {
            previousSeq = seq;
            QString str = QString::asprintf("seq:%d, diceValue: %d", seq, diceValue);
            qDebug() << str;
        }

        mutex.unlock();
    }
}

void ConsumerThread::stopThread()
{
    m_Stop = true;
}
