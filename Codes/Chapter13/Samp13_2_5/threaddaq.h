#ifndef THREADDAQ_H
#define THREADDAQ_H

#include <QThread>


class ThreadDAQ : public QThread
{
    Q_OBJECT
private:
    bool mStop = false;

protected:
    void run() Q_DECL_OVERRIDE;

public:
    explicit ThreadDAQ(QObject *parent = nullptr);

    void stopThread();
};

#endif // THREADDAQ_H
