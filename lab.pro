QT += core gui widgets qml

TEMPLATE = app
TARGET = grcalc

SOURCES_DIR = src

INCLUDEPATH += .

SOURCES += main.cpp

SOURCES += $$files(src/*.cpp)
HEADERS += $$files(src/*.h)
