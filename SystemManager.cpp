#include "SystemManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

using namespace std;

void SystemManager::loadVehicles(string filename) {
    try {
        ifstream file(filename);
        if (!file.is_open()) {
            throw runtime_error("Could not open " + filename);
        }

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            string type, id, temp;
            double price;
            bool avail;
            
            getline(ss, type, ',');
            getline(ss, id, ',');
            getline(ss, temp, ','); price = stod(temp);
            getline(ss, temp, ','); avail = (temp == "1");

            Vehicle* v = nullptr;
            if (type == "Car") {
                v = new Car(id, price, 5, "Petrol", 1500);
            }
            else if (type == "Bike") {
                v = new Bike(id, price, 150, 12.0, "Standard");
            }
            else if (type == "Bus") {
                v = new Bus(id, price, 40, "Diesel");
            }

            if (v != nullptr) {
                v->setAvailable(avail);
                inventory.push_back(v);
            }
        }
        file.close();
        cout << "Loaded " << inventory.size() << " vehicles." << endl;
    } catch (exception& e) {
        cout << "Vehicle Load Error: " << e.what() << endl;
    }
}

void SystemManager::loadUsers(string filename) {
    try {
        ifstream file(filename);
        if (!file.is_open()) {
            throw runtime_error("Could not open " + filename);
        }

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string name, license, contact, password;
            getline(ss, name, ',');
            getline(ss, license, ',');
            getline(ss, contact, ',');
            getline(ss, password, ',');
            User u(name, license, contact, password);
            customer_list.push_back(u);
        }
        file.close();
        cout << "Loaded " << customer_list.size() << " users." << endl;
    } catch (exception& e) {
        cout << "User Load Error: " << e.what() << endl;
    }
}

void SystemManager::loadRentals(string filename) {
    try {
        ifstream file(filename);
        if (!file.is_open()) return;

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string license, vehicleId, temp;
            int days;
            getline(ss, license, ',');
            getline(ss, vehicleId, ',');
            getline(ss, temp, ',');
            days = stoi(temp);
            
            User* matchedUser = findUser(license);
            Vehicle* matchedVehicle = findVehicle(vehicleId);

            if (matchedUser && matchedVehicle) {
                RentalAgreement r(*matchedUser, matchedVehicle, days);
                rental_history.push_back(r);
            }
        }
        file.close();
        cout << "Loaded " << rental_history.size() << " rentals." << endl;
    } catch (exception& e) {
        cout << "Rental Load Error: " << e.what() << endl;
    }
}

void SystemManager::saveVehicles(string filename) {
    try {
        ofstream file(filename);
        if (!file.is_open()) {
            throw runtime_error("Could not save to " + filename);
        }
        for (int i = 0; i < (int)inventory.size(); i++) {
            file << inventory[i]->getType() << ","
                 << inventory[i]->getID() << ","
                 << inventory[i]->getBasePrice() << ","
                 << (inventory[i]->isAvailable() ? "1" : "0") << endl;
        }
        file.close();
    } catch (exception& e) {
        cout << "Vehicle Save Error: " << e.what() << endl;
    }
}

void SystemManager::saveUsers(string filename) {
    try {
        ofstream file(filename);
        if (!file.is_open()) {
            throw runtime_error("Could not save to " + filename);
        }
        for (int i = 0; i < (int)customer_list.size(); i++) {
            file << customer_list[i].getName() << ","
                 << customer_list[i].getLicense() << ","
                 << customer_list[i].getContact() << ","
                 << customer_list[i].getPassword() << endl;
        }
        file.close();
    } catch (exception& e) {
        cout << "User Save Error: " << e.what() << endl;
    }
}

User* SystemManager::findUser(string license) {
    for (int i = 0; i < (int)customer_list.size(); i++) {
        if (customer_list[i].getLicense() == license) {
            return &customer_list[i];
        }
    }
    return nullptr;
}

Vehicle* SystemManager::findVehicle(string vehicleId) {
    for (int i = 0; i < (int)inventory.size(); i++) {
        if (inventory[i]->getID() == vehicleId) {
            return inventory[i];
        }
    }
    return nullptr;
}

void SystemManager::addUser(User u) {
    customer_list.push_back(u);
    saveUsers("users.csv");
}

SystemManager::~SystemManager() {
    for (int i = 0; i < (int)inventory.size(); i++) {
        delete inventory[i];
    }
}
