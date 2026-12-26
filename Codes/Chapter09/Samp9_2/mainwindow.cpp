#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "qwdialogpen.h"

#include <QLineSeries>
#include <QValueAxis>
#include <QRandomGenerator64>
#include <QButtonGroup>
#include <QMessageBox>
#include <QFontDialog>
#include <QColorDialog>

#include <QLegendMarker>

#include <QTableWidget>
#include <QHeaderView>
#include <QDialogButtonBox>
#include <QVBoxLayout>
#include <QMessageBox>



static const int RBTN_X_ID = 0;
static const int RBTN_Y_ID = 1;

static const int RBTN_LEFT_LEGEND = 0;
static const int RBTN_RIGHT_LEGEND = 1;
static const int RBTN_TOP_LEGEND = 2;
static const int RBTN_BOTTOM_LEGEND = 3;

static const int RBTN_SIN_SERIES = 0;
static const int RBTN_COS_SERIES = 1;

static const int RBTN_FORMAT1 = 0;
static const int RBTN_FORMAT2 = 1;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , curSeries(nullptr)
{
    ui->setupUi(this);

    axisRBtnGroup = new QButtonGroup{this};
    axisRBtnGroup->addButton(ui->rBtnX, RBTN_X_ID);
    axisRBtnGroup->addButton(ui->rBtnY, RBTN_Y_ID);
    connect(axisRBtnGroup, &QButtonGroup::idClicked,
            this, &MainWindow::onRadioIdClicked);

    legendRBtnGroup = new QButtonGroup{this};
    legendRBtnGroup->addButton(ui->rBtnRightLegend, RBTN_RIGHT_LEGEND);
    legendRBtnGroup->addButton(ui->rbtnLeftLegend, RBTN_LEFT_LEGEND);
    legendRBtnGroup->addButton(ui->rbtnTopLegend, RBTN_TOP_LEGEND);
    legendRBtnGroup->addButton(ui->rbtnBottomLegend, RBTN_BOTTOM_LEGEND);
    connect(legendRBtnGroup, &QButtonGroup::idClicked,
            this, &MainWindow::onLegendPositionRBtnClicked);

    seriesRBtnGroup = new QButtonGroup{this};
    seriesRBtnGroup->addButton(ui->rbtnSinSeries, RBTN_SIN_SERIES);
    seriesRBtnGroup->addButton(ui->rbtnCosSeries, RBTN_COS_SERIES);
    connect(seriesRBtnGroup, &QButtonGroup::idClicked,
            this, &MainWindow::onSeriesRBtnClicked);

    pointsLabelFormatRBtnGroup = new QButtonGroup{this};
    pointsLabelFormatRBtnGroup->addButton(ui->rBtnPointLabelFormat1, RBTN_FORMAT1);
    pointsLabelFormatRBtnGroup->addButton(ui->rBtnPointLabelFormat2, RBTN_FORMAT2);
    connect(pointsLabelFormatRBtnGroup, &QButtonGroup::idClicked,
            this, &MainWindow::onPointsLabelFormatRBtnClicked);



    ui->comboAnimation->addItem(tr("无动画"), QVariant::fromValue(QChart::NoAnimation));
    ui->comboAnimation->addItem(tr("网格轴动画"),QVariant::fromValue(QChart::GridAxisAnimations));
    ui->comboAnimation->addItem(tr("系列动画"), QVariant::fromValue(QChart::SeriesAnimations));
    ui->comboAnimation->addItem(tr("全部动画"), QVariant::fromValue(QChart::AllAnimations ));

    ui->comboTheme->addItem(tr("明亮"), QVariant::fromValue(QChart::ChartThemeLight));
    ui->comboTheme->addItem(tr("黑暗"), QVariant::fromValue(QChart::ChartThemeDark));

    ui->splitter->setSizes({100,900});

    qreal minValue = std::numeric_limits<qreal>::lowest();
    qreal maxValue = std::numeric_limits<qreal>::max();
    ui->dSpinMax->setRange(minValue, maxValue);
    ui->dSpinMin->setRange(minValue, maxValue);

    createChart();
    prepareData();
    updateFromChart();


    QString chartDefaultTitle = ui->chartView->chart()->title();
    ui->editChartTitle->setText(chartDefaultTitle);

    ui->rbtnTopLegend->setChecked(true);

    ui->rBtnX->setChecked(true);
    onRadioIdClicked(RBTN_X_ID);

    ui->chkLegendVisible->setCheckState(Qt::Checked);
    ui->chkLegnedBackgroundVisible->setCheckState(Qt::Unchecked);

    // 设置默认的边距
    QMargins margins = ui->chartView->chart()->margins();
    ui->spinLeftMargin->setValue(margins.left());
    ui->spinRightMargin->setValue(margins.right());
    ui->spinTopMargin->setValue(margins.top());
    ui->spinBottomMargin->setValue(margins.bottom());

    ui->comboAnimation->setCurrentIndex(0);
    ui->chartView->chart()->setAnimationOptions(QChart::NoAnimation);
    ui->comboTheme->setCurrentIndex(0);
    ui->chartView->chart()->setTheme(QChart::ChartThemeLight);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::createChart()
{
    // 创建图表的各个部件
    QChart *chart = new QChart{};
    chart->setTitle(tr("简单函数曲线"));
    ui->chartView->setChart(chart);
    ui->chartView->setRenderHint(QPainter::Antialiasing);

    QLineSeries *series0 = new QLineSeries{};
    QLineSeries *series1 = new QLineSeries{};
    series0->setName(tr("Sin 曲线"));
    series1->setName(tr("Cos 曲线"));


    QPen pen;
    pen.setStyle(Qt::DotLine);
    pen.setWidth(2);
    pen.setColor(Qt::red);
    series0->setPen(pen);
    pen.setStyle(Qt::SolidLine);
    pen.setColor(Qt::blue);
    series1->setPen(pen);   // 折线序列的线条设置
    chart->addSeries(series0);
    chart->addSeries(series1);


    axisX = new QValueAxis{};
    curAxis = axisX;    // 当前坐标轴
    axisX->setRange(0, 10);
    axisX->setLabelFormat("%.1f"); // 标签格式
    axisX->setTickCount(11);
    axisX->setMinorTickCount(4);
    axisX->setTitleText(tr("time(secs)"));

    axisY = new QValueAxis{};
    axisY->setRange(-2, 2);
    axisY->setTitleText(tr("value"));
    axisY->setTickCount(5);
    axisY->setLabelFormat("%.2f");
    axisY->setMinorTickCount(4);

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);

    series0->attachAxis(axisX);
    series0->attachAxis(axisY);
    series1->attachAxis(axisX);
    series1->attachAxis(axisY);
}

