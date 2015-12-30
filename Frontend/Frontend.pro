#-------------------------------------------------
#
# Project created by QtCreator 2015-12-28T11:03:52
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = Frontend
TEMPLATE = app
CONFIG += c++11

DEFINES += FRONTEND

SOURCES += \
    src/Core.cpp \
    src/main.cpp

HEADERS  += \
    src/Core.hpp

include(../Model/Model.pri)
include(../Request/Request.pri)

INCLUDEPATH += ../
