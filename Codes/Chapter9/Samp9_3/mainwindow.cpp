#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QStandardItemModel>
#include <QStandardItem>
#include <QRandomGenerator64>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QBarSet>
#include <QLineSeries>
#include <QBarSeries>
#include <QBarCategoryAxis>
#include <QValueAxis>
#include <QPushButton>
#include <QPieSeries>

#include "universaldata.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    ,theModel(nullptr)
{
    ui->setupUi(this);

    theModel = new QStandardItemModel(iniDataRowCount, fixedColumnCount, this);
    theSurveyModel = new QStandardItemModel(this);

    iniData();
    surveyData();

    // 数据模块的 itemChanged 信号与自定义的槽函数关联，用于自动计算平均分
    connect(theModel, SIGNAL(itemChanged(QStandardItem*)),
            this, SLOT(on_itemChanged(QStandardItem*)));

    ui->tableView->setModel(theModel);
    ui->treeView->setModel(theSurveyModel);

    iniBarChart();
    buildBarChart();
    iniPieChart();
    iniStackedBar();
    iniPercentBar();
    iniScatterChart();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::iniData()
{
    // 数据初始化
    QStringList headerList;
    headerList << "姓名" << "数学" << "语文" << "英语" << "平均分";
    theModel->setHorizontalHeaderLabels(headerList); // 设置表头文字

    for (int i = 0; i < theModel->rowCount(); ++i)
    {
        QString studName = QString::asprintf("学生%2d", i+1);
        QStandardItem *aItem = new QStandardItem(studName);
        aItem->setTextAlignment(Qt::AlignHCenter);
        theModel->setItem(i, colNoName, aItem);
        qreal avgScore = 0.0;
        for (int j = colNoMath; j <= colNoEnglish; ++j)
        {
            int random = QRandomGenerator64::global()->bounded(0,50);
            qreal score = 50.0 + static_cast<qreal>(random);
            avgScore += score;
            aItem = new QStandardItem(QString::asprintf("%.0f", score));
            aItem->setTextAlignment(Qt::AlignHCenter);
            theModel->setItem(i,j, aItem);
        }
        aItem = new QStandardItem(QString::asprintf("%.1f", avgScore / 3));
        aItem->setTextAlignment(Qt::AlignHCenter);
        aItem->setFlags(aItem->flags() & (!Qt::ItemIsEditable)); // 不允许编辑
        theModel->setItem(i, colNoAverage, aItem);
    }
}

void MainWindow::surveyData()
{
    QStringList headerList;
    headerList << "分数段" << "数学" << "语文" << "英语";
    theSurveyModel->setHorizontalHeaderLabels(headerList);
    QStringList scoreLevels;
    scoreLevels << "60分以下" << "60-69分" << "70-79分" << "80-89分" << "90分以上";
    QVector<QVector<int>> survey(scoreLevels.size(), QVector<int>(3, 0));

    for (int i = 0; i < theModel->rowCount(); ++i)
    {
        int target = 0;
        for (int j = colNoMath; j <= colNoEnglish; ++j)
        {
            int score = theModel->item(i,j)->text().toInt();
            if (score < 60)
            {
                target = 0;
            }else if (score >= 60 && score < 70)
            {
                target = 1;
            }else if (score >= 70 && score < 80)
            {
                target = 2;
            }
            else if (score >= 80 && score < 90)
            {
                target = 3;
            }else if (score >= 90)
            {
                target = 4;
            }
            survey[target][j - 1] += 1;
        }
    }

    auto root = theSurveyModel->invisibleRootItem();
    for (int i = 0; i < scoreLevels.size(); ++i)
    {
        QList<QStandardItem*> row;
        row << new QStandardItem(scoreLevels[i]);
        for (int j = 0; j < 3; ++j)
        {
            row << new QStandardItem(QString::asprintf("%d",survey[i][j]));
        }
        root->appendRow(row);
    }

}

void MainWindow::iniBarChart()
{
    // 柱状图初始化
    QChart *chart = new QChart{};
    chart->setTitle("Barchart 演示");
    chart->setAnimationDuration(QChart::SeriesAnimations);

    QChartView *curView = ui->barChartView;
    curView->setChart(chart);
    curView->setRenderHint(QPainter::Antialiasing);
    buildBarChart();
}

void MainWindow::buildBarChart()
{
    // 构造柱状图

    QChartView *curView = ui->barChartView;
    QChart *chart = curView->chart();

    chart->removeAllSeries();

    auto horizontalAxes = chart->axes(Qt::Horizontal);
    for (const auto &axis : horizontalAxes)
    {
        chart->removeAxis(axis);
    }

    auto verticalAxes = chart->axes(Qt::Vertical);
    for (const auto &axis : verticalAxes)
    {
        chart->removeAxis(axis);
    }

    // 创建 3 个 QBarSet 数据集，从数据模型的表头获取 Name
    QBarSet *setMath = new QBarSet(theModel->horizontalHeaderItem(colNoMath)->text());
    QBarSet *setChinese = new QBarSet(theModel->horizontalHeaderItem(colNoChinese)->text());
    QBarSet *setEnglish = new QBarSet(theModel->horizontalHeaderItem(colNoEnglish)->text());
    QLineSeries *line = new QLineSeries{};
    line->setName(theModel->horizontalHeaderItem(colNoAverage)->text());

    QPen pen;
    pen.setColor(Qt::red);
    pen.setWidth(2);
    line->setPen(pen);

    for (int i = 0; i < theModel->rowCount(); ++i)
    {
        // 从数据模型获取数据
        setMath->append(theModel->item(i, colNoMath)->text().toInt());
        setChinese->append(theModel->item(i, colNoChinese)->text().toInt());
        setEnglish->append(theModel->item(i, colNoEnglish)->text().toInt());
        line->append(QPointF(i, theModel->item(i, colNoAverage)->text().toFloat()));
    }

    // 创建一个柱状图序列 QBarSeries，并添加3个数据集
    QBarSeries *series = new QBarSeries{};
    series->append(setMath);
    series->append(setChinese);
    series->append(setEnglish);

    chart->addSeries(series); // 添加柱状图序列
    chart->addSeries(line);// 添加折线图序列

    // 用于横坐标的字符串序列（即学生姓名）
    QStringList categories;
    for (int i = 0; i < theModel->rowCount(); ++i)
    {
        categories << theModel->item(i, colNoName)->text();
    }
    // 用于柱状图的横坐标轴
    QBarCategoryAxis *axisX = new QBarCategoryAxis{};
    axisX->append(categories);
    axisX->setRange(categories.at(0), categories.at(categories.count() -1));

    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);
    line->attachAxis(axisX);


    // 数值型坐标轴作为纵坐标轴
    QValueAxis *axisY = new QValueAxis{};
    axisY->setRange(0, 100);
    axisY->setTitleText("分数");
    axisY->setTickCount(6);
    axisY->setLabelFormat("%.0f");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);
    line->attachAxis(axisY);

    chart->legend()->setVisible(true); // 显示图例
    chart->legend()->setAlignment(Qt::AlignBottom);

    line->setPointLabelsVisible(true);
    line->setPointLabelsFormat(QString::asprintf("@yPoint"));
}

