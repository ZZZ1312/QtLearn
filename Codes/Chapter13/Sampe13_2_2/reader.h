#ifndef READER_H
#define READER_H

#include <QThread>
#include <QReadWriteLock>

class Reader : public QThread
{
    Q_OBJECT
public:
    int *m_Value = nullptr;
    QReadWriteLock *m_Mutex = nullptr;
    int m_seq;

public:
    explicit Reader(int seq, QObject *parent = nullptr);

    void setMember(int *value, QReadWriteLock *mutex);



protected:
    void run() override;


};

#endif // READER_H