void MainWindow::prepareData()
{
    // 为序列生成数据
    QLineSeries *series0 = static_cast<QLineSeries*>(ui->chartView->chart()->series().at(0));
    QLineSeries *series1 = static_cast<QLineSeries*>(ui->chartView->chart()->series().at(1));

    series0->clear();
    series1->clear();

    qreal t = 0.0, y1, y2, intv = 0.1;
    qreal rd;
    int cnt = 100;
    for (int i = 0; i < cnt; ++i)
    {
        qreal rand = QRandomGenerator64::global()->bounded(10) - 5;
        y1 = qSin(t) + rand / 50;
        series0->append(t, y1);

        rand = QRandomGenerator64::global()->bounded(10) - 5;
        y2 = qCos(t) + rand / 50;
        series1->append(t, y2);
        t += intv;
    }

}

void MainWindow::updateFromChart()
{
    // 从图表上获取数据更新界面显示
    QChart *aChart = ui->chartView->chart();

    ui->editAxisTitle->setText(aChart->title());


    // QMargins mg = aChart->margins();

}

void MainWindow::updateAxisData()
{
    // 更新坐标轴信息
    auto min = curAxis->min();
    auto max = curAxis->max();
    auto visible = curAxis->isVisible();

    ui->dSpinMin->setValue(min);
    ui->dSpinMax->setValue(max);
    ui->chkVisible->setChecked(visible);
}

