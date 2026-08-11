#include "JsonComputerRepository.h"

#include <QDir>
#include <QFile>
#include <QStandardPaths>
#include <QJsonDocument>
#include <QJsonArray>

JsonComputerRepository::JsonComputerRepository(QString filePath) {
    if (filePath.isEmpty()) {
        QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QDir().mkpath(dir);
        filePath = dir + "/rooms.json";
    }
    m_filePath = filePath;
}

void JsonComputerRepository::ensureLoaded() {
    if (m_loaded) return;
    m_cache.clear();

    QFile file(m_filePath);
    if (file.open(QIODevice::ReadOnly)) {
        auto doc = QJsonDocument::fromJson(file.readAll());
        for (const auto &v : doc.array())
            m_cache.append(Room::fromJson(v.toObject()));
    }
    m_loaded = true;
}

void JsonComputerRepository::persist() {
    QJsonArray arr;
    for (const auto &r : m_cache) arr.append(r.toJson());

    QFile file(m_filePath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        file.write(QJsonDocument(arr).toJson(QJsonDocument::Indented));
    }
}

QVector<Room> JsonComputerRepository::loadRooms() {
    ensureLoaded();
    return m_cache;
}

void JsonComputerRepository::saveRoom(const Room &room) {
    ensureLoaded();
    for (auto &r : m_cache) {
        if (r.id == room.id) {
            r = room;
            persist();
            return;
        }
    }
    m_cache.append(room);
    persist();
}

void JsonComputerRepository::deleteRoom(const QString &roomId) {
    ensureLoaded();
    for (int i = 0; i < m_cache.size(); ++i) {
        if (m_cache[i].id == roomId) {
            m_cache.remove(i);
            break;
        }
    }
    persist();
}
