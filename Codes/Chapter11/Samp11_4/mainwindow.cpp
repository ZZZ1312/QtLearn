#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QMessageBox>
#include <QFileDialog>
#include <QSqlError>
#include <QSqlRelationalDelegate>
#include <QSqlRecord>
#include <QMessageBox>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setCentralWidget(ui->tableView);
    ui->actOpenDB->setEnabled(true);
    ui->actAppend->setEnabled(false);
    ui->actInsert->setEnabled(false);
    ui->actDelete->setEnabled(false);
    ui->actFieldList->setEnabled(false);
    ui->actSave->setEnabled(false);
    ui->actRevert->setEnabled(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::openTable()
{
    // 打开数据表
    tabModel = new QSqlRelationalTableModel(this, db);
    tabModel->setTable("studInfo");
    tabModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    int studIdIndex = tabModel->fieldIndex("studId");
    int nameIndex = tabModel->fieldIndex("name");
    int genderIndex = tabModel->fieldIndex("gender");
    int departIdIndex = tabModel->fieldIndex("departId");
    int majorIdIndex = tabModel->fieldIndex("majorId");
    tabModel->setSort(0, Qt::AscendingOrder);
    tabModel->setHeaderData(studIdIndex, Qt::Horizontal, "学号");
    tabModel->setHeaderData(nameIndex, Qt::Horizontal, "姓名");
    tabModel->setHeaderData(genderIndex, Qt::Horizontal, "性别");
    tabModel->setHeaderData(departIdIndex, Qt::Horizontal, "学院");
    tabModel->setHeaderData(majorIdIndex, Qt::Horizontal, "专业");
    // 设置代码字段的查询关系数据表
    tabModel->setRelation(departIdIndex, QSqlRelation("departments", "departId","department"));
    tabModel->setRelation(majorIdIndex, QSqlRelation("majors", "majorId", "major"));

    theSelection = new QItemSelectionModel(tabModel);
    connect(theSelection, SIGNAL(currentChanged(QModelIndex,QModelIndex)),
            this, SLOT(on_currentChanged(QModelIndex,QModelIndex)));
    connect(tabModel, SIGNAL(dataChanged(QModelIndex,QModelIndex,QList<int>)),
            this, SLOT(on_currentChanged(QModelIndex,QModelIndex)));

    ui->tableView->setModel(tabModel);
    ui->tableView->setSelectionModel(theSelection);

    // 为关系型字段设置默认代理组件
    ui->tableView->setItemDelegate(new QSqlRelationalDelegate(ui->tableView));

    tabModel->select();
    ui->actOpenDB->setEnabled(false);
    ui->actAppend->setEnabled(true);
    ui->actInsert->setEnabled(true);
    ui->actDelete->setEnabled(true);
    ui->actFieldList->setEnabled(true);

}

void MainWindow::on_currentChanged(const QModelIndex &current, const QModelIndex &previous)
{
    bool dirty = tabModel->isDirty();
    ui->actSave->setEnabled(dirty);
    ui->actRevert->setEnabled(dirty);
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


void MainWindow::on_actFieldList_triggered()
{
    // 获取字段列表
    QSqlRecord emptyRecord = tabModel->record();
    QString str;
    for (int i = 0; i < emptyRecord.count();++i)
    {
        str.append(emptyRecord.fieldName(i)).append("\n");
    }
    QMessageBox::information(this, "所有字段名", str, QMessageBox::Ok, QMessageBox::NoButton);
}


void MainWindow::on_actSave_triggered()
{
    bool result = tabModel->submitAll();
    if (result)
    {
        ui->actSave->setEnabled(false);
        ui->actRevert->setEnabled(false);
    }else
    {
        QMessageBox::warning(this, "错误", "修改记录表失败, 失败原因:\n"+tabModel->lastError().text(),
                             QMessageBox::Ok, QMessageBox::NoButton);
    }
}


void MainWindow::on_actRevert_triggered()
{
    tabModel->revertAll();
    ui->actSave->setEnabled(false);
    ui->actRevert->setEnabled(false);
}

