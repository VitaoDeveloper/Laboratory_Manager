#pragma once

#include <QDialog>
#include "Computer.h"

class QLineEdit;
class QComboBox;
class QPlainTextEdit;

// Edits name, status, custom tags (comma-separated) and free-text
// notes for one Computer. Call result() with the returned Computer.
class EditComputerDialog : public QDialog {
    Q_OBJECT

public:
    explicit EditComputerDialog(const Computer &computer, QWidget *parent = nullptr);

    Computer resultComputer() const;

private:
    Computer m_computer;
    QLineEdit *m_nameEdit;
    QComboBox *m_statusCombo;
    QLineEdit *m_tagsEdit;
    QPlainTextEdit *m_notesEdit;
};
