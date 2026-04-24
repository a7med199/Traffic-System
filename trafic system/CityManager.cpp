#include "CityManager.h"
#include <QRandomGenerator>
#include <algorithm>

CityManager::CityManager(QObject* parent)
    : QObject(parent), m_tickCount(0) {
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &CityManager::onTimerTick);
    m_timer->start(1000);
}

void CityManager::initializeCity() {
    addLight(std::make_unique<TimedLight>(1, QPoint(2, 2), 4));
    addLight(std::make_unique<TimedLight>(2, QPoint(5, 2), 6));
    addLight(std::make_unique<SensorLight>(3, QPoint(2, 5)));
    addLight(std::make_unique<SensorLight>(4, QPoint(5, 5)));
    addLight(std::make_unique<EmergencyLight>(5, QPoint(3, 3)));

    addZone(std::make_unique<PublicZone>(1, QPoint(1, 1), 20));
    addZone(std::make_unique<PublicZone>(2, QPoint(6, 6), 15));
    addZone(std::make_unique<PrivateZone>(3, QPoint(6, 1), 10));
    addZone(std::make_unique<VIPZone>(4, QPoint(1, 6), 5));

    auto* vip = dynamic_cast<VIPZone*>(getZone(4));
    if (vip) {
        vip->registerPlate("VIP-001");
        vip->registerPlate("VIP-002");
    }

    addSensor(std::make_unique<TrafficSensor>(1, QPoint(2, 2), 3));
    addSensor(std::make_unique<TrafficSensor>(2, QPoint(5, 5), 4));
    addSensor(std::make_unique<ParkingSensor>(3, QPoint(1, 1), 1));
    addSensor(std::make_unique<ParkingSensor>(4, QPoint(6, 6), 2));

    getZone(1)->parkVehicle("CAR-101");
    getZone(1)->parkVehicle("CAR-102");
    getZone(3)->parkVehicle("PRI-201");
}

void CityManager::addLight(std::unique_ptr<TrafficLight> light) {
    m_lights.push_back(std::move(light));
}

void CityManager::addZone(std::unique_ptr<ParkingZone> zone) {
    m_zones.push_back(std::move(zone));
}

void CityManager::addSensor(std::unique_ptr<Sensor> sensor) {
    m_sensors.push_back(std::move(sensor));
}

TrafficLight* CityManager::getLight(int id) const {
    for (auto& l : m_lights)
        if (l->getId() == id) return l.get();
    return nullptr;
}

ParkingZone* CityManager::getZone(int id) const {
    for (auto& z : m_zones)
        if (z->getId() == id) return z.get();
    return nullptr;
}

int CityManager::totalParkingCapacity() const {
    int total = 0;
    for (auto& z : m_zones) total += z->getCapacity();
    return total;
}

int CityManager::totalOccupied() const {
    int total = 0;
    for (auto& z : m_zones) total += z->getOccupied();
    return total;
}

double CityManager::averageOccupancy() const {
    int cap = totalParkingCapacity();
    return cap > 0 ? (double)totalOccupied() / cap * 100.0 : 0;
}

void CityManager::onTimerTick() {
    m_tickCount++;

    // FIX 1: Guard against tickCount=0 causing modulo issues at startup
    // (tickCount starts at 1 now so no division issue)

    // Update traffic lights
    for (auto& light : m_lights) {
        // FIX 2: cycleTime must never be 0 — guard before modulo
        int cycle = light->getCycleTime();
        if (cycle > 0 && m_tickCount % cycle == 0)
            light->changeState();
    }

    // Update sensors
    for (auto& sensor : m_sensors) {
        if (auto* ts = dynamic_cast<TrafficSensor*>(sensor.get())) {
            ts->simulateReading();
            // FIX 3: only cast to SensorLight if the linked light actually IS a SensorLight
            TrafficLight* linkedLight = getLight(ts->getLinkedLightId());
            if (auto* sl = dynamic_cast<SensorLight*>(linkedLight))
                sl->setDensity(static_cast<int>(ts->getReading()));

            // FIX 4: TrafficSensor congestion should NOT emit emergencyAlert
            // (congestion != emergency). Use a separate congestionAlert signal instead.
            if (ts->detect())
                emit congestionAlert(ts->getLinkedLightId());
        }
        if (auto* ps = dynamic_cast<ParkingSensor*>(sensor.get())) {
            auto* zone = getZone(ps->getLinkedZoneId());
            if (zone) {
                ps->simulateReading(zone->getOccupied(), zone->getCapacity());
                // FIX 5: only emit zoneFullAlert ONCE when zone becomes full,
                // not every single tick while it stays full
                if (ps->justBecameFull())
                    emit zoneFullAlert(zone->getId(), zone->getTypeName());
            }
        }
    }

    // FIX 6: Random auto-park uses a tracked plate so removeVehicle can find it
    if (m_tickCount % 7 == 0) {
        int zoneIdx = QRandomGenerator::global()->bounded((int)m_zones.size());
        auto& zone = m_zones[zoneIdx];
        if (!zone->isFull()) {
            QString plate = QString("AUTO-%1").arg(m_tickCount);
            zone->parkVehicle(plate);
            m_autoParkedPlates.append({ zoneIdx, plate });  // track it
        }
    }

    // FIX 7: Remove a tracked auto plate — not a hardcoded "AUTO" that never matches
    if (m_tickCount % 11 == 0 && !m_autoParkedPlates.isEmpty()) {
        auto entry = m_autoParkedPlates.takeFirst();
        if (entry.first < (int)m_zones.size())
            m_zones[entry.first]->removeVehicle(entry.second);
    }

    emit cityUpdated();
}

void CityManager::triggerEmergency(int lightId, bool active) {
    if (auto* el = dynamic_cast<EmergencyLight*>(getLight(lightId))) {
        el->triggerEmergency(active);
        if (active) emit emergencyAlert(lightId);
    }
}

void CityManager::parkCar(int zoneId, const QString& plate,
                           const QString& owner, bool isCar) {
    if (auto* zone = getZone(zoneId))
        zone->parkVehicle(plate);
    emit cityUpdated();
}

void CityManager::removeCar(int zoneId, const QString& plate) {
    if (auto* zone = getZone(zoneId))
        zone->removeVehicle(plate);
    emit cityUpdated();
}
