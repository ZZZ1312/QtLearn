#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QLabel>
#include <QRandomGenerator64>
#include <QSplineSeries>
#include <QValueAxis>
#include <QLegendMarker>
#include <QScatterSeries>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setCentralWidget(ui->chartView);
    labXYValue = new QLabel("X = , Y = ");
    labXYValue->setMinimumWidth(200);
    ui->statusbar->addWidget(labXYValue);
    createChart();
    prepareData();
    QObject::connect(ui->chartView, SIGNAL(mouseMovePoint(QPoint)),
                     this, SLOT(on_mouseMovePoint(QPoint)));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_LegendMarkerClicked()
{
    QLegendMarker* marker = qobject_cast<QLegendMarker*>(sender());
    if (marker->type() == QLegendMarker::LegendMarkerTypeXY)
    {
        marker->series()->setVisible(!marker->series()->isVisible());
        marker->setVisible(true);
    }
}

void MainWindow::on_mouseMovePoint(QPoint point)
{
    // 鼠标移动响应
    QPointF pt = ui->chartView->chart()->mapToValue(point); // 转变为图表的数值
    labXYValue->setText(QString::asprintf("X=%.1f, Y=%.2f", pt.x(), pt.y()));
}

void MainWindow::on_actionZoomReset_triggered()
{
    ui->chartView->chart()->zoomReset();
}

void MainWindow::on_actionZoomIn_triggered()
{
    ui->chartView->chart()->zoom(1.2);
}

void MainWindow::on_actionZoomOut_triggered()
{
    ui->chartView->chart()->zoom(0.8);
}

void MainWindow::createChart()
{
    QChart *chart = new QChart{};
    ui->chartView->setChart(chart);
}

void MainWindow::prepareData()
{
    auto chart = ui->chartView->chart();

    QSplineSeries *series0 = new QSplineSeries{};
    QSplineSeries *series1 = new QSplineSeries{};

    series0->setName("曲线1");
    series1->setName("曲线2");

    QPen pen;
    pen.setColor(Qt::green);
    pen.setWidth(2);
    series0->setPen(pen);
    pen.setColor(Qt::red);
    series1->setPen(pen);

    chart->addSeries(series0);
    chart->addSeries(series1);

    for (int i = 0; i < 30; ++i)
    {
        int value = 5 + QRandomGenerator64::global()->bounded(-5, 5);
        series0->append(i, value);

        int value1 = 6 + QRandomGenerator64::global()->bounded(-6, 4);
        series1->append(i, value1);
    }

    QValueAxis *axisX = new QValueAxis{};
    axisX->setRange(10, 20);

    QValueAxis *axisY = new QValueAxis{};
    axisY->setRange(-5, 12);

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);

    series0->attachAxis(axisX);
    series0->attachAxis(axisY);

    series1->attachAxis(axisX);
    series1->attachAxis(axisY);

    foreach(QLegendMarker* marker , chart->legend()->markers())
    {
        connect(marker, SIGNAL(clicked()),
                this, SLOT(on_LegendMarkerClicked()));
    }
}