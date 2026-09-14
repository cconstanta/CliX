QT += widgets sql
TARGET = CliX
TEMPLATE = app
CONFIG += c++17

SOURCES += \
    main.cpp \
    session.cpp \
    database.cpp \
    login.cpp \
    registration.cpp \
    shellwindow.cpp \
    dashboard.cpp \
    schedulewindow.cpp \
    workwindow.cpp \
    employeeswindow.cpp \
    financeswindow.cpp \
    salarywindow.cpp \
    payrollwindow.cpp

HEADERS += \
    appstyle.h \
    session.h \
    database.h \
    login.h \
    registration.h \
    shellwindow.h \
    dashboard.h \
    schedulewindow.h \
    workwindow.h \
    employeeswindow.h \
    financeswindow.h \
    salarywindow.h \
    payrollwindow.h

RESOURCES += icons/icons.qrc
