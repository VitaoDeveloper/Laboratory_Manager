#pragma once

#include <QMainWindow>
#include <QVector>
#include <memory>
#include "Room.h"
#include "IComputerRepository.h"

class QGridLayout;
class QComboBox;
class QWidget;
class ComputerWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(std::unique_ptr<IComputerRepository> repository, QWidget *parent = nullptr);

private slots:
    void onNewRoom();
    void onResizeRoom();
    void onDeleteRoom();
    void onRoomSelected(int index);
    void onComputerClicked(const QString &computerId);

private:
    std::unique_ptr<IComputerRepository> m_repository;
    QVector<Room> m_rooms;
    int m_currentRoomIndex = -1;

    QComboBox *m_roomSelector;
    QWidget *m_gridContainer;
    QGridLayout *m_gridLayout;

    void rebuildRoomSelector();
    void rebuildGrid();
    void saveCurrentRoom();
    Room *currentRoom();
    int columnsForCount(int count) const;
};
