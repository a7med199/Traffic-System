#pragma once
#include <QWidget>
#include <QLabel>
#include <QTableWidget>
#include <QPushButton>
#include "CityManager.h"

// DashboardPanel — side panel showing live stats and controls
class DashboardPanel : public QWidget {
    Q_OBJECT

public:
    explicit DashboardPanel(CityManager* manager, QWidget* parent = nullptr);

public slots:
    void refresh();

private slots:
    void onParkCarClicked();
    void onEmergencyClicked();

private:
    void setupUi();

    CityManager*  m_manager;
    QLabel*       m_lblCapacity;
    QLabel*       m_lblOccupied;
    QLabel*       m_lblOccupancyPct;
    QTableWidget* m_lightTable;
    QTableWidget* m_zoneTable;
    QPushButton*  m_btnParkCar;
    QPushButton*  m_btnEmergency;
};
