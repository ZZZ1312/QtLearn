#include <QCoreApplication>
#include <QDebug>
#include <QTimer>
#include <QMutex>
#include <QWaitCondition>

#include "producerthread.h"
#include "consumerthread.h"

QMutex mutex;
QWaitCondition newDataAvailable;
int seq;
int diceValue;

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    ProducerThread producer;
    ConsumerThread consumer;

    producer.start();
    consumer.start();

    QTimer::singleShot(std::chrono::seconds(5), &a,[&a, &producer, &consumer](){
        qDebug() << "timeout";
        producer.stopThread();

        consumer.stopThread();

        qDebug() << "wait";
        producer.wait();
        consumer.wait();
        qDebug() << "wait success";
        a.quit();
    });



    return QCoreApplication::exec();
}
