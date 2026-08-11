#pragma once

#include <QString>
#include <QVector>
#include <QJsonObject>
#include <QJsonArray>
#include "Computer.h"

// A lab room: a name plus a fixed-size collection of computers.
// Resizing the room (see MainWindow::resizeRoom) adds/removes
// trailing computers while preserving existing ones and their state.
struct Room {
    QString id;
    QString name;
    QVector<Computer> computers;

    int computerCount() const { return computers.size(); }

    QJsonObject toJson() const {
        QJsonObject o;
        o["id"] = id;
        o["name"] = name;
        QJsonArray arr;
        for (const auto &c : computers) arr.append(c.toJson());
        o["computers"] = arr;
        return o;
    }

    static Room fromJson(const QJsonObject &o) {
        Room r;
        r.id = o["id"].toString();
        r.name = o["name"].toString();
        for (const auto &v : o["computers"].toArray())
            r.computers.append(Computer::fromJson(v.toObject()));
        return r;
    }
};
