#include "RentalAgreement.h"
#include <iostream>
#include <fstream>
#include <stdexcept>

using namespace std;

RentalAgreement::RentalAgreement(User cust, Vehicle* veh, int days) {
    customer = cust;
    vehicle = veh;
    daysRented = days;

    // Exception handling: guard against null vehicle pointer
    try {
        if (vehicle == nullptr) {
            throw runtime_error("Cannot create rental: Vehicle pointer is null!");
        }
        // Friend access: directly accessing vehicle's protected member basePrice
        totalBill = vehicle->calculateRent(days);
    } catch (exception& e) {
        cout << "Error: " << e.what() << endl;
        totalBill = 0.0;
    }
}

void RentalAgreement::printInvoice() {
    cout << "====================================" << endl;
    cout << "           Rental Invoice           " << endl;
    cout << "====================================" << endl;
    // Using operator<< overloading to print User
    cout << "Customer      : " << customer << endl;
    // Using operator<< overloading to print Vehicle
    cout << "Vehicle       : " << *vehicle << endl;
    cout << "Days Rented   : " << daysRented << " days" << endl;
    cout << "-----------------------------------" << endl;
    // Friend access: directly reading vehicle->basePrice (protected member)
    cout << "Base Price    : $" << vehicle->basePrice << endl;
    cout << "TOTAL AMOUNT  : $" << totalBill << endl;
    cout << "====================================" << endl;
}

void RentalAgreement::saveLog(string txtFilename, string csvFilename) {
    try {
        ofstream out(txtFilename, ios::app);
        if (!out.is_open()) {
            throw runtime_error("Could not open " + txtFilename);
        }
        out << "Customer: " << customer.getName() << ", ";
        out << "License: " << customer.getLicense() << ", ";
        out << "Vehicle: " << vehicle->getID() << ", ";
        out << "Days: " << daysRented << ", ";
        out << "Bill: $" << totalBill << endl;
        out << "-----------------------------------" << endl;
        out.close();

        ofstream csvOut(csvFilename, ios::app);
        if (!csvOut.is_open()) {
            throw runtime_error("Could not open " + csvFilename);
        }
        csvOut << customer.getLicense() << "," 
               << vehicle->getID() << "," 
               << daysRented << "," 
               << totalBill << endl;
        csvOut.close();
    } catch (exception& e) {
        cout << "File Error: " << e.what() << endl;
    }
}

double RentalAgreement::getBill() { return totalBill; }
string RentalAgreement::getVehicleID() { return vehicle->getID(); }
string RentalAgreement::getUserLicense() { return customer.getLicense(); }
