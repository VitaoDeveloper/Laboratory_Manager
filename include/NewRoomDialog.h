#pragma once

#include <QDialog>

class QLineEdit;
class QSpinBox;

// Collects a room name and computer count, used both when creating a
// new room and when resizing an existing one (see MainWindow::resizeRoom).
class NewRoomDialog : public QDialog {
    Q_OBJECT

public:
    explicit NewRoomDialog(QWidget *parent = nullptr, const QString &initialName = {}, int initialCount = 20);

    QString roomName() const;
    int computerCount() const;

private:
    QLineEdit *m_nameEdit;
    QSpinBox *m_countSpin;
};
