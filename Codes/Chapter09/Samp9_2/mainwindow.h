#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QLineSeries;
class QValueAxis;
class QButtonGroup;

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
    QLineSeries *curSeries;             // 当前序列
    QValueAxis *curAxis;                // 当前坐标轴
    QValueAxis *axisX, *axisY;

    /* UI 组件 */
    QButtonGroup *axisRBtnGroup;        // 选择轴的按钮组

    QButtonGroup *legendRBtnGroup;      // 图例位置的按钮组

    QButtonGroup *seriesRBtnGroup;      // 选择曲线的按钮组

    QButtonGroup *pointsLabelFormatRBtnGroup; // 选择数据点标签格式的按钮组


private:
    void createChart();                 // 创建图表

    void prepareData();                 // 更新数据

    void updateFromChart();             // 从图表更新到界面

    void updateAxisData();              // 更新坐标轴信息

private slots:
    void onRadioIdClicked(int id);

    void onLegendPositionRBtnClicked(int id);

    void onSeriesRBtnClicked(int id);

    void onPointsLabelFormatRBtnClicked(int id);

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_btnSetRange_clicked();

    void on_btnSetTitle_clicked();

    void on_btnSetChartTitle_clicked();

    void on_btnSetChartTitleFont_clicked();

    void on_chkLegendVisible_checkStateChanged(const Qt::CheckState &arg1);
    void on_chkLegnedBackgroundVisible_checkStateChanged(const Qt::CheckState &arg1);
    void on_btnLegendFont_clicked();
    void on_btnLegendColor_clicked();
    void on_btnSetMargin_clicked();
    void on_comboAnimation_currentIndexChanged(int index);
    void on_comboTheme_currentIndexChanged(int index);
    void on_btnSetSeriesName_clicked();
    void on_chkSeriesVisible_checkStateChanged(const Qt::CheckState &arg1);
    void on_chkSeiresPointsVisible_checkStateChanged(const Qt::CheckState &arg1);
    void on_btnSeriesColor_clicked();
    void on_btnSeriesPen_clicked();
    void on_sliderTransparency_sliderMoved(int position);
    void on_chkPointLabelVisible_checkStateChanged(const Qt::CheckState &arg1);
    void on_btnPointLabelColor_clicked();
    void on_btnPointLabelFont_clicked();
};
#endif // MAINWINDOW_H
