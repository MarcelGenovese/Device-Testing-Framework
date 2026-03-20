#-------------------------------------------------
#
# Project created by QtCreator 2015-12-28T11:03:52
#
#-------------------------------------------------

GIT_VERSION = $$system(git --git-dir $$PWD/../.git --work-tree $$PWD describe --always --tags)
DEFINES += GIT_VERSION=\\\"$$GIT_VERSION\\\"

QT       += core gui websockets script quickwidgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = Frontend
TEMPLATE = app
CONFIG += c++11
DEFINES += FRONTEND

SOURCES += \
    src/Core.cpp \
    src/main.cpp \
    src/Form/LoginForm.cpp \
    src/Form/SplashForm.cpp \
    src/Backend.cpp \
    src/Model/HostModel.cpp \
    src/Form/MainForm.cpp \
    src/Form/AccountControlForm.cpp \
    src/Form/ProgramControlForm.cpp \
    src/Form/ModuleControlForm.cpp \
    src/Form/LogControlForm.cpp \
    src/Form/DesignerForm.cpp \
    src/Form/ScriptExceptionForm.cpp \
    src/Form/ReportControlForm.cpp \
    src/Form/InterfaceControl.cpp \
    src/Form/HtmlDesignerForm.cpp \
    src/Form/TemplateControlForm.cpp \
    src/Form/AboutForm.cpp \
    src/QmlProvider.cpp \
    src/Form/DebugLogForm.cpp

HEADERS  += \
    src/Core.hpp \
    src/Form/LoginForm.hpp \
    src/Form/SplashForm.hpp \
    src/Backend.hpp \
    src/Model/HostModel.hpp \
    src/Form/MainForm.hpp \
    src/Form/AccountControlForm.hpp \
    src/Form/ProgramControlForm.hpp \
    src/Form/ModuleControlForm.hpp \
    src/Form/LogControlForm.hpp \
    src/Form/DesignerForm.hpp \
    src/Form/ScriptExceptionForm.hpp \
    src/Form/ReportControlForm.hpp \
    src/Form/InterfaceControl.hpp \
    src/Form/HtmlDesignerForm.hpp \
    src/Form/TemplateControlForm.hpp \
    src/Form/AboutForm.hpp \
    src/QmlProvider.hpp \
    src/Form/DebugLogForm.hpp

include(../Model/Model.pri)
include(../Request/Request.pri)
include(lib/MG/MG.pri)

INCLUDEPATH += ../

TRANSLATIONS = i18n/de_DE.ts

FORMS += \
    src/Form/LoginForm.ui \
    src/Form/MainForm.ui \
    src/Form/AccountControlForm.ui \
    src/Form/ProgramControlForm.ui \
    src/Form/ModuleControlForm.ui \
    src/Form/LogControlForm.ui \
    src/Form/DesignerForm.ui \
    src/Form/ScriptExceptionForm.ui \
    src/Form/ReportControlForm.ui \
    src/Form/InterfaceControl.ui \
    src/Form/HtmlDesignerForm.ui \
    src/Form/TemplateControlForm.ui \
    src/Form/AboutForm.ui \
    src/Form/DebugLogForm.ui

RESOURCES += \
    img.qrc \
    bin.qrc \
    i18n.qrc

DISTFILES += \
    i18n/de_DE.ts

target.path += /home/willich/
INSTALLS += target
