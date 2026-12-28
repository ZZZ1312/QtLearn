#include "qwcomboboxdelegate.h"
#include <QComboBox>

QWComboBoxDelegate::QWComboBoxDelegate(QObject *parent)
    : QStyledItemDelegate{parent}
{

}

QWComboBoxDelegate::~QWComboBoxDelegate()
{

}

void QWComboBoxDelegate::setItems(const QStringList &items, bool editable)
{
    this->items = items;
    this->editable = editable;
}

QWidget *QWComboBoxDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QComboBox *editor = new QComboBox{parent};
    editor->setFrame(false);
    // editor->setEditable(false);
    editor->addItems(items);
    return editor;
}

void QWComboBoxDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    auto data = index.model()->data(index, Qt::EditRole).toString();
    QComboBox *combo = qobject_cast<QComboBox*>(editor);
    if  (combo)
    {
        combo->setCurrentText(data);
    }
}

void QWComboBoxDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    QComboBox *combo = qobject_cast<QComboBox*>(editor);
    if (combo)
    {
        auto data = combo->currentText();
        model->setData(index, data, Qt::EditRole);
    }
}

void QWComboBoxDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}
