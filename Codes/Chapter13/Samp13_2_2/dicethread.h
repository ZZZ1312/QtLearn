#ifndef DICETHREAD_H
#define DICETHREAD_H

#include <QThread>
#include <QMutex>

class DiceThread : public QThread
{
    Q_OBJECT
private:
    QMutex mutex; // 互斥量
    int m_seq = 0;  // 掷骰子次数
    int m_diceValue; // 骰子点数
    bool m_paused;
    bool m_stop;
protected:
    void run() Q_DECL_OVERRIDE;

public:
    DiceThread();

    void diceBegin(); // 掷骰子

    void dicePause();

    void stopThread();

    bool diceValue(int *seq, int *diceValue);
};

#endif // DICETHREAD_H
