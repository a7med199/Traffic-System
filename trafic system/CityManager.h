#pragma once
#include <QObject>
#include <QTimer>
#include <QList>
#include <QPair>
#include <vector>
#include <memory>
#include "TrafficLight.h"
#include "ParkingZone.h"
#include "Vehicle.h"
#include "Sensor.h"

class CityManager : public QObject {
    Q_OBJECT

public:
    explicit CityManager(QObject* parent = nullptr);
    ~CityManager() override = default;

    void initializeCity();

    void addLight(std::unique_ptr<TrafficLight> light);
    TrafficLight* getLight(int id) const;
    const std::vector<std::unique_ptr<TrafficLight>>& getLights() const { return m_lights; }

    void addZone(std::unique_ptr<ParkingZone> zone);
    ParkingZone* getZone(int id) const;
    const std::vector<std::unique_ptr<ParkingZone>>& getZones() const { return m_zones; }

    void addSensor(std::unique_ptr<Sensor> sensor);

    int    totalParkingCapacity() const;
    int    totalOccupied()        const;
    double averageOccupancy()     const;

signals:
    void cityUpdated();
    void zoneFullAlert(int zoneId, const QString& zoneName);
    void emergencyAlert(int lightId);
    void congestionAlert(int lightId);   // FIX 4: separate from emergency

public slots:
    void onTimerTick();
    void triggerEmergency(int lightId, bool active);
    void parkCar(int zoneId, const QString& plate, const QString& owner, bool isCar);
    void removeCar(int zoneId, const QString& plate);

private:
    std::vector<std::unique_ptr<TrafficLight>> m_lights;
    std::vector<std::unique_ptr<ParkingZone>>  m_zones;
    std::vector<std::unique_ptr<Sensor>>       m_sensors;
    QTimer* m_timer;
    int     m_tickCount;

    // FIX 7: track auto-parked plates so we can remove them properly
    QList<QPair<int, QString>> m_autoParkedPlates;
};
