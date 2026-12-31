#ifndef PRODUCERTHREAD_H
#define PRODUCERTHREAD_H

#include <QThread>

class ProducerThread : public QThread
{
    Q_OBJECT
private:
    bool m_Stop= false;

protected:
    void run() override;

public:
    ProducerThread(QObject *parent = nullptr);

    void stopThread();
};

#endif // PRODUCERTHREAD_H
