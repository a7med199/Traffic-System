#include "CityMapWidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QToolTip>

CityMapWidget::CityMapWidget(CityManager* manager, QWidget* parent)
    : QWidget(parent), m_manager(manager),
      m_cellSize(72), m_gridCols(8), m_gridRows(8) {
    setMinimumSize(m_cellSize * m_gridCols, m_cellSize * m_gridRows);
    setMouseTracking(true);
    connect(manager, &CityManager::cityUpdated, this, [this]{ update(); });
}

void CityMapWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    drawGrid(p);
    drawRoads(p);
    drawParkingZones(p);
    drawTrafficLights(p);
}

void CityMapWidget::drawGrid(QPainter& p) {
    p.fillRect(rect(), QColor("#1a1a2e"));
    p.setPen(QPen(QColor("#2a2a4a"), 1));
    for (int c = 0; c <= m_gridCols; c++)
        p.drawLine(c * m_cellSize, 0, c * m_cellSize, height());
    for (int r = 0; r <= m_gridRows; r++)
        p.drawLine(0, r * m_cellSize, width(), r * m_cellSize);
}

void CityMapWidget::drawRoads(QPainter& p) {
    // Horizontal and vertical roads at rows/cols 3 and 5
    QColor roadColor("#2d2d2d");
    p.fillRect(0, 3 * m_cellSize, width(), m_cellSize, roadColor);
    p.fillRect(0, 6 * m_cellSize, width(), m_cellSize, roadColor);  // fixed: row 6 not 5
    p.fillRect(3 * m_cellSize, 0, m_cellSize, height(), roadColor);
    p.fillRect(6 * m_cellSize, 0, m_cellSize, height(), roadColor);

    // Road dashes (lane markers)
    QPen dash(QColor("#555"), 2, Qt::DashLine);
    p.setPen(dash);
    int midH1 = 3 * m_cellSize + m_cellSize / 2;
    int midH2 = 6 * m_cellSize + m_cellSize / 2;
    p.drawLine(0, midH1, width(), midH1);
    p.drawLine(0, midH2, width(), midH2);
    int midV1 = 3 * m_cellSize + m_cellSize / 2;
    int midV2 = 6 * m_cellSize + m_cellSize / 2;
    p.drawLine(midV1, 0, midV1, height());
    p.drawLine(midV2, 0, midV2, height());
}

void CityMapWidget::drawParkingZones(QPainter& p) {
    QFont font("Segoe UI", 8, QFont::Bold);
    p.setFont(font);

    for (auto& zone : m_manager->getZones()) {
        int cx = zone->getLocation().x() * m_cellSize + 4;
        int cy = zone->getLocation().y() * m_cellSize + 4;
        int sz = m_cellSize - 8;

        // Color by type
        QColor fill;
        if      (zone->getTypeName() == "Public")  fill = QColor("#1a4a1a");
        else if (zone->getTypeName() == "Private") fill = QColor("#1a2a4a");
        else                                       fill = QColor("#3a1a3a");

        // Highlight if full
        if (zone->isFull()) fill = QColor("#4a1a1a");

        p.fillRect(cx, cy, sz, sz, fill);
        p.setPen(QPen(zone->isFull() ? QColor("#ff4444") : QColor("#44aa44"), 1.5));
        p.drawRect(cx, cy, sz, sz);

        // Zone label
        p.setPen(Qt::white);
        p.drawText(QRect(cx, cy, sz, sz / 2),
                   Qt::AlignCenter, zone->getTypeName());
        // Occupancy bar
        double pct = zone->getOccupancyPct() / 100.0;
        QColor barColor = pct > 0.8 ? QColor("#ff6644") : QColor("#44bb66");
        p.fillRect(cx + 4, cy + sz - 12, (int)((sz - 8) * pct), 8, barColor);
        p.setPen(QPen(QColor("#888"), 0.5));
        p.drawRect(cx + 4, cy + sz - 12, sz - 8, 8);

        // Rate label
        p.setPen(QColor("#aaa"));
        p.drawText(QRect(cx, cy + sz / 2, sz, sz / 2),
                   Qt::AlignCenter,
                   QString("%1/%2").arg(zone->getOccupied()).arg(zone->getCapacity()));
    }
}

void CityMapWidget::drawTrafficLights(QPainter& p) {
    for (auto& light : m_manager->getLights()) {
        int cx = light->getLocation().x() * m_cellSize + m_cellSize / 2;
        int cy = light->getLocation().y() * m_cellSize + m_cellSize / 2;

        // Signal color
        QColor sigColor;
        switch (light->getState()) {
            case SignalState::Red:    sigColor = QColor("#ff3333"); break;
            case SignalState::Yellow: sigColor = QColor("#ffcc00"); break;
            case SignalState::Green:  sigColor = QColor("#33ff66"); break;
        }

        // Outer ring (type indicator)
        QColor ringColor;
        if      (light->getTypeName() == "Timed")     ringColor = QColor("#336699");
        else if (light->getTypeName() == "Sensor")    ringColor = QColor("#996633");
        else                                          ringColor = QColor("#993333");

        p.setBrush(ringColor);
        p.setPen(Qt::NoPen);
        p.drawEllipse(QPoint(cx, cy), 16, 16);

        // Signal light
        p.setBrush(sigColor);
        p.setPen(Qt::NoPen);
        p.drawEllipse(QPoint(cx, cy), 10, 10);

        // Label
        p.setPen(Qt::white);
        QFont f("Segoe UI", 7);
        p.setFont(f);
        p.drawText(QRect(cx - 20, cy + 18, 40, 14),
                   Qt::AlignCenter,
                   light->getTypeName().left(3) + QString::number(light->getId()));
    }
}

void CityMapWidget::mousePressEvent(QMouseEvent* event) {
    int col = event->pos().x() / m_cellSize;
    int row = event->pos().y() / m_cellSize;
    for (auto& light : m_manager->getLights()) {
        if (light->getLocation() == QPoint(col, row)) {
            QToolTip::showText(event->globalPosition().toPoint(),
                QString("Light #%1 [%2]\nState: %3\nCycle: %4s")
                .arg(light->getId())
                .arg(light->getTypeName())
                .arg(light->getColorName())
                .arg(light->getCycleTime()));
        }
    }
    for (auto& zone : m_manager->getZones()) {
        if (zone->getLocation() == QPoint(col, row)) {
            QToolTip::showText(event->globalPosition().toPoint(),
                QString("Zone #%1 [%2]\n%3/%4 occupied\nRate: %5 EGP/hr")
                .arg(zone->getId())
                .arg(zone->getTypeName())
                .arg(zone->getOccupied())
                .arg(zone->getCapacity())
                .arg(zone->getRate()));
        }
    }
}
