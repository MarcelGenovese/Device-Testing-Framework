#-------------------------------------------------
#
# Project created by QtCreator 2015-12-28T11:03:18
#
#-------------------------------------------------

QT       += core

QT       -= gui

TARGET = Backend
CONFIG   += console
CONFIG   -= app_bundle

TEMPLATE = app


SOURCES += \
    src/Core.cpp \
    src/main.cpp \
    src/Config.cpp \
    src/Console.cpp \
    src/Log.cpp \
    src/Frontend.cpp \
    src/Data.cpp \
    src/ConfigChild.cpp \
    src/LogDriver/ConsoleDriver.cpp

include(../Model/Model.pri)
include(../Request/Request.pri)

HEADERS += \
    src/Core.hpp \
    src/Config.hpp \
    src/Console.hpp \
    src/Log.hpp \
    src/Frontend.hpp \
    src/Data.hpp \
    src/ConfigChild.hpp \
    src/ILogDriver.hpp \
    src/LogDriver/ConsoleDriver.hpp

DISTFILES += \
    doc/example_config.xml
