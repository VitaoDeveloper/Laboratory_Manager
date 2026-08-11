#pragma once

#include <QString>
#include <QStringList>
#include <QJsonObject>
#include <QJsonArray>

// Fixed operational status of a machine. Kept small and unambiguous;
// free-form context goes in `notes`/`tags` instead of growing this enum.
enum class ComputerStatus {
    Free,
    InUse,
    Maintenance,
    Offline
};

inline QString statusToString(ComputerStatus s) {
    switch (s) {
        case ComputerStatus::Free:        return "free";
        case ComputerStatus::InUse:       return "in_use";
        case ComputerStatus::Maintenance: return "maintenance";
        case ComputerStatus::Offline:     return "offline";
    }
    return "free";
}

inline ComputerStatus statusFromString(const QString &s) {
    if (s == "in_use")      return ComputerStatus::InUse;
    if (s == "maintenance") return ComputerStatus::Maintenance;
    if (s == "offline")     return ComputerStatus::Offline;
    return ComputerStatus::Free;
}

// A single machine in a lab room. `position` is its index in the
// dashboard grid (0-based, row-major), independent of `id` so
// computers can be reordered without renumbering.
struct Computer {
    QString id;             // stable identifier (uuid), assigned locally or by the future API
    int position = 0;
    QString name;           // user-defined label, e.g. "PC-04" or "Estação Ana"
    ComputerStatus status = ComputerStatus::Free;
    QStringList tags;       // custom labels, e.g. "sem mouse", "reservado"
    QString notes;          // free-text observation

    QJsonObject toJson() const {
        QJsonObject o;
        o["id"] = id;
        o["position"] = position;
        o["name"] = name;
        o["status"] = statusToString(status);
        o["tags"] = QJsonArray::fromStringList(tags);
        o["notes"] = notes;
        return o;
    }

    static Computer fromJson(const QJsonObject &o) {
        Computer c;
        c.id = o["id"].toString();
        c.position = o["position"].toInt();
        c.name = o["name"].toString();
        c.status = statusFromString(o["status"].toString());
        for (const auto &v : o["tags"].toArray())
            c.tags << v.toString();
        c.notes = o["notes"].toString();
        return c;
    }
};
