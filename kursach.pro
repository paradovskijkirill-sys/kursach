QT += core gui widgets
QT += core5compat

CONFIG += c++17

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    toolsdialog.cpp

HEADERS += \
    mainwindow.h \
    toolsdialog.h

FORMS += \
    mainwindow.ui \
    toolsdialog.ui


TARGET = kursach


win32 {
}


release {
    DESTDIR = release
}

debug {
    DESTDIR = debug
}
