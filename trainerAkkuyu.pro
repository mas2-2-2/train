#-------------------------------------------------
#
# Project created by QtCreator 2024-11-11T14:32:02
#
#-------------------------------------------------

QT       += core gui sql network serialbus

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = trainerAkkuyu
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

TRANSLATIONS += \
    Translations/translate_en.ts

LIBS += -lpcap #/usr/lib/x86_64-linux-gnu/libpcap.a

SOURCES += \
    ImitationModel/Devices/gaugesensordevice.cpp \
    ImitationModel/Mech/argmech.cpp \
    ImitationModel/Mech/bridgemech.cpp \
    ImitationModel/Mech/fagmech.cpp \
    ImitationModel/Mech/igenericmech.cpp \
    ImitationModel/Mech/ldmmmmech.cpp \
    ImitationModel/Mech/mmrotmech.cpp \
    ImitationModel/Mech/otherdiscsignalsmech.cpp \
    ImitationModel/Mech/trolleymech.cpp \
    ImitationModel/Mech/tvmmech.cpp \
    ImitationModel/Mech/tvmrotmech.cpp \
    ImitationModel/Modbus/modbustcpclass.cpp \
    ImitationModel/ethernetexecute.cpp \
    aboutappdlg.cpp \
    form_imss.cpp \
    form_tvms.cpp \
        main.cpp \
        trainerdlg.cpp \
    ImitationModel/Devices/encoderdevice.cpp \
    ImitationModel/Devices/genericdiscretsignal.cpp \
    ImitationModel/modelmp.cpp \
    dbconnection.cpp \
    translatedlg.cpp

HEADERS += \
    ImitationModel/Devices/gaugesensordevice.h \
    ImitationModel/Headers/mechstruct.h \
    ImitationModel/Headers/modbusstructs.h \
    ImitationModel/Mech/argmech.h \
    ImitationModel/Mech/bridgemech.h \
    ImitationModel/Mech/fagmech.h \
    ImitationModel/Mech/igenericmech.h \
    ImitationModel/Mech/ldmmmmech.h \
    ImitationModel/Mech/mmrotmech.h \
    ImitationModel/Mech/otherdiscsignalsmech.h \
    ImitationModel/Mech/trolleymech.h \
    ImitationModel/Mech/tvmmech.h \
    ImitationModel/Mech/tvmrotmech.h \
    ImitationModel/Modbus/modbustcpclass.h \
    ImitationModel/ethernetexecute.h \
    aboutappdlg.h \
    form_imss.h \
    form_tvms.h \
        trainerdlg.h \
    ImitationModel/Devices/encoderdevice.h \
    ImitationModel/Devices/genericdiscretsignal.h \
    ImitationModel/imitmodelstructdef.h \
    ImitationModel/modelmp.h \
    dbconnection.h \
    ImitationModel/Headers/dbinfo.h \
    ImitationModel/Headers/csgustructs.h \
    translatedlg.h \
    ui_form_imss.h \
    ui_form_tvms.h

FORMS += \
        aboutappdlg.ui \
        form_imss.ui \
        form_tvms.ui \
        trainerdlg.ui \
        translatedlg.ui
