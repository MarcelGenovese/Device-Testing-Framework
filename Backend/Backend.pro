#-------------------------------------------------
#
# Project created by QtCreator 2015-12-28T11:03:18
#
#-------------------------------------------------

GIT_VERSION = $$system(git --git-dir $$PWD/../.git --work-tree $$PWD describe --always --tags)
DEFINES += GIT_VERSION=\\\"$$GIT_VERSION\\\"

QT       += core
QT       += sql
QT       -= gui
QT       += websockets
QT       += network
QT       += script

TARGET = Backend
CONFIG   += console
CONFIG   -= app_bundle
CONFIG += c++11

TEMPLATE = app

DEFINES += BACKEND

SOURCES += \
    src/Core.cpp \
    src/main.cpp \
    src/Config.cpp \
    src/Console.cpp \
    src/Log.cpp \
    src/Frontend.cpp \
    src/Data.cpp \
    src/ConfigChild.cpp \
    src/LogDriver/ConsoleDriver.cpp \
    src/ConfigDriver/XMLDriver.cpp \
    src/DataDriver/MySQLDriver.cpp \
    src/Devices.cpp \
    src/Device.cpp \
    src/DeviceDriver/ModbusTcpDriver.cpp \
    src/LogDriver/DataDriver.cpp \
    src/Script.cpp \
    src/DeviceDriver/SSHDriver.cpp \
    src/Report.cpp \
    src/DeviceDriver/FileDriver.cpp \
    src/LogDriver/Net.cpp \
    src/DeviceDriver/JsonDriver.cpp \
    src/DeviceDriver/PiFaceDriver.cpp

HEADERS += \
    src/Core.hpp \
    src/Config.hpp \
    src/Console.hpp \
    src/Log.hpp \
    src/Frontend.hpp \
    src/Data.hpp \
    src/ConfigChild.hpp \
    src/ILogDriver.hpp \
    src/LogDriver/ConsoleDriver.hpp \
    src/IConfigDriver.hpp \
    src/ConfigDriver/XMLDriver.hpp \
    src/DataDriver/MySQLDriver.hpp \
    src/IDataDriver.hpp \
    src/Devices.hpp \
    src/Device.hpp \
    src/IDeviceDriver.hpp \
    src/DeviceDriver/ModbusTcpDriver.hpp \
    src/LogDriver/DataDriver.hpp \
    src/Script.hpp \
    src/DeviceDriver/SSHDriver.hpp \
    src/Report.hpp \
    src/DeviceDriver/FileDriver.hpp \
    src/LogDriver/Net.hpp \
    src/DeviceDriver/JsonDriver.hpp \
    src/DeviceDriver/PiFaceDriver.hpp

DISTFILES += \
    doc/example_config.xml \
    doc/data.sql \
    doc/README

include(../Model/Model.pri)
include(../Request/Request.pri)

unix: LIBS += -lmodbus
unix: LIBS += -lssh

#linux-arm-gnueabi-g++ {
    unix: LIBS += -lpiface-1.0
#}

INCLUDEPATH += ../

win32: LIBS += -LC:/libssh/lib/ -llibssh

INCLUDEPATH += C:/libssh/include
DEPENDPATH += C:/libssh/include

win32: LIBS += -LC:/libmodbus/lib/ -llibmodbus

INCLUDEPATH += C:/libmodbus/include
DEPENDPATH += C:/libmodbus/include

target.path += /home/willich/
INSTALLS += target
