QT       += core gui widgets
CONFIG   += c++17
TARGET   = SmartCity
TEMPLATE = app

HEADERS += \
    CityManager.h \
    CityMapWidget.h \
    DashboardPanel.h \
    ParkingZone.h \
    Sensor.h \
    TrafficLight.h \
    Vehicle.h

SOURCES += \
    main.cpp \
    CityManager.cpp \
    CityMapWidget.cpp \
    DashboardPanel.cpp \
    ParkingZone.cpp \
    Sensor.cpp \
    TrafficLight.cpp \
    Vehicle.cpp