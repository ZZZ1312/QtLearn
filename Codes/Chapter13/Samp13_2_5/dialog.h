#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include "threaddaq.h"
#include "threadshow.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class Dialog;
}
QT_END_NAMESPACE

class Dialog : public QDialog
{
    Q_OBJECT

private:
    Ui::Dialog *ui;

    ThreadDAQ threadProducer;
    ThreadShow threadConsumer;

public:
    explicit Dialog(QWidget *parent = nullptr);
    ~Dialog() override;

private slots:
    void onThreadB_newValue(int *data, int count, int bufNo);
    void on_btnStart_clicked();
    void on_btnStop_clicked();
    void on_btnClear_clicked();
};
#endif // DIALOG_H
