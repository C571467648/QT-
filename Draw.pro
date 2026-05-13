QT       += core gui
QT       += sql
QT       += axcontainer
QT       += multimedia
Qt       += widgets
RC_ICONS = logo.ico

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    deception.cpp \
    main.cpp \
    mainwindow.cpp \
    oddsspinbox.cpp \
    page_login.cpp \
    progressbar.cpp \
    somename.cpp \
    std_data.cpp \
    std_score.cpp

HEADERS += \
    deception.h \
    mainwindow.h \
    oddsspinbox.h \
    page_login.h \
    progressbar.h \
    somename.h \
    std_data.h \
    std_score.h

FORMS += \
    deception.ui \
    mainwindow.ui \
    page_login.ui \
    progressbar.ui \
    std_data.ui \
    std_score.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc

DISTFILES += \
    res/Rolling sound.mp3
