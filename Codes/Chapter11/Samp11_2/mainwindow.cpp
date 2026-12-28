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

    ui->actFirstRec->setEnabled(false);
    ui->actPrevious->setEnabled(false);
    ui->actNextRec->setEnabled(false);
    ui->actTailRec->setEnabled(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::openTable()
{
    // 打开数据表

    qryModel = new QSqlQueryModel(this); // 数据表
    qryModel->setQuery("SELECT EmpNo, Name, Gender, Height, Birthday, Mobile, "
                       "Province, City, Department, Education, Salary "
                       "FROM employee ORDER BY EmpNo");
    if (qryModel->lastError().isValid())
    {
        QMessageBox::critical(this, "错误", "数据表查询错误,错误信息\n" + qryModel->lastError().text(),
                              QMessageBox::Ok, QMessageBox::NoButton);
        return;
    }
    // 设置字段显示名

    qryModel->setHeaderData(0, Qt::Horizontal, "工号");
    qryModel->setHeaderData(1, Qt::Horizontal, "姓名");
    qryModel->setHeaderData(2, Qt::Horizontal, "性别");
    qryModel->setHeaderData(3, Qt::Horizontal, "身高");
    qryModel->setHeaderData(4, Qt::Horizontal, "出生日期");
    qryModel->setHeaderData(5, Qt::Horizontal, "手机");
    qryModel->setHeaderData(6, Qt::Horizontal, "省份");
    qryModel->setHeaderData(7, Qt::Horizontal, "城市");
    qryModel->setHeaderData(8, Qt::Horizontal, "部门");
    qryModel->setHeaderData(9, Qt::Horizontal, "学历");
    qryModel->setHeaderData(10, Qt::Horizontal, "工资");

    theSelection = new QItemSelectionModel(qryModel);

    connect(theSelection, SIGNAL(currentRowChanged(QModelIndex, QModelIndex)),
            this, SLOT(on_currentRowChanged(QModelIndex,QModelIndex)));


    ui->tableView->setModel(qryModel);
    ui->tableView->setSelectionModel(theSelection);

    // 创建界面组件与数据模型之间字段之间的数据映射
    dataMapper = new QDataWidgetMapper();
    dataMapper->setModel(qryModel);

    dataMapper->setSubmitPolicy(QDataWidgetMapper::AutoSubmit);
    // 界面组件与qryModele的具体字段之间的联系
    dataMapper->addMapping(ui->spinId, 0);
    dataMapper->addMapping(ui->editName, 1);
    dataMapper->addMapping(ui->comboGender, 2);
    dataMapper->addMapping(ui->spinHeight, 3);
    dataMapper->addMapping(ui->dateBirthday, 4);
    dataMapper->addMapping(ui->editPhoneNum, 5);
    dataMapper->addMapping(ui->comboProvince, 6);
    dataMapper->addMapping(ui->editCity, 7);
    dataMapper->addMapping(ui->comboDepartment, 8);
    dataMapper->addMapping(ui->comboEdu, 9);
    dataMapper->addMapping(ui->spinSalary, 10);
    dataMapper->toFirst();

    ui->actOpenDB->setEnabled(false);
}

void MainWindow::refreshTableView()
{
    // 刷新 tableView 的当前行选择
    int index = dataMapper->currentIndex();
    QModelIndex curIndex = qryModel->index(index, 1);
    theSelection->clearSelection();
    theSelection->setCurrentIndex(curIndex, QItemSelectionModel::Select);
}


void MainWindow::on_currentRowChanged(const QModelIndex &current, const QModelIndex &previous)
{
    Q_UNUSED(previous);
    if (!current.isValid())
    {
        ui->labelPicture->clear();
        return;
    }
    dataMapper->setCurrentModelIndex(current); // 更新数据映射的行号
    bool first = (current.row() == 0);
    bool last = (current.row() == qryModel->rowCount() - 1);
    ui->actFirstRec->setEnabled(!first);
    ui->actPrevious->setEnabled(!first);
    ui->actNextRec->setEnabled(!last);
    ui->actTailRec->setEnabled(!last);

    int curRecNo = theSelection->currentIndex().row();
    QSqlRecord curRec = qryModel->record(curRecNo); // 获取当前记录
    int empNo = curRec.value("EmpNo").toInt();
    QSqlQuery query;
    query.prepare("SELECT EmpNo, Memo, Photo FROM employee WHERE EmpNo=:ID");
    query.bindValue(":ID", empNo);
    query.exec();
    query.first();

    QVariant va = query.value("Photo");
    if (!va.isValid())
    {
        ui->labelPicture->clear(); // 图片字段为空
    }
    else {
        QByteArray data = va.toByteArray();
        QPixmap pic;
        pic.loadFromData(data);
        ui->labelPicture->setPixmap(pic.scaledToWidth(
                            ui->labelPicture->size().width()));
    }
    QVariant va2 = query.value("Memo");
    ui->plainEditRemark->setPlainText(va2.toString());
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
void MainWindow::on_actFirstRec_triggered()
{
    dataMapper->toFirst();
    refreshTableView()  ;
}


void MainWindow::on_actPrevious_triggered()
{
    dataMapper->toPrevious();
    refreshTableView();
}


void MainWindow::on_actNextRec_triggered()
{
    dataMapper->toNext();
    refreshTableView();
}


void MainWindow::on_actTailRec_triggered()
{
    dataMapper->toLast();
    refreshTableView();
}

