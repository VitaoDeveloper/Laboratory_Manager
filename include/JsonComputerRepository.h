#pragma once

#include "IComputerRepository.h"
#include <QString>

// Persists rooms to a JSON file in the user's app-data directory.
// Stands in for the future API-backed repository: same interface,
// swappable at construction time in main.cpp.
class JsonComputerRepository : public IComputerRepository {
public:
    explicit JsonComputerRepository(QString filePath = {});

    QVector<Room> loadRooms() override;
    void saveRoom(const Room &room) override;
    void deleteRoom(const QString &roomId) override;

private:
    QString m_filePath;
    QVector<Room> m_cache;
    bool m_loaded = false;

    void ensureLoaded();
    void persist();
};
