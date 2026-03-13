QT += core gui sql widgets

greaterThan(QT_MAJOR_VERSION, 5): QT += widgets

CONFIG += c++17

TARGET = ClassManager
TEMPLATE = app

# 默认资源文件
DEFAULT_QMAKE_PATH = $$PWD

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    addpointdialog.cpp

HEADERS += \
    mainwindow.h \
    addpointdialog.h

FORMS += \
    addpointdialog.ui \
    mainwindow.ui

RESOURCES += \
    resources.qrc

# Windows 特定配置
win32 {
    DEFINES += _CRT_SECURE_NO_WARNINGS
}

# 部署配置
qnx {
    target.path = /tmp/$${TARGET}/bin
} else: unix {
    target.path = /opt/$${TARGET}/bin
}
install_target.path = $$target.path
INSTALLS += target
