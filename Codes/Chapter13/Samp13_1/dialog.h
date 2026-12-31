#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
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
protected:
    void closeEvent(QCloseEvent *event);

public:
    explicit Dialog(QWidget *parent = nullptr);

    ~Dialog() override;

private slots:
    void onDiceThreadStarted();

    void onDiceThreadFinished();

    void onDiceThreadNewValue(int seq, int diceValue);

    void updateButtonStatus( ButtonStatus status);
    void on_btnStart_clicked();
    void on_btnPause_clicked();
    void on_btnContinue_clicked();
    void on_btnStop_clicked();
    void on_btnClearText_clicked();
};
#endif // DIALOG_H