void MainWindow::onRadioIdClicked(int id)
{
    switch(id)
    {
    case RBTN_X_ID:
    {
        curAxis = axisX;
        break;
    }
    case RBTN_Y_ID:
    {
        curAxis = axisY;
        break;
    }
    }
    if (curAxis != nullptr)
    {
        updateAxisData();
    }
}

void MainWindow::onLegendPositionRBtnClicked(int id)
{
    Qt::AlignmentFlag flag{Qt::AlignTop};
    switch (id)
    {
    case RBTN_LEFT_LEGEND:
    {
        flag = Qt::AlignLeft;
        break;
    }
    case RBTN_RIGHT_LEGEND:
    {
        flag = Qt::AlignRight;
        break;
    }
    case RBTN_BOTTOM_LEGEND:
    {
        flag = Qt::AlignBottom;
        break;
    }
    default:
        flag = Qt::AlignTop;
    }
    this->ui->chartView->chart()->legend()->setAlignment(flag);
}

void MainWindow::onSeriesRBtnClicked(int id)
{
    auto seriesList = ui->chartView->chart()->series();
    curSeries = qobject_cast<QLineSeries*>(seriesList.at(id));
    if (curSeries == nullptr)
    {
        return;
    }
    ui->editSeriesName->setText(curSeries->name());
    ui->chkSeriesVisible->setChecked(curSeries->isVisible());
    ui->chkSeiresPointsVisible->setChecked(curSeries->pointsVisible());
    ui->sliderTransparency->setSliderPosition(curSeries->opacity());
    bool pointLabelsVisible = curSeries->pointLabelsVisible();
    ui->chkPointLabelVisible->setChecked(pointLabelsVisible);
    if (!pointLabelsVisible)
    {
        return;
    }
    bool onlyY = curSeries->pointLabelsFormat().startsWith("@");
    if (onlyY)
    {
        ui->rBtnPointLabelFormat1->setChecked(true);
    }else
    {
        ui->rBtnPointLabelFormat2->setChecked(true);
    }
}

void MainWindow::onPointsLabelFormatRBtnClicked(int id)
{
    if (curSeries == nullptr || !curSeries->pointLabelsVisible())
    {
        return;
    }
    QString pointsLabelFormat{};
    switch(id)
    {
    case RBTN_FORMAT1:
        curSeries->setPointLabelsFormat(ui->rBtnPointLabelFormat1->text());
        break;
    case RBTN_FORMAT2:
        curSeries->setPointLabelsFormat(ui->rBtnPointLabelFormat2->text());
        break;
    }
}


void MainWindow::on_btnSetRange_clicked()
{
    // 设置坐标轴最大最小值和可见性
    if (curAxis == nullptr)
    {
        return;
    }
    auto min = ui->dSpinMin->value();
    auto max = ui->dSpinMax->value();

    if (min > max){
        QMessageBox::critical(this, tr("警告"), tr("最小值不能大于最大值"));
        return;
    }
    auto isVisible = ui->chkVisible->isChecked();

    curAxis->setRange(min, max);
    curAxis->setVisible(isVisible);
}


void MainWindow::on_btnSetTitle_clicked()
{
    // 设置图表标题
    ui->chartView->chart()->setTitle(ui->editAxisTitle->text());
}


void MainWindow::on_btnSetChartTitle_clicked()
{
    QString chartTitle = ui->editChartTitle->text();
    ui->chartView->chart()->setTitle(chartTitle);
}


void MainWindow::on_btnSetChartTitleFont_clicked()
{
    QFont defaultFont = ui->chartView->chart()->titleFont();
    QFontDialog *dlg = new QFontDialog(defaultFont);
    int ret = dlg->exec();
    if (ret == QDialog::Accepted)
    {
        QFont font = dlg->currentFont();
        ui->chartView->chart()->setTitleFont(font);
    }
}

