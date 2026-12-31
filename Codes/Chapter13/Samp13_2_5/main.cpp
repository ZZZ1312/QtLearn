#include "dialog.h"
#include "threaddaq.h"
#include "threadshow.h"

#include <QApplication>
#include <QSemaphore>

const int BufferSize = 8;
int buffer1[BufferSize];
int buffer2[BufferSize];

int curBuf = 1;
int bufNo = 0;
quint8 counter = 0;

QSemaphore emptyBuf(2); // 信号量，空的缓冲区个数，初始资源数为2
QSemaphore fullBufs; // 满的缓冲区个数，初始资源为0

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Dialog w;
    w.show();
    return QApplication::exec();
}




ThreadDAQ::ThreadDAQ(QObject *parent):
    QThread{parent},
    mStop{false}
{}

void ThreadDAQ::run()
{
    mStop = false;
    bufNo = 0; // 缓冲区序号
    curBuf = 1;
    counter = 0;
    int n = emptyBuf.available();
    if (n < 2)
    {
        emptyBuf.release(2 - n);
    }
    while (!mStop)
    {
        emptyBuf.acquire(); // 获取一个空的缓冲区
        for (int i = 0; i < BufferSize; ++i)
        {
            if (curBuf == 1)
            {
                buffer1[i] = counter;
            }else
            {
                buffer2[i] = counter;
            }
            ++counter;
            msleep(50);
        }
        bufNo++;
        if (curBuf == 1)
            curBuf = 2;
        else
            curBuf = 1;
        fullBufs.release(); // 有了一个慢的缓冲区，available = 1
    }
}

void ThreadDAQ::stopThread()
{
    mStop = true;
}




ThreadShow::ThreadShow(QObject *parent):
    QThread{parent},
    mStop{false}
{}


void ThreadShow::run()
{
    mStop = false;
    int n = fullBufs.available();
    if (n > 0)
        fullBufs.acquire(n); // 将 fullBufs可用资源个数初始化为0
    while (!mStop)
    {
        fullBufs.acquire();
        int bufferData[BufferSize];
        int seq = bufNo;

        if (curBuf == 1)
        {
            for (int i = 0; i < BufferSize; ++i)
            {
                bufferData[i] = buffer2[i];
            }
        }
        else
        {
            for (int i = 0; i < BufferSize; ++i)
            {
                bufferData[i] = buffer1[i];
            }
        }
        emptyBuf.release();
        emit newValue(bufferData, BufferSize, seq);
    }
}

void ThreadShow::stopThread()
{
    mStop = true;
}
