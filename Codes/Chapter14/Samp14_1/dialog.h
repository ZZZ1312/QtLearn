#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QAbstractSocket>
#include <QHostInfo>


QT_BEGIN_NAMESPACE
namespace Ui {
class Dialog;
}
QT_END_NAMESPACE

class Dialog : public QDialog
{
    Q_OBJECT

private:
    Ui::Dialog *ui;

private:
    QString protocolName(QAbstractSocket::NetworkLayerProtocol protocol);

public:
    explicit Dialog(QWidget *parent = nullptr);
    ~Dialog() override;


private slots:
    void lookedUpHostInfo(const QHostInfo &info);

    void on_btnClearText_clicked();

    void on_btnLocalHostIP_clicked();

    void on_btnGetIPFromDomain_clicked();
    void on_btnAllAddresses_clicked();
    void on_btnAllInterfaces_clicked();
};
#endif // DIALOG_H
