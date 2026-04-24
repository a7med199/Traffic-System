#include "DashboardPanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QInputDialog>
#include <QMessageBox>

DashboardPanel::DashboardPanel(CityManager* manager, QWidget* parent)
    : QWidget(parent), m_manager(manager) {
    setupUi();
    connect(manager, &CityManager::cityUpdated, this, &DashboardPanel::refresh);
    connect(manager, &CityManager::zoneFullAlert, this, [this](int id, const QString& type){
        QMessageBox::warning(this, "Parking Alert",
            QString("Zone #%1 (%2) is FULL!").arg(id).arg(type));
    });

    refresh();
}

void DashboardPanel::setupUi() {
    setMinimumWidth(280);
    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(12);

    // ── Stats group ─────────────────────────────────────
    auto* statsBox = new QGroupBox("City Overview", this);
    auto* statsLayout = new QVBoxLayout(statsBox);
    m_lblCapacity    = new QLabel(statsBox);
    m_lblOccupied    = new QLabel(statsBox);
    m_lblOccupancyPct= new QLabel(statsBox);
    statsLayout->addWidget(m_lblCapacity);
    statsLayout->addWidget(m_lblOccupied);
    statsLayout->addWidget(m_lblOccupancyPct);
    layout->addWidget(statsBox);

    // ── Traffic lights table ────────────────────────────
    auto* lightBox = new QGroupBox("Traffic Lights", this);
    auto* lightLayout = new QVBoxLayout(lightBox);
    m_lightTable = new QTableWidget(0, 4, lightBox);
    m_lightTable->setHorizontalHeaderLabels({"ID", "Type", "State", "Cycle"});
    m_lightTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_lightTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_lightTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_lightTable->setMaximumHeight(150);
    lightLayout->addWidget(m_lightTable);
    layout->addWidget(lightBox);

    // ── Parking zones table ─────────────────────────────
    auto* zoneBox = new QGroupBox("Parking Zones", this);
    auto* zoneLayout = new QVBoxLayout(zoneBox);
    m_zoneTable = new QTableWidget(0, 4, zoneBox);
    m_zoneTable->setHorizontalHeaderLabels({"ID", "Type", "Occ.", "Rate"});
    m_zoneTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_zoneTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_zoneTable->setMaximumHeight(150);
    zoneLayout->addWidget(m_zoneTable);
    layout->addWidget(zoneBox);

    // ── Controls ────────────────────────────────────────
    m_btnParkCar = new QPushButton("Park a Car", this);
    m_btnEmergency = new QPushButton("Toggle Emergency", this);
    m_btnEmergency->setStyleSheet("background-color: #8B0000; color: white;");
    connect(m_btnParkCar,   &QPushButton::clicked, this, &DashboardPanel::onParkCarClicked);
    connect(m_btnEmergency, &QPushButton::clicked, this, &DashboardPanel::onEmergencyClicked);
    layout->addWidget(m_btnParkCar);
    layout->addWidget(m_btnEmergency);
    layout->addStretch();
}

void DashboardPanel::refresh() {
    m_lblCapacity->setText(
        QString("Total capacity: %1 slots").arg(m_manager->totalParkingCapacity()));
    m_lblOccupied->setText(
        QString("Occupied: %1 slots").arg(m_manager->totalOccupied()));
    m_lblOccupancyPct->setText(
        QString("Occupancy: %1%").arg(m_manager->averageOccupancy(), 0, 'f', 1));

    // Refresh lights table
    const auto& lights = m_manager->getLights();
    m_lightTable->setRowCount((int)lights.size());
    for (int i = 0; i < (int)lights.size(); i++) {
        auto& l = lights[i];
        m_lightTable->setItem(i, 0, new QTableWidgetItem(QString::number(l->getId())));
        m_lightTable->setItem(i, 1, new QTableWidgetItem(l->getTypeName()));
        auto* stateItem = new QTableWidgetItem(l->getColorName());
        QColor c = (l->getState() == SignalState::Green)  ? Qt::green :
                   (l->getState() == SignalState::Yellow) ? Qt::yellow : Qt::red;
        stateItem->setBackground(c);
        stateItem->setForeground(Qt::black);
        m_lightTable->setItem(i, 2, stateItem);
        m_lightTable->setItem(i, 3, new QTableWidgetItem(
            QString("%1s").arg(l->getCycleTime())));
    }

    // Refresh zones table
    const auto& zones = m_manager->getZones();
    m_zoneTable->setRowCount((int)zones.size());
    for (int i = 0; i < (int)zones.size(); i++) {
        auto& z = zones[i];
        m_zoneTable->setItem(i, 0, new QTableWidgetItem(QString::number(z->getId())));
        m_zoneTable->setItem(i, 1, new QTableWidgetItem(z->getTypeName()));
        auto* occItem = new QTableWidgetItem(
            QString("%1/%2").arg(z->getOccupied()).arg(z->getCapacity()));
        if (z->isFull()) { occItem->setBackground(QColor("#ff4444")); occItem->setForeground(Qt::white); }
        m_zoneTable->setItem(i, 2, occItem);
        m_zoneTable->setItem(i, 3, new QTableWidgetItem(
            QString("%1 EGP").arg(z->getRate())));
    }
}

void DashboardPanel::onParkCarClicked() {
    bool ok;
    int zoneId = QInputDialog::getInt(this, "Park Car", "Zone ID (1-4):", 1, 1, 4, 1, &ok);
    if (!ok) return;
    QString plate = QInputDialog::getText(this, "Park Car", "Plate number:", QLineEdit::Normal, "CAR-001", &ok);
    if (!ok || plate.isEmpty()) return;
    m_manager->parkCar(zoneId, plate, "Driver", true);
}

void DashboardPanel::onEmergencyClicked() {
    static bool emergencyOn = false;
    emergencyOn = !emergencyOn;
    m_manager->triggerEmergency(5, emergencyOn);  // light ID 5 = EmergencyLight
    m_btnEmergency->setText(emergencyOn ? "Cancel Emergency" : "Toggle Emergency");
}
