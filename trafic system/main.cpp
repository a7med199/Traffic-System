#include <QApplication>
#include <QMainWindow>
#include <QHBoxLayout>
#include <QWidget>
#include <QLabel>
#include <QStatusBar>
#include "CityManager.h"
#include "CityMapWidget.h"
#include "DashboardPanel.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Smart City Manager");
    app.setStyle("Fusion");

    // Dark palette
    QPalette dark;
    dark.setColor(QPalette::Window,       QColor("#1a1a2e"));
    dark.setColor(QPalette::WindowText,   Qt::white);
    dark.setColor(QPalette::Base,         QColor("#16213e"));
    dark.setColor(QPalette::AlternateBase,QColor("#0f3460"));
    dark.setColor(QPalette::Text,         Qt::white);
    dark.setColor(QPalette::Button,       QColor("#0f3460"));
    dark.setColor(QPalette::ButtonText,   Qt::white);
    dark.setColor(QPalette::Highlight,    QColor("#e94560"));
    app.setPalette(dark);

    // Main window
    QMainWindow window;
    window.setWindowTitle("Smart City Traffic & Parking Manager");
    window.resize(1100, 620);

    // Central widget with horizontal layout
    auto* central = new QWidget(&window);
    auto* layout  = new QHBoxLayout(central);
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);

    // Create city controller
    auto* manager = new CityManager(&window);
    manager->initializeCity();

    // City map (left) + dashboard (right)
    auto* mapWidget  = new CityMapWidget(manager, central);
    auto* dashboard  = new DashboardPanel(manager, central);

    layout->addWidget(mapWidget, 1);
    layout->addWidget(dashboard, 0);

    window.setCentralWidget(central);
    window.statusBar()->showMessage("Smart City simulation running...");

    // Connect emergency signal to status bar
    QObject::connect(manager, &CityManager::emergencyAlert,
        [&window](int id){
            window.statusBar()->showMessage(
                QString("ALERT: High traffic near light #%1").arg(id), 3000);
        });

    window.show();
    return app.exec();
}
