#ifndef QWDIALOGPEN_H
#define QWDIALOGPEN_H

#include <QDialog>
#include <QPen>

namespace Ui {
    class QWDialogPen;
}
class QPen;

class QWDialogPen : public QDialog
{
    Q_OBJECT
private:
    Ui::QWDialogPen *ui;

    QPen m_pen;                 // 成员变量


private slots:
    void on_btnColor_clicked();

private:
    void setButtonColor(const QColor& color);


public:
    explicit QWDialogPen(QWidget *parent = nullptr);

    ~QWDialogPen();

    void setPen(QPen pen); // 设置Qpen，用于对话框的界面显示

    QPen getPen(); // 获取对话框设置的 QPen 的属性

    static QPen getPen(QPen iniPen, bool &ok); // 静态函数
};

#endif // QWDIALOGPEN_H
