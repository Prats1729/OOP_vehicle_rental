// Simple car rental system demo
// This program shows basic OOP concepts: classes, inheritance, and file output

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// ----------- User class: stores customer information -----------
class User {
private:
    string name;
    string licenseNo;
    string contact;

public:
    User() : name(""), licenseNo(""), contact("") {}
    User(string n, string l, string c) : name(n), licenseNo(l), contact(c) {}

    string getName() const { return name; }
    string getLicense() const { return licenseNo; }
    string getContact() const { return contact; }
};

// ----------- Vehicle base class: common car data -----------
class Vehicle {
protected:
    string id;
    double basePrice;
    bool available;

public:
    Vehicle() : id(""), basePrice(0.0), available(true) {}
    Vehicle(string i, double p) : id(i), basePrice(p), available(true) {}

    string getID() const { return id; }
    double getBasePrice() const { return basePrice; }
    bool isAvailable() const { return available; }
    void setAvailable(bool a) { available = a; }

    // Rent cost for a number of days (different vehicles may override this)
    virtual double calculateRent(int days) const {
        return basePrice * days;
    }
};

// ----------- Car class: extends Vehicle -----------
class Car : public Vehicle {
public:
    Car() : Vehicle() {}
    Car(string i, double p) : Vehicle(i, p) {}

    double calculateRent(int days) const override {
        // Car rent includes a 20% daily surcharge
        return basePrice * days * 1.2;
    }
};

// ----------- Rental agreement: records a rental transaction -----------
class RentalAgreement {
private:
    User customer;
    Vehicle* vehicle;       // pointer to the rented vehicle
    int daysRented;
    double totalBill;

public:
    // Constructor automatically calculates the bill
    RentalAgreement(const User& cust, Vehicle* veh, int days)
        : customer(cust), vehicle(veh), daysRented(days) {
        if (vehicle) {
            totalBill = vehicle->calculateRent(days);
        } else {
            totalBill = 0.0;
        }
    }

    // Prints the invoice to console
    void printInvoice() const {
        cout << "====================================" << endl;
        cout << "           Rental Invoice           " << endl;
        cout << "====================================" << endl;
        cout << "Customer Name : " << customer.getName() << endl;
        cout << "License No    : " << customer.getLicense() << endl;
        cout << "Contact       : " << customer.getContact() << endl;
        cout << "Vehicle ID    : " << vehicle->getID() << endl;
        cout << "Base Price    : $" << vehicle->getBasePrice() << endl;
        cout << "Days Rented   : " << daysRented << " days" << endl;
        cout << "-----------------------------------" << endl;
        cout << "TOTAL AMOUNT  : $" << totalBill << endl;
        cout << "====================================" << endl;
    }

    // Saves the rental details to a log file
    void saveLog(const string& filename) const {
        ofstream out(filename, ios::app);
        if (out.is_open()) {
            out << "Customer: " << customer.getName() << ", ";
            out << "License: " << customer.getLicense() << ", ";
            out << "Vehicle: " << vehicle->getID() << ", ";
            out << "Days: " << daysRented << ", ";
            out << "Bill: $" << totalBill << endl;
            out << "-----------------------------------" << endl;
            out.close();
        }
    }
};

int main() {
    // Create a customer
    User alice("Alice Johnson", "L98765", "555-1234");

    // Create a car to rent
    Car sedan("C001", 200.0);  // ID, base price

    // Record a 3‑day rental
    RentalAgreement rental(alice, &sedan, 3);

    // Show invoice on screen
    rental.printInvoice();

    // Save rental record to a file
    rental.saveLog("rental_log.txt");
    cout << "rental log file saved"<< endl;
    return 0;
}