void MainWindow::iniPieChart()
{
    QChart *chart = new QChart{};
    chart->setTitle("PieChart 演示");
    chart->setAnimationDuration(QChart::SeriesAnimations);

    ui->pieChartView->setChart(chart);
    ui->pieChartView->setRenderHint(QPainter::Antialiasing);

    QStringList categories;
    for (int i = colNoMath; i <= colNoEnglish; ++i)
    {
        categories << theModel->horizontalHeaderItem(i)->text();
    }
    ui->comboPieDataCategories->addItems(categories);

    ui->spinHoleSize->setValue(0.2);
    ui->spinPieSize->setValue(0.7);

    // TODO: 添加Pie图的主题选择
    buildPieChart();
}

void MainWindow::buildPieChart()
{
    // 绘制饼图
    QChart *chart = ui->pieChartView->chart();
    chart->removeAllSeries();
    int colNo = 1+ui->comboPieDataCategories->currentIndex();
    QPieSeries *series = new QPieSeries{};
    series->setHoleSize(ui->spinHoleSize->value()); // 饼图中间空心的大小
    auto root = theSurveyModel->invisibleRootItem();

    for (int i = 0; i < root->rowCount(); ++i)
    {
        QModelIndex labelIndex = theSurveyModel->index(i, 0, root->index());
        auto label =  theSurveyModel->data(labelIndex).toString();
        QModelIndex valueIndex = theSurveyModel->index(i, colNo, root->index());
        auto value = theSurveyModel->data(valueIndex).toInt();
        series->append(label, value);
    }

    QPieSlice *slice; // 饼图分块
    for (int i = 0; i < root->rowCount(); ++i)
    {
        slice = series->slices().at(i); // 获取分块
        slice->setLabel(slice->label() + QString::asprintf(": %.0f 人, %.1f%%",
                                                           slice->value(), slice->percentage() * 100));
        if (qFuzzyIsNull(slice->value()) || slice->percentage() < 0.01) { // 值≈0 或占比<1%
            slice->setLabelVisible(false);
        }else
        {

            slice->setLabelVisible(true);
        }
        connect(slice, SIGNAL(hovered(bool)),
                this, SLOT(on_PieSliceHighlight(bool)));
    }

    slice->setExploded(true);
    chart->addSeries(series);
    chart->setTitle("Piechart----"+ui->comboPieDataCategories->currentText());
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignRight);
}

void MainWindow::iniStackedBar()
{

}

void MainWindow::buildStackedBar()
{

}

void MainWindow::iniPercentBar()
{

}

void MainWindow::builPercentBar()
{

}

void MainWindow::iniScatterChart()
{

}

void MainWindow::buildScatterChart()
{

}

void MainWindow::on_itemChanged(QStandardItem *item)
{
    if (item->column() < colNoMath || (item->column()>colNoEnglish))
    {
        return;
    }
    int rowNo = item->row();
    qreal avg = 0.0;
    QStandardItem *aItem;
    for (int i = colNoMath; i <= colNoEnglish; ++i)
    {
        //获取三个分数的和
        aItem = theModel->item(rowNo, i);
        avg += aItem->text().toDouble();
    }
    avg = avg /3;
    aItem = theModel->item(rowNo, colNoAverage);
    aItem->setText(QString::asprintf("%.1f", avg));
}

void MainWindow::on_btnRefreshData_clicked()
{
    buildBarChart();
}


void MainWindow::on_btnRefreashPieData_clicked()
{
    buildPieChart();
}

void MainWindow::on_PieSliceHighlight(bool show)
{
    // 鼠标移入、移出时发射 hovered()信号，动态设置exploded效果
    QPieSlice *slice = qobject_cast<QPieSlice*>(sender());
    if (slice)
    {
        slice->setExploded(show);
    }
}

