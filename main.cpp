#include <QApplication>
#include "SystemManager.h"
#include "LoginWindow.h"
#include <iostream>

using namespace std;

int main(int argc, char *argv[]) {
    // 1. Load data
    SystemManager sysManager;
    sysManager.loadUsers("users.csv");
    sysManager.loadVehicles("vehicles.csv");
    sysManager.loadRentals("rentals.csv");
    
    cout << "System Database loaded securely." << endl;

    // 2. Start Qt GUI App
    QApplication app(argc, argv);

    LoginWindow login(&sysManager);
    login.show();

    int result = app.exec();

    // 3. Save vehicle availability state on exit
    sysManager.saveVehicles("vehicles.csv");
    cout << "Vehicle state saved. Goodbye!" << endl;

    return result;
}