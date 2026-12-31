#include "dicethread.h"
#include <QTime>
#include <QRandomGenerator64>

DiceThread::DiceThread()
    :m_seq(0),
    m_diceValue(0),
    m_paused(true),
    m_stop(false)
{

}

void DiceThread::run()
{
    m_stop = false; // 启动线程时令 m_stop = false;
    m_seq = 0;
    while (!m_stop)
    {
        if (!m_paused)
        {
            mutex.lock();
            m_diceValue = QRandomGenerator64::global()->bounded(1, 7);
            m_seq++;
            mutex.unlock();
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
        *diceValue= m_diceValue;
        mutex.unlock();
        return true;
    }
    else
    {
        return false;
    }
}


