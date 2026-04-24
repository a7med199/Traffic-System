#pragma once
#include <QString>
#include <QDateTime>

// Abstract base class: Vehicle
// Demonstrates: pure virtual calcFee(), operator overloading
class Vehicle {
public:
    Vehicle(const QString& plate, const QString& ownerName);
    virtual ~Vehicle() = default;

    virtual double  calcFee(int minutes)  const = 0;
    virtual QString getTypeName()         const = 0;

    QString     getPlate()     const { return m_plate; }
    QString     getOwner()     const { return m_ownerName; }
    QDateTime   getEntryTime() const { return m_entryTime; }
    int         minutesParked()const;

    // Operator overloading: compare vehicles by plate
    bool operator==(const Vehicle& other) const { return m_plate == other.m_plate; }
    bool operator< (const Vehicle& other) const { return m_plate <  other.m_plate; }

    // Stream-style display
    QString toString() const;

protected:
    QString   m_plate;
    QString   m_ownerName;
    QDateTime m_entryTime;
};

// Subclass 1 — Car: standard fee calculation
class Car : public Vehicle {
public:
    Car(const QString& plate, const QString& ownerName);
    double  calcFee(int minutes) const override;
    QString getTypeName()        const override { return "Car"; }
};

// Subclass 2 — Motorcycle: discounted fee (50% of car rate)
class Motorcycle : public Vehicle {
public:
    Motorcycle(const QString& plate, const QString& ownerName);
    double  calcFee(int minutes) const override;
    QString getTypeName()        const override { return "Motorcycle"; }
};
