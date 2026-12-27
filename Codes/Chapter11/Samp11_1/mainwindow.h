#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtSql>
#include <QDataWidgetMapper>

#include "qwcomboboxdelegate.h"
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
private:
    Ui::MainWindow *ui;
    QSqlDatabase db;
    QSqlTableModel *tabModel;
    QItemSelectionModel *theSelection;
    QDataWidgetMapper *dataMapper;
    QWComboBoxDelegate delegateSex;
    QWComboBoxDelegate delegateDepart;

private:
    void openTable(); // 打开数据表

    void getFieldNames(); // 获取字段名称，填充"排序字段"的comboBox

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_currentChanged(const QModelIndex& current, const QModelIndex &previous);

    void on_currentRowChanged(const QModelIndex &current, const QModelIndex& previous);

    void on_modelDataDirty();

    void on_actOpenDB_triggered();
    void on_actRecAppend_triggered();
    void on_actRecInsert_triggered();
    void on_actRecDelete_triggered();
    void on_actSubmit_triggered();
    void on_actRevert_triggered();
    void on_actScan_triggered();
    void on_actPhoto_triggered();
    void on_actPhotoClear_triggered();
    void on_comboOrder_currentIndexChanged(int index);
    void on_rbtnAsc_clicked();
    void on_rbtnDes_clicked();
    void on_rbtnFilterMale_clicked();
    void on_rbtnFilterFemale_clicked();
    void on_rbtnFilterAllGender_clicked();
};
#endif // MAINWINDOW_H
