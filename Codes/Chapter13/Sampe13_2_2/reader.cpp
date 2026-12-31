#include "reader.h"
#include <QDebug>

Reader::Reader(int seq, QObject *parent):
    QThread{parent},
    m_seq(seq)
{
}

void Reader::setMember(int *value, QReadWriteLock *mutex)
{
    m_Mutex = mutex;
    m_Value = value;
}

void Reader::run()
{
    if (!m_Value || !m_Mutex)
    {
        return;
    }

    int count = 0;
    while (count++ < 100)
    {
        {
            QReadLocker locker(m_Mutex);
            QString str = QString::asprintf("Reader%d print: %d", m_seq, *m_Value);
            qDebug() << str;
        }
        msleep(100);
    }
}