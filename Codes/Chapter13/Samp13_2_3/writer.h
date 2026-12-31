#ifndef WRITER_H
#define WRITER_H

#include <QThread>
#include <QReadWriteLock>

class Writer : public QThread
{
    Q_OBJECT
public:
    int *m_Value = nullptr;
    QReadWriteLock *m_Mutex = nullptr;

public:
    explicit Writer(QObject*parent = nullptr);

    void setMember(int *value, QReadWriteLock *mutex);

protected:
    void run() override ;
};

#endif // WRITER_H
