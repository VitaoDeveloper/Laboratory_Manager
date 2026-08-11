#pragma once

#include "Room.h"
#include <QVector>

// Port that decouples the UI from persistence. Today it's implemented
// by JsonComputerRepository (local file, acts as a stand-in for the API).
// Once the NestJS REST API is ready, add an ApiComputerRepository that
// implements this same interface — MainWindow won't need to change.
//
// Suggested REST contract for the future API implementation:
//   GET    /rooms                     -> Room[]
//   POST   /rooms                     { name, computerCount } -> Room
//   PUT    /rooms/:id                 { name?, computerCount? } -> Room
//   DELETE /rooms/:id
//   PUT    /rooms/:id/computers/:cid  { name?, status?, tags?, notes? } -> Computer
class IComputerRepository {
public:
    virtual ~IComputerRepository() = default;

    virtual QVector<Room> loadRooms() = 0;
    virtual void saveRoom(const Room &room) = 0;
    virtual void deleteRoom(const QString &roomId) = 0;
};
