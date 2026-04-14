#include "Vehicle.h"

using namespace std;

// --- Vehicle (abstract base) ---
Vehicle::Vehicle() {
    id = "";
    basePrice = 0.0;
    available = true;
}

Vehicle::Vehicle(string i, double p) {
    id = i;
    basePrice = p;
    available = true;
}

Vehicle::~Vehicle() {}

string Vehicle::getID() { return id; }
double Vehicle::getBasePrice() { return basePrice; }
bool Vehicle::isAvailable() { return available; }
void Vehicle::setAvailable(bool a) { available = a; }

// Operator overloading: allows printing Vehicle with cout << vehicleObj
ostream& operator<<(ostream& out, Vehicle& v) {
    out << v.getType() << "[ID: " << v.id 
        << ", Price: $" << v.basePrice 
        << "/day, Available: " << (v.available ? "Yes" : "No") << "]";
    return out;
}

// --- Car ---
Car::Car() {
    seating_capacity = 0;
    fuel_Type = "Unknown";
    engine_capacity = 0;
}

Car::Car(string i, double p, int seats, string fuel, int engine) {
    id = i;
    basePrice = p;
    available = true;
    seating_capacity = seats;
    fuel_Type = fuel;
    engine_capacity = engine;
}

double Car::calculateRent(int days) {
    // Car rent includes a 20% daily surcharge
    return basePrice * days * 1.2;
}

string Car::getType() { return "Car"; }

// --- Bike ---
Bike::Bike() {
    engineCC = 0;
    fuel_tank = 0.0;
    type_of_bike = "Unknown";
}

Bike::Bike(string i, double p, int cc, float tank, string type) {
    id = i;
    basePrice = p;
    available = true;
    engineCC = cc;
    fuel_tank = tank;
    type_of_bike = type;
}

double Bike::calculateRent(int days) {
    // Bikes get a 10% discount
    return basePrice * days * 0.9;
}

string Bike::getType() { return "Bike"; }

// --- Bus ---
Bus::Bus() {
    seating_capacity = 0;
    fuel_type = "Unknown";
}

Bus::Bus(string i, double p, int seats, string fuel) {
    id = i;
    basePrice = p;
    available = true;
    seating_capacity = seats;
    fuel_type = fuel;
}

double Bus::calculateRent(int days) {
    // Buses have a flat maintenance fee added
    return basePrice * days + 50.0;
}

string Bus::getType() { return "Bus"; }
