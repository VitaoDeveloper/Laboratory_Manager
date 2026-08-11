#include "NewRoomDialog.h"

#include <QFormLayout>
#include <QLineEdit>
#include <QSpinBox>
#include <QDialogButtonBox>
#include <QVBoxLayout>

NewRoomDialog::NewRoomDialog(QWidget *parent, const QString &initialName, int initialCount)
    : QDialog(parent) {

    setWindowTitle(initialName.isEmpty() ? "Nova sala" : "Configurar sala");

    m_nameEdit = new QLineEdit(initialName, this);
    m_nameEdit->setPlaceholderText("Ex: Laboratório 1");

    m_countSpin = new QSpinBox(this);
    m_countSpin->setRange(1, 200);
    m_countSpin->setValue(initialCount);

    auto *form = new QFormLayout;
    form->addRow("Nome da sala:", m_nameEdit);
    form->addRow("Quantidade de computadores:", m_countSpin);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);
}

QString NewRoomDialog::roomName() const {
    return m_nameEdit->text().trimmed();
}

int NewRoomDialog::computerCount() const {
    return m_countSpin->value();
}
