#ifndef CONSUMERTHREAD_H
#define CONSUMERTHREAD_H

#include <QThread>

class ConsumerThread : public QThread
{
    Q_OBJECT
private:
    bool m_Stop = false;

    int previousSeq;

protected:
    void run() override;

public:
    explicit ConsumerThread(QObject *parent = nullptr);

    void stopThread();

};

#endif // CONSUMERTHREAD_H
