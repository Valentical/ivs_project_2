QT       += core gui widgets
CONFIG   += c++17
DEFINES += QT_BUILD
TARGET    = calculator
TEMPLATE  = app

SOURCES  += main.cpp \
            mainwindow.cpp \
            ../calc.cpp \
            ../matlib.cpp

HEADERS  += mainwindow.h \
            calc.h \
            ../matlib.h