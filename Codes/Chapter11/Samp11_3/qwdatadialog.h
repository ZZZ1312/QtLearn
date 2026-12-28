#ifndef QWDATADIALOG_H
#define QWDATADIALOG_H

#include <QDialog>
#include <QSqlRecord>

namespace Ui {
class QWDataDialog;
}

class QWDataDialog : public QDialog
{
    Q_OBJECT

private:
    Ui::QWDataDialog *ui;

    QSqlRecord mRecord; // 保存一条记录的数据

public:
    explicit QWDataDialog(QWidget *parent = nullptr);

    ~QWDataDialog();

    void setUpdateRecord(const QSqlRecord &recData);

    void setInsertRecord(const QSqlRecord &recData);

    QSqlRecord getRecordData();

private slots:
    void on_btnimportPhoto_clicked();

    void on_btnClearPhoto_clicked();
};

#endif // QWDATADIALOG_H
