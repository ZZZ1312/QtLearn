#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QTimer>

#include "dicethread.h"
QT_BEGIN_NAMESPACE
namespace Ui {
class Dialog;
}
QT_END_NAMESPACE

class Dialog : public QDialog
{

    Q_OBJECT
public:
    enum class ButtonStatus{
        DEFAULT,
        THREAD_RUNNING,
        THREAD_PAUSED
    };
private:
    Ui::Dialog *ui;

    DiceThread diceThread;

    QTimer timer;
protected:
    void closeEvent(QCloseEvent *event) override;

public:
    explicit Dialog(QWidget *parent = nullptr);

    ~Dialog() override;

private slots:
    void onDiceThreadStarted();

    void onDiceThreadFinished();

    void onDiceThreadNewValue();

    void updateButtonStatus( ButtonStatus status);
    void on_btnStart_clicked();
    void on_btnPause_clicked();
    void on_btnContinue_clicked();
    void on_btnStop_clicked();
    void on_btnClearText_clicked();
};
#endif // DIALOG_H
