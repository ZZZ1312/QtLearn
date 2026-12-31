#include "dicethread.h"
#include <QTime>
#include <QRandomGenerator64>

DiceThread::DiceThread() try:
    m_seq(0),
    m_diceValue(0),
    m_paused(true),
    m_stop(false)
{

}catch (const std::exception &e)
{

    throw e;
}


void DiceThread::run()
{
    m_stop = false; // 启动线程时令 m_stop = false;
    m_seq = 0;
    while (!m_stop)
    {
        if (!m_paused)
        {
            QMutexLocker<QMutex> locker(&mutex);
            m_diceValue = QRandomGenerator64::global()->bounded(1, 7);
            m_seq++;
        }
        msleep(500);
    }
}

void DiceThread::diceBegin()
{
    m_paused = false;
}

void DiceThread::dicePause()
{
    m_paused = true;
}

void DiceThread::stopThread()
{
    m_stop = true;
}

bool DiceThread::diceValue(int *seq, int *diceValue)
{
    if (mutex.tryLock())
    {
        *seq = m_seq;
        *diceValue = m_diceValue;
        mutex.unlock();
        return true;
    }
    else
    {
        return false;
    }
}


