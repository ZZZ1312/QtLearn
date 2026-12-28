#include "qwdatadialog.h"
#include "ui_qwdatadialog.h"
#include <QFileDialog>

QWDataDialog::QWDataDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::QWDataDialog)
{
    ui->setupUi(this);
}

QWDataDialog::~QWDataDialog()
{
    delete ui;
}

void QWDataDialog::setUpdateRecord(const QSqlRecord &recData)
{
    // 编辑记录，更新记录数据到界面
    mRecord = recData;
    ui->spinId->setEnabled(false);
    setWindowTitle("更新记录");
    // 根据recData的数据更新界面显示
    ui->spinId->setValue(recData.value("EmpNo").toInt());
    ui->editName->setText(recData.value("Name").toString());
    ui->comboGender->setCurrentText(recData.value("Gender").toString());
    ui->spinHeight->setValue(recData.value("Height").toFloat());
    ui->dateBirthday->setDate(recData.value("Birthday").toDate());
    ui->editPhoneNum->setText(recData.value("Mobile").toString());
    ui->comboProvince->setCurrentText(recData.value("Province").toString());
    ui->editCity->setText(recData.value("City").toString());
    ui->comboDepartment->setCurrentText(recData.value("Department").toString());
    ui->comboEdu->setCurrentText(recData.value("Education").toString());
    ui->spinSalary->setValue(recData.value("Salary").toInt());
    ui->plainEditRemark->setPlainText(recData.value("Memo").toString());

    QVariant va = recData.value("Photo");
    if (!va.isValid())
    {
        ui->labPhoto->clear();
    }
    else
    {
        QByteArray data = va.toByteArray();
        QPixmap pic;
        pic.loadFromData(data);
        ui->labPhoto->setPixmap(pic.scaledToWidth(ui->labPhoto->size().width()));
    }
}

void QWDataDialog::setInsertRecord(const QSqlRecord &recData)
{
    // 插入记录，无需更新界面显示，但是要存储recData的字段结构
    mRecord = recData;
    ui->spinId->setEnabled(true);
    setWindowTitle("插入新记录");
    ui->spinId->setValue(recData.value("EmpNo").toInt());
}

QSqlRecord QWDataDialog::getRecordData()
{
    // 按确定按钮后，截面数据保存到mRecord
    mRecord.setValue("EmpNo", ui->spinId->value());
    mRecord.setValue("Name", ui->editName->text());
    mRecord.setValue("Gender", ui->comboGender->currentText());
    mRecord.setValue("Height", ui->spinHeight->value());
    mRecord.setValue("Birthday", ui->dateBirthday->date());
    mRecord.setValue("Mobile", ui->editPhoneNum->text());
    mRecord.setValue("Province", ui->comboProvince->currentText());
    mRecord.setValue("City", ui->editCity->text());
    mRecord.setValue("Department", ui->comboDepartment->currentText());
    mRecord.setValue("Education", ui->comboEdu->currentText());
    mRecord.setValue("Salary", ui->spinSalary->value());
    mRecord.setValue("Memo", ui->plainEditRemark->toPlainText());
    return mRecord;
}

void QWDataDialog::on_btnimportPhoto_clicked()
{
    QString aFile = QFileDialog::getOpenFileName(this, "选择图片", "",
                                                 "照片(*.jpg *.png)");
    if (aFile.isEmpty())
    {
        return;
    }
    QByteArray data;
    QFile *file = new QFile(aFile);
    if (!file->open(QIODevice::ReadOnly))
    {
        return;
    }
    data = file->readAll();
    file->close();
    mRecord.setValue("Photo", data);
    QPixmap pic;
    pic.loadFromData(data);
    ui->labPhoto->setPixmap(pic.scaledToWidth(ui->labPhoto->size().width()));

}


void QWDataDialog::on_btnClearPhoto_clicked()
{
    ui->labPhoto->clear();
    mRecord.setNull("Photo");
}

