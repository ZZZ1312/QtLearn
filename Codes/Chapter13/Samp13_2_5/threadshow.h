#ifndef THREADSHOW_H
#define THREADSHOW_H

#include <QThread>

class ThreadShow : public QThread
{
    Q_OBJECT
private:
    bool mStop;

protected:
    void run() Q_DECL_OVERRIDE;

public:
    explicit ThreadShow(QObject *parent = nullptr);

    void stopThread();

signals:
    void newValue(int *data, int count, int seq);
};

#endif // THREADSHOW_H
