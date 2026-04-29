QT       += core gui widgets
CONFIG   += c++17
DEFINES  += QT_BUILD
TARGET    = calculator
TEMPLATE  = app

SOURCES  += main.cpp \
            mainwindow.cpp \
            helpdialog.cpp \
            quitdialog.cpp \
            ../calc.cpp \
            ../matlib.cpp

HEADERS  += mainwindow.h \
            helpdialog.h \
            quitdialog.h \
            ../calc.h \
            ../matlib.h

RESOURCES += resources.qrc