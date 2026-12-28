#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlRelationalTableModel>
#include <QItemSelectionModel>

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
    QSqlRelationalTableModel *tabModel;
    QItemSelectionModel *theSelection;

private:
    void openTable();

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
private slots:
    void on_currentChanged(const QModelIndex &current, const QModelIndex &previous);
    void on_actOpenDB_triggered();
    void on_actFieldList_triggered();
    void on_actSave_triggered();
    void on_actRevert_triggered();
};
#endif // MAINWINDOW_H
