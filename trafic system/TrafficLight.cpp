#include "TrafficLight.h"
#include <QRandomGenerator>

// ── Base class ──────────────────────────────────────────
TrafficLight::TrafficLight(int id, QPoint location)
    : m_id(id), m_location(location),
      m_state(SignalState::Red), m_cycleTime(5) {}

QString TrafficLight::getColorName() const {
    switch (m_state) {
        case SignalState::Red:    return "Red";
        case SignalState::Yellow: return "Yellow";
        case SignalState::Green:  return "Green";
    }
    return "Unknown";
}

// ── TimedLight ─────────────────────────────────────────
TimedLight::TimedLight(int id, QPoint location, int cycleSeconds)
    : TrafficLight(id, location) {
    m_cycleTime = cycleSeconds;
    m_state = SignalState::Red;
}

// Cycles: Red -> Green -> Yellow -> Red (fixed)
void TimedLight::changeState() {
    switch (m_state) {
        case SignalState::Red:    m_state = SignalState::Green;  break;
        case SignalState::Green:  m_state = SignalState::Yellow; break;
        case SignalState::Yellow: m_state = SignalState::Red;    break;
    }
}

// ── SensorLight ────────────────────────────────────────
SensorLight::SensorLight(int id, QPoint location)
    : TrafficLight(id, location), m_density(20) {
    m_state = SignalState::Green;
}

void SensorLight::setDensity(int density) {
    m_density = qBound(0, density, 100);
    // High density -> shorter green cycle (adapt timing)
    m_cycleTime = (m_density > 60) ? 3 : (m_density > 30) ? 5 : 8;
}

// Polymorphic: smarter state logic based on traffic density
void SensorLight::changeState() {
    if (m_density > 70) {
        // Heavy traffic: stay green longer, skip yellow
        m_state = (m_state == SignalState::Red) ? SignalState::Green : SignalState::Red;
    } else {
        // Normal cycle
        switch (m_state) {
            case SignalState::Red:    m_state = SignalState::Green;  break;
            case SignalState::Green:  m_state = SignalState::Yellow; break;
            case SignalState::Yellow: m_state = SignalState::Red;    break;
        }
    }
}

// ── EmergencyLight ─────────────────────────────────────
EmergencyLight::EmergencyLight(int id, QPoint location)
    : TrafficLight(id, location), m_emergencyActive(false) {
    m_state = SignalState::Red;
}

void EmergencyLight::triggerEmergency(bool active) {
    m_emergencyActive = active;
    if (active) m_state = SignalState::Green;  // force green immediately
}

// Emergency overrides: always green during emergency, else normal cycle
void EmergencyLight::changeState() {
    if (m_emergencyActive) {
        m_state = SignalState::Green;  // stays green — override
    } else {
        switch (m_state) {
            case SignalState::Red:    m_state = SignalState::Green;  break;
            case SignalState::Green:  m_state = SignalState::Yellow; break;
            case SignalState::Yellow: m_state = SignalState::Red;    break;
        }
    }
}
