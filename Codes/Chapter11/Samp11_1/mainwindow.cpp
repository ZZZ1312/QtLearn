#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setCentralWidget(ui->splitter);

    // tableView显示属性设置
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectItems);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setAlternatingRowColors(true);

    ui->actOpenDB->setEnabled(true);
    ui->actRecAppend->setEnabled(false);
    ui->actRecInsert->setEnabled(false);
    ui->actRecDelete->setEnabled(false);
    ui->actScan->setEnabled(false);

    ui->actSubmit->setEnabled(false);
    ui->actRevert->setEnabled(false);
    ui->groupBoxSort->setEnabled(false);
    ui->groupBoxFilter->setEnabled(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::openTable()
{
    // 打开数据表
    tabModel = new QSqlTableModel(this, db); // 数据表
    tabModel->setTable("employee"); // 设置数据表
    tabModel->setSort(tabModel->fieldIndex("EmpNo") ,Qt::AscendingOrder);
    tabModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    if (!(tabModel->select()))
    {
        QMessageBox::critical(this, "错误", "打开数据表错误,错误信息\n" + tabModel->lastError().text(),
                              QMessageBox::Ok, QMessageBox::NoButton);
        return;
    }
    // 设置字段显示名
    tabModel->setHeaderData(tabModel->fieldIndex("EmpNo"), Qt::Horizontal, "工号");
    tabModel->setHeaderData(tabModel->fieldIndex("Name"), Qt::Horizontal, "姓名");
    tabModel->setHeaderData(tabModel->fieldIndex("Gender"), Qt::Horizontal, "性别");
    tabModel->setHeaderData(tabModel->fieldIndex("Height"), Qt::Horizontal, "身高");
    tabModel->setHeaderData(tabModel->fieldIndex("Birthday"), Qt::Horizontal, "出生日期");
    tabModel->setHeaderData(tabModel->fieldIndex("Mobile"), Qt::Horizontal, "手机");
    tabModel->setHeaderData(tabModel->fieldIndex("Province"), Qt::Horizontal, "省份");
    tabModel->setHeaderData(tabModel->fieldIndex("City"), Qt::Horizontal, "城市");
    tabModel->setHeaderData(tabModel->fieldIndex("Department"), Qt::Horizontal, "部门");
    tabModel->setHeaderData(tabModel->fieldIndex("Education"), Qt::Horizontal, "学历");
    tabModel->setHeaderData(tabModel->fieldIndex("Salary"), Qt::Horizontal, "工资");
    tabModel->setHeaderData(tabModel->fieldIndex("Memo"), Qt::Horizontal, "备注");
    tabModel->setHeaderData(tabModel->fieldIndex("Photo"), Qt::Horizontal, "照片");

    theSelection = new QItemSelectionModel(tabModel);
    connect(theSelection, SIGNAL(currentChanged(QModelIndex, QModelIndex)),
            this, SLOT(on_currentChanged(QModelIndex,QModelIndex)));
    connect(theSelection, SIGNAL(currentRowChanged(QModelIndex, QModelIndex)),
            this, SLOT(on_currentRowChanged(QModelIndex,QModelIndex)));
    connect(tabModel, &QAbstractItemModel::dataChanged,
            this, [this](){
        on_modelDataDirty();
    });

    ui->tableView->setModel(tabModel);
    ui->tableView->setSelectionModel(theSelection);
    ui->tableView->setColumnHidden(tabModel->fieldIndex("Memo"), true);
    ui->tableView->setColumnHidden(tabModel->fieldIndex("Photo"), true);

    QStringList stringList ;
    stringList << "男" << "女";
    bool isEditable = false;
    delegateSex.setItems(stringList, isEditable);
    ui->tableView->setItemDelegateForColumn(tabModel->fieldIndex("Gender"), &delegateSex);

    stringList.clear();
    stringList << "销售部" << "技术部" << "生产部" << "行政部";
    isEditable = true;
    delegateDepart.setItems(stringList, isEditable);
    ui->tableView->setItemDelegateForColumn(tabModel->fieldIndex("Department"), &delegateDepart);

    // 创建界面组件与数据模型之间字段之间的数据映射
    dataMapper = new QDataWidgetMapper();
    dataMapper->setModel(tabModel);

    dataMapper->setSubmitPolicy(QDataWidgetMapper::AutoSubmit);
    // 界面组件与tabModele的具体字段之间的联系
    dataMapper->addMapping(ui->spinId, tabModel->fieldIndex("EmpNo"));
    dataMapper->addMapping(ui->editName, tabModel->fieldIndex("Name"));
    dataMapper->addMapping(ui->comboGender, tabModel->fieldIndex("Gender"));
    dataMapper->addMapping(ui->spinHeight, tabModel->fieldIndex("Height"));
    dataMapper->addMapping(ui->dateBirthday, tabModel->fieldIndex("Birthday"));
    dataMapper->addMapping(ui->editPhoneNum, tabModel->fieldIndex("Mobile"));
    dataMapper->addMapping(ui->comboProvince, tabModel->fieldIndex("Province"));
    dataMapper->addMapping(ui->editCity, tabModel->fieldIndex("City"));
    dataMapper->addMapping(ui->comboDepartment, tabModel->fieldIndex("Department"));
    dataMapper->addMapping(ui->comboEdu, tabModel->fieldIndex("Education"));
    dataMapper->addMapping(ui->spinSalary, tabModel->fieldIndex("Salary"));
    dataMapper->addMapping(ui->plainEditRemark, tabModel->fieldIndex("Memo"));
    dataMapper->toFirst();

    getFieldNames(); // 获取字段名称列表，填充 ui->groupBoxSort 组件

    ui->actOpenDB->setEnabled(false);
    ui->actRecAppend->setEnabled(true);
    ui->actRecInsert->setEnabled(true);
    ui->actRecDelete->setEnabled(true);
    ui->actScan->setEnabled(true);

    ui->groupBoxSort->setEnabled(true);
    ui->groupBoxFilter->setEnabled(true);

}

void MainWindow::getFieldNames()
{
    QSqlRecord emptyRec = tabModel->record(); // 获取空记录，只有字段名
    for (int i = 0; i < emptyRec.count(); ++i)
    {
        auto fieldName = emptyRec.fieldName(i);
        if (fieldName  == "Memo" || fieldName == "Photo")
            continue;
        ui->comboOrder->addItem(fieldName);
    }


}
void MainWindow::on_currentChanged(const QModelIndex &current, const QModelIndex &previous)
{
    Q_UNUSED(current);
    Q_UNUSED(previous);

    ui->actSubmit->setEnabled(tabModel->isDirty());
    ui->actRevert->setEnabled(tabModel->isDirty());
}

void MainWindow::on_currentRowChanged(const QModelIndex &current, const QModelIndex &previous)
{
    Q_UNUSED(previous);
    // 行切换时的状态控制
    ui->actRecDelete->setEnabled(current.isValid());
    ui->actPhoto->setEnabled(current.isValid());
    ui->actPhotoClear->setEnabled(current.isValid());

    if (!current.isValid())
    {
        ui->labelPicture->clear();
        return;
    }
    dataMapper->setCurrentIndex(current.row());
    int curRecNo = current.row();
    QSqlRecord curRec = tabModel->record(curRecNo);
    if (curRec.isNull("Photo"))
    {
        ui->labelPicture->clear();
    }else
    {
        QByteArray data = curRec.value("Photo").toByteArray();
        QPixmap pic;
        pic.loadFromData(data);
        ui->labelPicture->setPixmap(pic.scaledToWidth(ui->labelPicture->size().width()));
    }
}

void MainWindow::on_modelDataDirty()
{
    ui->actSubmit->setEnabled(true);
    ui->actRevert->setEnabled(true);
}

void MainWindow::on_actOpenDB_triggered()
{
    QString aFile = QFileDialog::getOpenFileName(this, "选择数据库文件", "",
                                                 "SQLite数据库(*.db *db3)");
    if (aFile.isEmpty())
    {
        return;
    }

    if (QSqlDatabase::contains())
    {
        {
            QSqlDatabase oldDb = QSqlDatabase::database();
            if (oldDb.isOpen())
                oldDb.close();
        }
        QSqlDatabase::removeDatabase(QSqlDatabase::database().connectionName());
    }
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(aFile);
    if (!db.open())
    {
        QMessageBox::warning(this, "错误", "打开数据库失败" + db.lastError().text(),
                             QMessageBox::Ok, QMessageBox::NoButton);
        return;
    }
    openTable(); // 打开数据表
}


void MainWindow::on_actRecAppend_triggered()
{
    // 添加纪律
    tabModel->insertRow(tabModel->rowCount(), QModelIndex());
    auto curIndex = tabModel->index(tabModel->rowCount() - 1, 1);
    theSelection->clearSelection(); // 清空选择
    theSelection->setCurrentIndex(curIndex, QItemSelectionModel::Select);
    int curRow = curIndex.row();
    tabModel->setData(tabModel->index(curRow, 0), 2000+tabModel->rowCount());
    tabModel->setData(tabModel->index(curRow, 2), "男");
}

void MainWindow::on_actRecInsert_triggered()
{
    // 插入记录
    QModelIndex curIndex = ui->tableView->currentIndex();
    tabModel->insertRow(curIndex.row(), QModelIndex());
    theSelection->clearSelection();
    theSelection->setCurrentIndex(curIndex, QItemSelectionModel::Select);
    int curRow = curIndex.row();
    tabModel->setData(tabModel->index(curRow, 0), 2000+tabModel->rowCount());
    tabModel->setData(tabModel->index(curRow, 2), "男");
}

void MainWindow::on_actRecDelete_triggered()
{
    // 删除当前记录
    QModelIndex curIndex = theSelection->currentIndex();
    tabModel->removeRow(curIndex.row()); // 删除一行
    ui->actSubmit->setEnabled(true);
    ui->actRevert->setEnabled(true);
}


void MainWindow::on_actSubmit_triggered()
{
    // 保存修改
    bool res = tabModel->submitAll();
    if (!res)
    {
        QMessageBox::information(this, "消息", "数据保存错误，错误信息\n"
                                 +tabModel->lastError().text(),
                                QMessageBox::Ok,QMessageBox::NoButton);
    }
    else
    {
        ui->actSubmit->setEnabled(false);
        ui->actRevert->setEnabled(false);
    }
}


void MainWindow::on_actRevert_triggered()
{
    // 取消修改
    tabModel->revertAll();
    ui->actSubmit->setEnabled(false);
    ui->actRevert->setEnabled(false);
}



void MainWindow::on_actScan_triggered()
{
    // 涨工资，记录遍历
    if (tabModel->rowCount() == 0)
        return;

    int col = tabModel->fieldIndex("Salary");
    for (int i = 0; i < tabModel->rowCount(); ++i)
    {
        QModelIndex idx = tabModel->index(i, col);
        float salary = tabModel->data(idx).toFloat();
        tabModel->setData(idx, salary * 1.1f);
    }
}


void MainWindow::on_actPhoto_triggered()
{
    QString aFile = QFileDialog::getOpenFileName(this, "选择图片", "", "照片(*.jpg *.png)");
    if (aFile.isEmpty())
        return;

    QByteArray data;
    QFile *file = new QFile(aFile);
    if (!file->open(QIODevice::ReadOnly))
    {
        return;
    }
    data = file->readAll();
    file->close();
    int curRecNo = theSelection->currentIndex().row();
    QSqlRecord curRec = tabModel->record(curRecNo);
    curRec.setValue("Photo", data);
    tabModel->setRecord(curRecNo, curRec);
    QPixmap pic;
    pic.loadFromData(data);
    ui->labelPicture->setPixmap(pic.scaledToWidth(ui->labelPicture->width()));
}


void MainWindow::on_actPhotoClear_triggered()
{
    int curRecNo = theSelection->currentIndex().row();
    QSqlRecord curRec = tabModel->record(curRecNo);
    curRec.setNull("Photo"); // 设置空值
    tabModel->setRecord(curRecNo, curRec);
    ui->labelPicture->clear();
}


void MainWindow::on_comboOrder_currentIndexChanged(int index)
{
    // 选择字段进行排序
    if (ui->rbtnAsc->isChecked())
        tabModel->setSort(index, Qt::AscendingOrder);
    else
        tabModel->setSort(index, Qt::DescendingOrder);
    tabModel->select();
}


void MainWindow::on_rbtnAsc_clicked()
{
    // 升序
    tabModel->setSort(ui->comboOrder->currentIndex(), Qt::AscendingOrder);
    tabModel->select();
}


void MainWindow::on_rbtnDes_clicked()
{
    // 降序
    tabModel->setSort(ui->comboOrder->currentIndex(), Qt::DescendingOrder);
    tabModel->select();
}


void MainWindow::on_rbtnFilterMale_clicked()
{
    tabModel->setFilter(" Gender='男' ");
}


void MainWindow::on_rbtnFilterFemale_clicked()
{
    tabModel->setFilter(" Gender='女' ");
}


void MainWindow::on_rbtnFilterAllGender_clicked()
{
    tabModel->setFilter("");
}

