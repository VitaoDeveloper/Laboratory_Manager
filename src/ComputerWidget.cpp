#include "ComputerWidget.h"

#include <QLabel>
#include <QVBoxLayout>
#include <QMouseEvent>

ComputerWidget::ComputerWidget(const Computer &computer, QWidget *parent)
    : QFrame(parent), m_id(computer.id) {

    setFixedSize(140, 100);
    setFrameShape(QFrame::StyledPanel);
    setCursor(Qt::PointingHandCursor);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(2);

    m_nameLabel = new QLabel(this);
    m_nameLabel->setStyleSheet("font-weight: bold; font-size: 13px;");

    m_statusLabel = new QLabel(this);
    m_statusLabel->setStyleSheet("font-size: 11px;");

    m_tagsLabel = new QLabel(this);
    m_tagsLabel->setStyleSheet("font-size: 10px; color: #444;");
    m_tagsLabel->setWordWrap(true);

    layout->addWidget(m_nameLabel);
    layout->addWidget(m_statusLabel);
    layout->addWidget(m_tagsLabel);
    layout->addStretch();

    updateFromComputer(computer);
}

void ComputerWidget::updateFromComputer(const Computer &computer) {
    m_id = computer.id;
    m_nameLabel->setText(computer.name.isEmpty() ? "(sem nome)" : computer.name);

    QString statusText;
    switch (computer.status) {
        case ComputerStatus::Free:        statusText = "Livre"; break;
        case ComputerStatus::InUse:       statusText = "Ocupado"; break;
        case ComputerStatus::Maintenance: statusText = "Manutenção"; break;
        case ComputerStatus::Offline:     statusText = "Offline"; break;
    }
    m_statusLabel->setText(statusText);

    if (!computer.tags.isEmpty())
        m_tagsLabel->setText(computer.tags.join(" • "));
    else
        m_tagsLabel->setText(computer.notes.left(40));

    applyStatusStyle(computer.status);
}

void ComputerWidget::applyStatusStyle(ComputerStatus status) {
    QString bg;
    switch (status) {
        case ComputerStatus::Free:        bg = "#d4f5dd"; break; // green
        case ComputerStatus::InUse:       bg = "#f5d4d4"; break; // red
        case ComputerStatus::Maintenance: bg = "#f9edb0"; break; // yellow
        case ComputerStatus::Offline:     bg = "#dcdcdc"; break; // gray
    }
    setStyleSheet(QString("ComputerWidget { background-color: %1; border-radius: 6px; border: 1px solid #bbb; }").arg(bg));
}

void ComputerWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton)
        emit clicked(m_id);
    QFrame::mousePressEvent(event);
}
