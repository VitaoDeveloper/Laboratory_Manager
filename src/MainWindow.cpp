#include "MainWindow.h"
#include "ComputerWidget.h"
#include "NewRoomDialog.h"
#include "EditComputerDialog.h"

#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox>
#include <QPushButton>
#include <QScrollArea>
#include <QMessageBox>
#include <QUuid>
#include <QtMath>

MainWindow::MainWindow(std::unique_ptr<IComputerRepository> repository, QWidget *parent)
    : QMainWindow(parent), m_repository(std::move(repository)) {

    setWindowTitle("Gerenciador de Laboratório");
    resize(900, 600);

    auto *central = new QWidget(this);
    auto *mainLayout = new QVBoxLayout(central);

    // Toolbar: room selector + actions
    auto *toolbar = new QHBoxLayout;
    m_roomSelector = new QComboBox(this);
    connect(m_roomSelector, &QComboBox::currentIndexChanged, this, &MainWindow::onRoomSelected);

    auto *newRoomBtn = new QPushButton("Nova sala", this);
    connect(newRoomBtn, &QPushButton::clicked, this, &MainWindow::onNewRoom);

    auto *resizeRoomBtn = new QPushButton("Configurar sala", this);
    connect(resizeRoomBtn, &QPushButton::clicked, this, &MainWindow::onResizeRoom);

    auto *deleteRoomBtn = new QPushButton("Excluir sala", this);
    connect(deleteRoomBtn, &QPushButton::clicked, this, &MainWindow::onDeleteRoom);

    toolbar->addWidget(m_roomSelector, 1);
    toolbar->addWidget(newRoomBtn);
    toolbar->addWidget(resizeRoomBtn);
    toolbar->addWidget(deleteRoomBtn);
    mainLayout->addLayout(toolbar);

    // Scrollable grid of computers
    auto *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    m_gridContainer = new QWidget;
    m_gridLayout = new QGridLayout(m_gridContainer);
    m_gridLayout->setSpacing(10);
    scrollArea->setWidget(m_gridContainer);
    mainLayout->addWidget(scrollArea, 1);

    setCentralWidget(central);

    m_rooms = m_repository->loadRooms();
    rebuildRoomSelector();
}

int MainWindow::columnsForCount(int count) const {
    // Roughly square grid; capped so cards stay a reasonable size.
    return qMax(1, static_cast<int>(qCeil(qSqrt(static_cast<double>(count)))));
}

Room *MainWindow::currentRoom() {
    if (m_currentRoomIndex < 0 || m_currentRoomIndex >= m_rooms.size())
        return nullptr;
    return &m_rooms[m_currentRoomIndex];
}

void MainWindow::rebuildRoomSelector() {
    m_roomSelector->blockSignals(true);
    m_roomSelector->clear();
    for (const auto &r : m_rooms)
        m_roomSelector->addItem(r.name);
    m_roomSelector->blockSignals(false);

    if (!m_rooms.isEmpty()) {
        m_currentRoomIndex = 0;
        m_roomSelector->setCurrentIndex(0);
    } else {
        m_currentRoomIndex = -1;
    }
    rebuildGrid();
}

void MainWindow::rebuildGrid() {
    // Clear existing widgets
    QLayoutItem *item;
    while ((item = m_gridLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    Room *room = currentRoom();
    if (!room) return;

    int cols = columnsForCount(room->computerCount());
    for (int i = 0; i < room->computers.size(); ++i) {
        const Computer &c = room->computers[i];
        auto *widget = new ComputerWidget(c, m_gridContainer);
        connect(widget, &ComputerWidget::clicked, this, &MainWindow::onComputerClicked);
        int row = i / cols;
        int col = i % cols;
        m_gridLayout->addWidget(widget, row, col);
    }
}

void MainWindow::saveCurrentRoom() {
    Room *room = currentRoom();
    if (room) m_repository->saveRoom(*room);
}

void MainWindow::onNewRoom() {
    NewRoomDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted) return;

    QString name = dialog.roomName();
    if (name.isEmpty()) {
        QMessageBox::warning(this, "Nome inválido", "Informe um nome para a sala.");
        return;
    }

    Room room;
    room.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    room.name = name;
    for (int i = 0; i < dialog.computerCount(); ++i) {
        Computer c;
        c.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
        c.position = i;
        c.name = QString("PC-%1").arg(i + 1, 2, 10, QChar('0'));
        room.computers.append(c);
    }

    m_rooms.append(room);
    m_repository->saveRoom(room);
    rebuildRoomSelector();
    m_roomSelector->setCurrentIndex(m_rooms.size() - 1);
}

void MainWindow::onResizeRoom() {
    Room *room = currentRoom();
    if (!room) return;

    NewRoomDialog dialog(this, room->name, room->computerCount());
    if (dialog.exec() != QDialog::Accepted) return;

    room->name = dialog.roomName();
    int newCount = dialog.computerCount();
    int oldCount = room->computers.size();

    if (newCount > oldCount) {
        for (int i = oldCount; i < newCount; ++i) {
            Computer c;
            c.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
            c.position = i;
            c.name = QString("PC-%1").arg(i + 1, 2, 10, QChar('0'));
            room->computers.append(c);
        }
    } else if (newCount < oldCount) {
        room->computers.resize(newCount);
    }

    saveCurrentRoom();
    rebuildRoomSelector();
    m_roomSelector->setCurrentIndex(m_currentRoomIndex);
}

void MainWindow::onDeleteRoom() {
    Room *room = currentRoom();
    if (!room) return;

    auto reply = QMessageBox::question(this, "Excluir sala",
        QString("Tem certeza que deseja excluir a sala \"%1\"?").arg(room->name));
    if (reply != QMessageBox::Yes) return;

    m_repository->deleteRoom(room->id);
    m_rooms.removeAt(m_currentRoomIndex);
    rebuildRoomSelector();
}

void MainWindow::onRoomSelected(int index) {
    m_currentRoomIndex = index;
    rebuildGrid();
}

void MainWindow::onComputerClicked(const QString &computerId) {
    Room *room = currentRoom();
    if (!room) return;

    for (auto &c : room->computers) {
        if (c.id == computerId) {
            EditComputerDialog dialog(c, this);
            if (dialog.exec() == QDialog::Accepted) {
                c = dialog.resultComputer();
                saveCurrentRoom();
                rebuildGrid();
            }
            return;
        }
    }
}
