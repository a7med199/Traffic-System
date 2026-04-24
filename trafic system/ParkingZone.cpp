#include "ParkingZone.h"
#include <QStringList>

// ── Base class ──────────────────────────────────────────
ParkingZone::ParkingZone(int id, QPoint location, int capacity)
    : m_id(id), m_location(location),
      m_capacity(capacity), m_occupied(0) {}

bool ParkingZone::parkVehicle(const QString& plate) {
    if (isFull()) return false;
    m_occupied++;
    return true;
}

bool ParkingZone::removeVehicle(const QString& plate) {
    if (m_occupied <= 0) return false;
    m_occupied--;
    return true;
}

double ParkingZone::calcFee(const QString& plate, int minutes) const {
    // Fee = rate (per hour) * minutes / 60
    return getRate() * minutes / 60.0;
}

// ── PublicZone ────────────────────────────────────────
PublicZone::PublicZone(int id, QPoint location, int capacity)
    : ParkingZone(id, location, capacity) {}

// ── PrivateZone ───────────────────────────────────────
PrivateZone::PrivateZone(int id, QPoint location, int capacity)
    : ParkingZone(id, location, capacity) {}

// ── VIPZone ───────────────────────────────────────────
VIPZone::VIPZone(int id, QPoint location, int capacity)
    : ParkingZone(id, location, capacity) {}

void VIPZone::registerPlate(const QString& plate) {
    if (!m_registeredPlates.contains(plate))
        m_registeredPlates.append(plate);
}

bool VIPZone::isRegistered(const QString& plate) const {
    return m_registeredPlates.contains(plate);
}
