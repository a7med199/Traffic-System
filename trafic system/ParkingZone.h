#pragma once
#include <QString>
#include <QPoint>
#include <QStringList>

// Abstract base class: ParkingZone
// Demonstrates: abstract class, pure virtual getRate(), polymorphism
class ParkingZone {
public:
    ParkingZone(int id, QPoint location, int capacity);
    virtual ~ParkingZone() = default;

    virtual double  getRate()       const = 0;  // EGP per hour
    virtual QString getTypeName()   const = 0;

    bool    parkVehicle(const QString& plate);
    bool    removeVehicle(const QString& plate);
    double  calcFee(const QString& plate, int minutes) const;

    int     getId()          const { return m_id; }
    QPoint  getLocation()    const { return m_location; }
    int     getCapacity()    const { return m_capacity; }
    int     getOccupied()    const { return m_occupied; }
    double  getOccupancyPct()const { return (double)m_occupied / m_capacity * 100.0; }
    bool    isFull()         const { return m_occupied >= m_capacity; }

protected:
    int     m_id;
    QPoint  m_location;
    int     m_capacity;
    int     m_occupied;
};

// Subclass 1 — PublicZone: flat hourly rate, open to all
class PublicZone : public ParkingZone {
public:
    PublicZone(int id, QPoint location, int capacity);
    double  getRate()     const override { return 5.0; }   // 5 EGP/hr
    QString getTypeName() const override { return "Public"; }
};

// Subclass 2 — PrivateZone: premium hourly rate, monitored
class PrivateZone : public ParkingZone {
public:
    PrivateZone(int id, QPoint location, int capacity);
    double  getRate()     const override { return 15.0; }  // 15 EGP/hr
    QString getTypeName() const override { return "Private"; }
};

// Subclass 3 — VIPZone: reserved slots, highest rate, pre-registered plates only
class VIPZone : public ParkingZone {
public:
    VIPZone(int id, QPoint location, int capacity);
    double  getRate()     const override { return 40.0; }  // 40 EGP/hr
    QString getTypeName() const override { return "VIP"; }
    void    registerPlate(const QString& plate);
    bool    isRegistered(const QString& plate) const;

private:
    QStringList m_registeredPlates;
};
