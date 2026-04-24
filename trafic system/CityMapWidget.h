#pragma once
#include <QWidget>
#include "CityManager.h"

// CityMapWidget — Qt custom widget that draws the live city grid
// Demonstrates: Qt painting, custom widget, event handling
class CityMapWidget : public QWidget {
    Q_OBJECT

public:
    explicit CityMapWidget(CityManager* manager, QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

private:
    void drawGrid(QPainter& p);
    void drawTrafficLights(QPainter& p);
    void drawParkingZones(QPainter& p);
    void drawRoads(QPainter& p);

    CityManager* m_manager;
    int          m_cellSize;   // pixels per grid cell
    int          m_gridCols;
    int          m_gridRows;
};
