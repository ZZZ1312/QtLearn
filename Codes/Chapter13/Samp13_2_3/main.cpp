#include <QCoreApplication>
#include <QMutex>
#include <QThread>
#include <QReadWriteLock>
#include <QDebug>
#include "writer.h"
#include "reader.h"

int main(int argc, char *argv[])
{    
    QCoreApplication a(argc, argv);
    int value = 0;
    QReadWriteLock lock;
    Writer writer;
    writer.setMember(&value, &lock);

    Reader reader1(1), reader2(2);
    reader1.setMember(&value, &lock);
    reader2.setMember(&value, &lock);

    writer.start();
    reader1.start();
    reader2.start();

    writer.wait();
    reader1.wait();
    reader2.wait();
    return QCoreApplication::exec();
}
