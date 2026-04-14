#!/bin/bash
# Generate the Qt meta-object code for all windows
moc LoginWindow.h > LoginWindow.moc.cpp
moc DashboardWindow.h > DashboardWindow.moc.cpp

# Compile everything into the executable
g++ main.cpp User.cpp Vehicle.cpp RentalAgreement.cpp SystemManager.cpp \
    LoginWindow.cpp LoginWindow.moc.cpp \
    DashboardWindow.cpp DashboardWindow.moc.cpp \
    -o rental_system \
    -fPIC \
    $(pkg-config --cflags --libs Qt5Widgets)

# Clean up intermediate moc files
rm LoginWindow.moc.cpp DashboardWindow.moc.cpp

echo "Build complete! Run your app with ./rental_system"
