#include "qwdialogpen.h"
#include "ui_qwdialogpen.h"


#include <QColorDialog>

QWDialogPen::QWDialogPen(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::QWDialogPen)
{
    ui->setupUi(this);
}



QWDialogPen::~QWDialogPen()
{
    delete ui;
}

void QWDialogPen::setPen(QPen pen)
{
    // 设置 QPen 并刷新显示界面
    m_pen = pen;

    ui->spinLineWidth->setValue(pen.width()); // 线宽

    int i = static_cast<int>(pen.style()); // 枚举类型转换为整型
    ui->comboLineStyle->setCurrentIndex(i);

    QColor color = pen.color();
    setButtonColor(color);
}

QPen QWDialogPen::getPen()
{
    // 获取设置的属性
    m_pen.setStyle(Qt::PenStyle(ui->comboLineStyle->currentIndex()));
    m_pen.setWidth(ui->spinLineWidth->value()); // 线宽
    QColor color = ui->btnColor->palette().color(QPalette::Button);
    m_pen.setColor(color);
    return m_pen;
}

QPen QWDialogPen::getPen(QPen iniPen, bool &ok)
{
    // 静态函数，获取QPen
    QWDialogPen *dlg = new QWDialogPen{};

    dlg->setPen(iniPen); // 设置初始化 QPen

    QPen pen;
    int ret = dlg->exec(); // 弹出模态对话框
    if (ret == QDialog::Accepted)
    {
        pen = dlg->getPen(); // 获取
        ok = true;
    }
    else
    {
        pen = iniPen;
        ok = false;
    }

    delete dlg;
    return pen;
}

void QWDialogPen::on_btnColor_clicked()
{
    // 显示一个调色盘
    QColorDialog *dlg = new QColorDialog(ui->btnColor->palette().color(QPalette::Button));

    int ret = dlg->exec();
    if (ret == QDialog::Accepted)
    {
        dlg->getColor();
        setButtonColor(dlg->currentColor());
    }
}

void QWDialogPen::setButtonColor(const QColor &color)
{
    ui->btnColor->setAutoFillBackground(true); // 设置颜色按钮的背景色
    QString str = QString::asprintf("background-color: rgb(%d, %d, %d);",
                                    color.red(), color.green(), color.blue());
    ui->btnColor->setStyleSheet(str);
}