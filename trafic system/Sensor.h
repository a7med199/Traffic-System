#pragma once
#include <QString>
#include <QPoint>

class Sensor {
public:
    Sensor(int id, QPoint location);
    virtual ~Sensor() = default;

    virtual bool    detect()      = 0;
    virtual QString getTypeName() const = 0;

    int    getId()       const { return m_id; }
    QPoint getLocation() const { return m_location; }
    double getReading()  const { return m_reading; }

protected:
    int    m_id;
    QPoint m_location;
    double m_reading;
};

class TrafficSensor : public Sensor {
public:
    TrafficSensor(int id, QPoint location, int linkedLightId);
    bool    detect()           override;
    QString getTypeName()      const override { return "Traffic"; }
    int     getLinkedLightId() const { return m_linkedLightId; }
    void    simulateReading();

private:
    int m_linkedLightId;
};

class ParkingSensor : public Sensor {
public:
    ParkingSensor(int id, QPoint location, int linkedZoneId);
    bool    detect()                           override;
    QString getTypeName()                      const override { return "Parking"; }
    int     getLinkedZoneId()                  const { return m_linkedZoneId; }
    void    simulateReading(int occupied, int capacity);
    bool    justBecameFull();   // FIX 5: only true on the FIRST tick zone fills

private:
    int  m_linkedZoneId;
    int  m_lastOccupied;
    bool m_wasFull;             // tracks previous full state
};
