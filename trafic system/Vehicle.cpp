#include "Vehicle.h"

// ── Base class ──────────────────────────────────────────
Vehicle::Vehicle(const QString& plate, const QString& ownerName)
    : m_plate(plate), m_ownerName(ownerName),
      m_entryTime(QDateTime::currentDateTime()) {}

int Vehicle::minutesParked() const {
    return static_cast<int>(m_entryTime.secsTo(QDateTime::currentDateTime()) / 60);
}

QString Vehicle::toString() const {
    return QString("[%1] %2 — Owner: %3 — Entered: %4")
        .arg(getTypeName(), m_plate, m_ownerName,
             m_entryTime.toString("hh:mm:ss"));
}

// ── Car: base rate 10 EGP/hr ───────────────────────────
Car::Car(const QString& plate, const QString& ownerName)
    : Vehicle(plate, ownerName) {}

double Car::calcFee(int minutes) const {
    return 10.0 * minutes / 60.0;   // 10 EGP per hour
}

// ── Motorcycle: 50% discount ──────────────────────────
Motorcycle::Motorcycle(const QString& plate, const QString& ownerName)
    : Vehicle(plate, ownerName) {}

double Motorcycle::calcFee(int minutes) const {
    return 5.0 * minutes / 60.0;    // 5 EGP per hour (50% off)
}
