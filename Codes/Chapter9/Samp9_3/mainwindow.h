#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QStandardItemModel;
class QStandardItem;

class MainWindow : public QMainWindow
{
    Q_OBJECT
private:
    Ui::MainWindow *ui;
    QStandardItemModel* theModel;
    QStandardItemModel* theSurveyModel;

private:
    void iniData(); // 初始化数据
    void surveyData(); // 统计数据

    void iniBarChart(); // 柱状图初始化
    void buildBarChart(); // 构建柱状图

    void iniPieChart(); // 饼图
    void buildPieChart();

    void iniStackedBar(); // 堆叠图
    void buildStackedBar();

    void iniPercentBar(); // 百分比柱状图
    void buildPercentBar();

    void iniScatterChart(); // 散点图
    void buildScatterChart();

private slots:
    // 三个分数列的数据发生变化，重新计算平均分
    void on_itemChanged(QStandardItem *item);

    void on_btnRefreshData_clicked();

    void on_btnRefreashPieData_clicked();

    void on_PieSliceHighlight(bool show);

    void on_btnRefreshStackBarData_clicked();

    void on_btnRefresePercentBarData_clicked();

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

};
#endif // MAINWINDOW_H
