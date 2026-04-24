#include "Sensor.h"
#include <QRandomGenerator>

Sensor::Sensor(int id, QPoint location)
    : m_id(id), m_location(location), m_reading(0.0) {}

// ── TrafficSensor ──────────────────────────────────────
TrafficSensor::TrafficSensor(int id, QPoint location, int linkedLightId)
    : Sensor(id, location), m_linkedLightId(linkedLightId) {}

void TrafficSensor::simulateReading() {
    m_reading = QRandomGenerator::global()->bounded(100);
}

bool TrafficSensor::detect() {
    return m_reading > 75.0;
}

// ── ParkingSensor ─────────────────────────────────────
ParkingSensor::ParkingSensor(int id, QPoint location, int linkedZoneId)
    : Sensor(id, location), m_linkedZoneId(linkedZoneId),
      m_lastOccupied(0), m_wasFull(false) {}

void ParkingSensor::simulateReading(int occupied, int capacity) {
    m_lastOccupied = occupied;
    m_reading = (capacity > 0) ? (double)occupied / capacity * 100.0 : 0;
}

bool ParkingSensor::detect() {
    return m_reading >= 100.0;
}

// FIX 5: Track the transition from not-full to full
// Returns true ONLY the first tick the zone becomes full, not every tick after
bool ParkingSensor::justBecameFull() {
    bool isFull = (m_reading >= 100.0);
    bool result = isFull && !m_wasFull;  // true only on the transition
    m_wasFull = isFull;                  // update state
    return result;
}
