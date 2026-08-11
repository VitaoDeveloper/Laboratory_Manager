#include "EditComputerDialog.h"

#include <QFormLayout>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QPlainTextEdit>
#include <QDialogButtonBox>
#include <QLabel>

EditComputerDialog::EditComputerDialog(const Computer &computer, QWidget *parent)
    : QDialog(parent), m_computer(computer) {

    setWindowTitle("Editar computador");
    setMinimumWidth(320);

    m_nameEdit = new QLineEdit(computer.name, this);

    m_statusCombo = new QComboBox(this);
    m_statusCombo->addItem("Livre", QVariant::fromValue(int(ComputerStatus::Free)));
    m_statusCombo->addItem("Ocupado", QVariant::fromValue(int(ComputerStatus::InUse)));
    m_statusCombo->addItem("Manutenção", QVariant::fromValue(int(ComputerStatus::Maintenance)));
    m_statusCombo->addItem("Offline", QVariant::fromValue(int(ComputerStatus::Offline)));
    m_statusCombo->setCurrentIndex(static_cast<int>(computer.status));

    m_tagsEdit = new QLineEdit(computer.tags.join(", "), this);
    m_tagsEdit->setPlaceholderText("ex: sem mouse, reservado, projetor");

    m_notesEdit = new QPlainTextEdit(computer.notes, this);
    m_notesEdit->setFixedHeight(80);

    auto *form = new QFormLayout;
    form->addRow("Nome:", m_nameEdit);
    form->addRow("Status:", m_statusCombo);
    form->addRow("Etiquetas (vírgula):", m_tagsEdit);
    form->addRow("Observações:", m_notesEdit);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);
}

Computer EditComputerDialog::resultComputer() const {
    Computer c = m_computer;
    c.name = m_nameEdit->text().trimmed();
    c.status = static_cast<ComputerStatus>(m_statusCombo->currentData().toInt());

    c.tags.clear();
    for (const auto &t : m_tagsEdit->text().split(',', Qt::SkipEmptyParts))
        c.tags << t.trimmed();

    c.notes = m_notesEdit->toPlainText();
    return c;
}
