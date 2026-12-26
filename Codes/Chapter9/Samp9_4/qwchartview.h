#ifndef QWCHARTVIEW_H
#define QWCHARTVIEW_H

#include <QtCharts/QChartView>

class QWChartView : public QChartView
{
    Q_OBJECT
private:
    QPoint beginPoint; // 选择矩形区的起点
    QPoint endPoint; // 选择矩形区的终点
protected:
    void mousePressEvent(QMouseEvent* event);

    void mouseMoveEvent(QMouseEvent *event);

    void mouseReleaseEvent(QMouseEvent *event);

    void keyPressEvent(QKeyEvent *event);

public:
    explicit QWChartView(QWidget *parent = 0);
    ~QWChartView();

signals:
    void mouseMovePoint(QPoint ponit); // 鼠标移动信号
};

#endif // QWCHARTVIEW_H
