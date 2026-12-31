#include "producerthread.h"
#include <QMutex>
#include <QWaitCondition>
#include <QRandomGenerator64>

extern QMutex mutex;
extern QWaitCondition newDataAvailable;
extern int seq;
extern int diceValue;

ProducerThread::ProducerThread(QObject *parent ):
    QThread(parent)
{
}

void ProducerThread::run()
{
    m_Stop = false;
    seq = 0;
    while(!m_Stop)
    {
        mutex.lock();
        diceValue = QRandomGenerator64::global()->bounded(1, 7);
        seq ++;
        mutex.unlock();
        newDataAvailable.wakeAll();
        msleep(500);
    }
}

void ProducerThread::stopThread()
{
    newDataAvailable.wakeAll();
    m_Stop = true;
}
