#pragma once
#include <QString>
#include <QPoint>

enum class SignalState { Red, Yellow, Green };

// Abstract base class: TrafficLight
// Demonstrates: abstract class, pure virtual, encapsulation, virtual destructor
class TrafficLight {
public:
    TrafficLight(int id, QPoint location);
    virtual ~TrafficLight() = default;

    virtual void    changeState()       = 0;
    virtual QString getTypeName() const = 0;

    int         getId()        const { return m_id; }
    QPoint      getLocation()  const { return m_location; }
    SignalState getState()     const { return m_state; }
    int         getCycleTime() const { return m_cycleTime; }
    QString     getColorName() const;

protected:
    int         m_id;
    QPoint      m_location;
    SignalState m_state;
    int         m_cycleTime;
};

// Subclass 1 — TimedLight: fixed interval Red -> Green -> Yellow -> Red
class TimedLight : public TrafficLight {
public:
    TimedLight(int id, QPoint location, int cycleSeconds = 5);
    void    changeState()         override;
    QString getTypeName() const   override { return "Timed"; }
};

// Subclass 2 — SensorLight: adapts cycle to vehicle density
class SensorLight : public TrafficLight {
public:
    SensorLight(int id, QPoint location);
    void    changeState()             override;
    QString getTypeName()       const override { return "Sensor"; }
    void    setDensity(int density);
    int     getDensity()        const { return m_density; }

private:
    int m_density;
};

// Subclass 3 — EmergencyLight: overrides all others to green on emergency
class EmergencyLight : public TrafficLight {
public:
    EmergencyLight(int id, QPoint location);
    void    changeState()             override;
    QString getTypeName()       const override { return "Emergency"; }
    void    triggerEmergency(bool active);
    bool    isEmergencyActive() const { return m_emergencyActive; }

private:
    bool m_emergencyActive;
};
