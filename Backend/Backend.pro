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


SOURCES += main.cpp

include(../Model/Model.pri)
include(../Request/Request.pri)
