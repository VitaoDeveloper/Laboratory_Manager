#pragma once

#include <QFrame>
#include "Computer.h"

class QLabel;

// A clickable "card" in the dashboard grid representing one computer.
// Emits `clicked(computerId)` so MainWindow can open the edit dialog.
class ComputerWidget : public QFrame {
    Q_OBJECT

public:
    explicit ComputerWidget(const Computer &computer, QWidget *parent = nullptr);

    void updateFromComputer(const Computer &computer);
    QString computerId() const { return m_id; }

signals:
    void clicked(const QString &computerId);

protected:
    void mousePressEvent(QMouseEvent *event) override;

private:
    QString m_id;
    QLabel *m_nameLabel;
    QLabel *m_statusLabel;
    QLabel *m_tagsLabel;

    void applyStatusStyle(ComputerStatus status);
};
