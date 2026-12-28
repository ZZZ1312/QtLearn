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
    QSqlQueryModel *qryModel;
    QItemSelectionModel *theSelection;
    QDataWidgetMapper *dataMapper;
    QWComboBoxDelegate delegateSex;
    QWComboBoxDelegate delegateDepart;

private:
    void openTable(); // 打开数据表
    void refreshTableView(); // 移动记录时刷新TableView的当前行
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_currentRowChanged(const QModelIndex &current, const QModelIndex& previous);

    void on_actOpenDB_triggered();


    void on_actFirstRec_triggered();
    void on_actPrevious_triggered();
    void on_actNextRec_triggered();
    void on_actTailRec_triggered();
};
#endif // MAINWINDOW_H
