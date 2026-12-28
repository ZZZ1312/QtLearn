#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtSql>
#include <QDataWidgetMapper>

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

private:
    void openTable(); // 打开数据表

    void updateRecord(int recNo);
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_actOpenDB_triggered();
    void on_actInsert_triggered();
    void on_actEdit_triggered();
    void on_actDelete_triggered();
    void on_actScan_triggered();
    void on_tableView_doubleClicked(const QModelIndex &index);
};
#endif // MAINWINDOW_H
