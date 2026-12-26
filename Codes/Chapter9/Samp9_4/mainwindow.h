#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT
private:
    Ui::MainWindow *ui;

    QLabel *labXYValue; // 状态栏显示文字标签

private:
    void createChart(); // 创建图表

    void prepareData(); // 准备数据

public:
    explicit MainWindow(QWidget *parent = nullptr);

    ~MainWindow() override;

private slots:
    void on_LegendMarkerClicked(); // 图例单击槽函数，自定义槽函数

    void on_mouseMovePoint(QPoint point); // 鼠标移动事件，自定义槽函数

    void on_actionZoomReset_triggered(); // 工具栏按钮，原始大小

    void on_actionZoomIn_triggered(); // 工具栏按钮，放大

    void on_actionZoomOut_triggered(); // 工具栏按钮，缩小
};
#endif // MAINWINDOW_H
