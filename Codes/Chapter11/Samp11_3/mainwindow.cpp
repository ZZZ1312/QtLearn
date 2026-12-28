#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "qwdatadialog.h"

#include <QFileDialog>
#include <QMessageBox>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setCentralWidget(ui->tableView);

    // tableView显示属性设置
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectItems);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setAlternatingRowColors(true);

    ui->actOpenDB->setEnabled(true);

    ui->actInsert->setEnabled(false);
    ui->actEdit->setEnabled(false);
    ui->actDelete->setEnabled(false);
    ui->actScan->setEnabled(false);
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

    ui->tableView->setModel(qryModel);
    ui->tableView->setSelectionModel(theSelection);

    ui->actOpenDB->setEnabled(false);
    ui->actInsert->setEnabled(true);
    ui->actEdit->setEnabled(true);
    ui->actDelete->setEnabled(true);
    ui->actScan->setEnabled(true);
}

void MainWindow::updateRecord(int recNo)
{
    // 更新一条记录
    QSqlRecord curRec = qryModel->record(recNo);
    int empNo = curRec.value("EmpNo").toInt();
    QSqlQuery query;
    query.prepare("SELECT * FROM employee where EmpNo = :ID");
    query.bindValue(":ID", empNo);
    query.exec();
    query.first();
    if (!query.isValid())
    {
        return;
    }

    curRec = query.record();
    QWDataDialog *dataDialog = new QWDataDialog(this);
    Qt::WindowFlags flags  = dataDialog->windowFlags();
    dataDialog->setWindowFlags(flags | Qt::MSWindowsFixedSizeDialogHint);
    dataDialog->setUpdateRecord(curRec);
    int ret = dataDialog->exec();
    if (ret == QDialog::Accepted)
    {
        QSqlRecord recData = dataDialog->getRecordData(); // 获得对话框返回的记录
        query.prepare("UPDATE employee SET Name=:Name, Gender=:Gender,"
                      "Height=:Height, Birthday=:Birthday, Mobile=:Mobile,"
                      "Province=:Province, City=:City, Department=:Department,"
                      "Education=:Education, Salary=:Salary, Memo=:Memo,"
                      "Photo=:Photo WHERE EmpNo=:ID");
        query.bindValue(":Name", recData.value("Name"));
        query.bindValue(":Gender", recData.value("Gender"));
        query.bindValue(":Height", recData.value("Height"));
        query.bindValue(":Birthday", recData.value("Birthday"));
        query.bindValue(":Mobile", recData.value("Mobile"));
        query.bindValue(":Province", recData.value("Province"));
        query.bindValue(":City", recData.value("City"));
        query.bindValue(":Department", recData.value("Department"));
        query.bindValue(":Education", recData.value("Education"));
        query.bindValue(":Salary", recData.value("Salary"));
        query.bindValue(":Memo", recData.value("Memo"));
        query.bindValue(":Photo", recData.value("Photo"));
        query.bindValue(":ID", empNo);
        if (!query.exec())
            QMessageBox::critical(this, "错误", "记录更新错误\n" + query.lastError().text(),
                                  QMessageBox::Ok, QMessageBox::NoButton);
        else
            qryModel->refresh();
    }
    delete dataDialog;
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
void MainWindow::on_actInsert_triggered()
{
    // 插入记录
    QSqlQuery query;
    query.exec("SELECT * FROM employee where EmpNo=-1");
    QSqlRecord curRec = query.record();
    curRec.setValue("EmpNo", qryModel->rowCount() + 3000 );

    QWDataDialog *dataDialog = new QWDataDialog{this};
    Qt::WindowFlags flags = dataDialog->windowFlags();
    dataDialog->setWindowFlags(flags | Qt::MSWindowsFixedSizeDialogHint);
    dataDialog->setInsertRecord(curRec);
    int ret = dataDialog->exec();
    if (ret == QDialog::Accepted)
    {
        QSqlRecord recData = dataDialog->getRecordData();
        query.prepare("INSERT INTO employee (EmpNo, Name, Gender, Height, Birthday,"
                      "Mobile, Province, City, Department, Education, Salary, Memo, Photo) "
                      "VALUES(:ID, :Name, :Gender, :Height, :Birthday, :Mobile, :Province, :City,"
                      ":Department, :Education, :Salary, :Memo, :Photo)");
        query.bindValue(":ID", recData.value("EmpNo"));
        query.bindValue(":Name", recData.value("Name"));
        query.bindValue(":Gender", recData.value("Gender"));
        query.bindValue(":Height", recData.value("Height"));
        query.bindValue(":Birthday", recData.value("Birthday"));
        query.bindValue(":Mobile", recData.value("Mobile"));
        query.bindValue(":Province", recData.value("Province"));
        query.bindValue(":City", recData.value("City"));
        query.bindValue(":Department", recData.value("Department"));
        query.bindValue(":Education", recData.value("Education"));
        query.bindValue(":Salary", recData.value("Salary"));
        query.bindValue(":Memo", recData.value("Memo"));
        query.bindValue(":Photo", recData.value("Photo"));
        qDebug() << query.executedQuery();

        if (!query.exec())
            QMessageBox::critical(this, "错误", "插入记录错误\n" + query.lastError().text(),
                                  QMessageBox::Ok, QMessageBox::NoButton);
        else
            qryModel->refresh();

    }
    delete dataDialog;
}


void MainWindow::on_actEdit_triggered()
{
    // 编辑当前记录
    int curRecNo = theSelection->currentIndex().row();
    updateRecord(curRecNo);
}


void MainWindow::on_actDelete_triggered()
{
    // 删除当前记录
    int curRecNo = theSelection->currentIndex().row();
    QSqlRecord curRec = qryModel->record(curRecNo);
    if (curRec.isEmpty())
        return;
    int empNo = curRec.value("EmpNo").toInt();
    QSqlQuery query;
    query.prepare("DELETE FROM employee WHERE EmpNo=:ID");
    query.bindValue(":ID", empNo);
    if (!query.exec())
        QMessageBox::critical(this, "错误", "删除记录出现错误\n"+query.lastError().text(),
                              QMessageBox::Ok, QMessageBox::NoButton);
    else
        qryModel->refresh();
}


void MainWindow::on_actScan_triggered()
{
    // 涨工资，记录遍历
    QSqlQuery qryEmpList;
    qryEmpList.exec("SELECT EmpNo,Salary FROM employee ORDER BY EmpNo");
    qryEmpList.first();
    QSqlQuery qryUpdate;
    qryUpdate.prepare("UPDATE employee SET Salary=:Salary WHERE EmpNo=:ID");
    while (qryEmpList.isValid())
    {
        int empID = qryEmpList.value("EmpNo").toInt();
        float salary = qryEmpList.value("Salary").toFloat();
        salary = salary + 1000;
        qryUpdate.bindValue(":ID", empID );
        qryUpdate.bindValue(":Salary", salary);
        qryUpdate.exec();
        if (!qryEmpList.next())
            break;
    }
    qryModel->refresh();
    QMessageBox::information(this, "提示", "涨工资计算完毕",
                             QMessageBox::Ok, QMessageBox::NoButton);
}


void MainWindow::on_tableView_doubleClicked(const QModelIndex &index)
{
    int curRecNo = theSelection->currentIndex().row();
    updateRecord(curRecNo);
}

