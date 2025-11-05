QT       += core gui printsupport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    cameraworker.cpp \
    chartplotter.cpp \
    include/QsLog/QsLog.cpp \
    include/QsLog/QsLogDest.cpp \
    include/QsLog/QsLogDestConsole.cpp \
    include/QsLog/QsLogDestFile.cpp \
    include/QsLog/QsLogDestFunctor.cpp \
    main.cpp \
    mainwindow.cpp \
    qcustomplot.cpp

HEADERS += \
    cameraworker.h \
    chartplotter.h \
    datacontainer.h \
    include/QsLog/QsLog.h \
    include/QsLog/QsLogDest.h \
    include/QsLog/QsLogDestConsole.h \
    include/QsLog/QsLogDestFile.h \
    include/QsLog/QsLogDestFunctor.h \
    include/QsLog/QsLogDisableForThisFile.h \
    include/QsLog/QsLogLevel.h \
    include/vision_basic.h \
    include/vision_sdk.h \
    mainwindow.h \
    qcustomplot.h \
    vision_depth/include/vision_depth.h
INCLUDEPATH += $$PWD/lib
DEPENDPATH += $$PWD/lib
INCLUDEPATH += $$PWD/include
DEPENDPATH += $$PWD/include
FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

win32:CONFIG(release, debug|release): LIBS += -L$$PWD/lib/ -lvision_sdk
else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/lib/ -lvision_sdkd

INCLUDEPATH += $$PWD/include
DEPENDPATH += $$PWD/include

win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$PWD/lib/libvision_sdk.a
else:win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$PWD/lib/libvision_sdkd.a
else:win32:!win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$PWD/lib/vision_sdk.lib
else:win32:!win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$PWD/lib/vision_sdkd.lib

win32:CONFIG(release, debug|release): LIBS += -L$$PWD/lib/ -lopencv_world330
else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/lib/ -lopencv_world330d

INCLUDEPATH += $$PWD/include
DEPENDPATH += $$PWD/include

win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$PWD/lib/libopencv_world330.a
else:win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$PWD/lib/libopencv_world330d.a
else:win32:!win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$PWD/lib/opencv_world330.lib
else:win32:!win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$PWD/lib/opencv_world330d.lib

SUBDIRS += \
    include/QsLog/QsLogSharedLibrary.pro

DISTFILES += \
    include/QsLog/QsLog.pri

win32:CONFIG(release, debug|release): LIBS += -L$$PWD/lib/ -lvision_depth
else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/lib/ -lvision_depthd

INCLUDEPATH += $$PWD/include
DEPENDPATH += $$PWD/include

win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$PWD/lib/libvision_depth.a
else:win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$PWD/lib/libvision_depthd.a
else:win32:!win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$PWD/lib/vision_depth.lib
else:win32:!win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$PWD/lib/vision_depthd.lib