void MainWindow::on_chkLegendVisible_checkStateChanged(const Qt::CheckState &arg1)
{
    bool visible = (arg1 == Qt::Checked);
    this->ui->chartView->chart()->legend()->setVisible(visible);
}


void MainWindow::on_chkLegnedBackgroundVisible_checkStateChanged(const Qt::CheckState &arg1)
{
    bool backgroundVisible = (arg1 == Qt::Checked);
    this->ui->chartView->chart()->legend()->setBackgroundVisible(backgroundVisible);
}


void MainWindow::on_btnLegendFont_clicked()
{
    QLegend *legend = this->ui->chartView->chart()->legend();
    QFont curFont = legend->font();
    QFontDialog *dlg = new QFontDialog{curFont};
    int ret = dlg->exec();
    if (ret == QDialog::Accepted)
    {
        QFont newFont = dlg->currentFont();
        legend->setFont(newFont);
    }
}


void MainWindow::on_btnLegendColor_clicked()
{
    QChart *chart = ui->chartView->chart();
    if (!chart)
        return;

    QLegend *legend = chart->legend();
    if (!legend)
        return;

    const auto markers = legend->markers();
    if (markers.isEmpty()) {
        QMessageBox::information(this, "提示", "当前没有可设置的图例。");
        return;
    }

    QDialog dlg(this);
    dlg.setWindowTitle("设置图例文字颜色");
    dlg.resize(420, 320);

    auto *table = new QTableWidget(markers.size(), 2, &dlg);
    table->setHorizontalHeaderLabels({"图例文字", "颜色"});
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
    table->setColumnWidth(1, 80);
    table->verticalHeader()->setVisible(false);
    table->setSelectionMode(QAbstractItemView::NoSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setShowGrid(false);

    QVector<QPushButton *> colorButtons;
    colorButtons.reserve(markers.size());

    for (int i = 0; i < markers.size(); ++i) {
        QLegendMarker *marker = markers.at(i);

        // 左列：当前图例文字
        table->setItem(i, 0, new QTableWidgetItem(marker->label()));

        // 右列：颜色按钮
        QColor currentColor = marker->labelBrush().color();
        auto *btn = new QPushButton;
        btn->setFixedSize(60, 24);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setProperty("color", currentColor);
        btn->setStyleSheet(
            QString("background-color:%1; border:1px solid #888;")
                .arg(currentColor.name()));

        connect(btn, &QPushButton::clicked, this, [btn]() {
            QColor cur = btn->property("color").value<QColor>();
            QColor picked = QColorDialog::getColor(cur, btn->window(),
                                                   "选择图例文字颜色");
            if (!picked.isValid())
                return;
            btn->setProperty("color", picked);
            btn->setStyleSheet(
                QString("background-color:%1; border:1px solid #888;")
                    .arg(picked.name()));
        });

        table->setCellWidget(i, 1, btn);
        colorButtons.append(btn);
    }

    auto *btnBox = new QDialogButtonBox(QDialogButtonBox::Ok |
                                            QDialogButtonBox::Cancel, &dlg);
    connect(btnBox, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(btnBox, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    auto *layout = new QVBoxLayout(&dlg);
    layout->addWidget(table);
    layout->addWidget(btnBox);

    if (dlg.exec() != QDialog::Accepted)
        return;

    // 应用修改
    for (int i = 0; i < markers.size(); ++i) {
        QColor c = colorButtons[i]->property("color").value<QColor>();
        markers[i]->setLabelBrush(QBrush(c));
    }
}


void MainWindow::on_btnSetMargin_clicked()
{
    auto chart = ui->chartView->chart();
    if (chart == nullptr)
    {
        return;
    }
    ui->spinLeftMargin->interpretText();
    ui->spinRightMargin->interpretText();
    ui->spinTopMargin->interpretText();
    ui->spinBottomMargin->interpretText();
    // 设置边距
    auto margins = ui->chartView->chart()->margins();
    margins.setLeft(ui->spinLeftMargin->value());
    margins.setRight(ui->spinRightMargin->value());
    margins.setTop(ui->spinTopMargin->value());
    margins.setBottom(ui->spinBottomMargin->value());
    chart->setMargins(margins);
}


void MainWindow::on_comboAnimation_currentIndexChanged(int index)
{
    auto chart = ui->chartView->chart();
    const auto option = ui->comboAnimation->currentData().value<QChart::AnimationOption>();
    chart->setAnimationOptions(option);
}


void MainWindow::on_comboTheme_currentIndexChanged(int index)
{
    auto chart = ui->chartView->chart();
    const auto theme = ui->comboTheme->currentData().value<QChart::ChartTheme>();
    chart->setTheme(theme);
}


void MainWindow::on_btnSetSeriesName_clicked()
{
    if (curSeries == nullptr)
    {
        return;
    }
    QString newSeriesName = ui->editSeriesName->text();
    curSeries->setName(newSeriesName);
}


void MainWindow::on_chkSeriesVisible_checkStateChanged(const Qt::CheckState &arg1)
{
    if (curSeries == nullptr)
    {
        return;
    }
    curSeries->setVisible(arg1 == Qt::Checked);
}


void MainWindow::on_chkSeiresPointsVisible_checkStateChanged(const Qt::CheckState &arg1)
{
    if (curSeries == nullptr)
    {
        return;
    }
    curSeries->setPointsVisible(arg1 == Qt::Checked);
}


void MainWindow::on_btnSeriesColor_clicked()
{
    if (curSeries == nullptr)
    {
        return;
    }
    auto curColor = curSeries->color();
    QColorDialog *dlg = new QColorDialog{curColor};
    int ret = dlg->exec();
    if (ret == QDialog::Accepted)
    {
        auto newColor = dlg->currentColor();
        curSeries->setColor(newColor);
    }
}


void MainWindow::on_btnSeriesPen_clicked()
{
    if (curSeries == nullptr)
    {
        return;
    }

    auto iniPen = curSeries->pen();
    bool ok = false;
    auto newPen = QWDialogPen::getPen(iniPen,ok);
    if (ok){
        curSeries->setPen(newPen);
    }
}


void MainWindow::on_sliderTransparency_sliderMoved(int position)
{
    if (curSeries == nullptr)
    {
        return;
    }
    static qreal max = 100.0;
    curSeries->setOpacity(static_cast<qreal>(position) / max);
}


void MainWindow::on_chkPointLabelVisible_checkStateChanged(const Qt::CheckState &arg1)
{
    if (curSeries == nullptr)
    {
        return;
    }
    bool visible = (arg1 == Qt::Checked);
    curSeries->setPointLabelsVisible(visible);
    ui->rBtnPointLabelFormat1->setCheckable(visible);
    ui->rBtnPointLabelFormat2->setCheckable(visible);
    if (visible)
    {
        ui->rBtnPointLabelFormat1->click();
    }
}


void MainWindow::on_btnPointLabelColor_clicked()
{
    if (curSeries == nullptr || !curSeries->pointLabelsVisible())
    {
        return;
    }
    auto iniColor = curSeries->pointLabelsColor();
    auto newColor = QColorDialog::getColor(iniColor);
    if (newColor.isValid())
    {
        curSeries->setPointLabelsColor(newColor);
    }
}


void MainWindow::on_btnPointLabelFont_clicked()
{
    if (curSeries == nullptr || !curSeries->pointLabelsVisible())
    {
        return;
    }
    auto iniFont = curSeries->pointLabelsFont();
    bool ok = false;
    auto newFont = QFontDialog::getFont(&ok, iniFont);
    if (ok)
    {
        curSeries->setPointLabelsFont(newFont);
    }
}

