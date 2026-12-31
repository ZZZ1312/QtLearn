#include "writer.h"
#include <QDebug>

Writer::Writer(QObject *parent)
    : QThread{parent}
{

}

void Writer::run()
{
    if (!m_Value || !m_Mutex)
    {
        return;
    }

    int count = 0;
    while (count++ < 100)
    {
        {
            QWriteLocker locker(m_Mutex);
            *m_Value = *m_Value + 1;
            QString str = QString::asprintf("count: %d, write: %d", count, *m_Value);
            qDebug() << str;
        }
        msleep(500);
    }
}

void Writer::setMember(int *value, QReadWriteLock *mutex)
{
    m_Mutex = mutex;
    m_Value = value;
}
