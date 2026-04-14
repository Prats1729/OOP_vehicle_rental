#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
#include <iostream>

// Forward declaration
class RentalAgreement;

class Vehicle {
protected:
    std::string id;
    double basePrice;
    bool available;

public:
    Vehicle();
    Vehicle(std::string i, double p);
    virtual ~Vehicle();

    std::string getID();
    double getBasePrice();
    bool isAvailable();
    void setAvailable(bool a);

    // Pure virtual function: makes Vehicle an abstract class
    // Every child class MUST override this
    virtual double calculateRent(int days) = 0;

    // Virtual method to identify the vehicle type
    virtual std::string getType() = 0;

    // Friend: RentalAgreement can access private members directly
    friend class RentalAgreement;

    // Operator overloading: print Vehicle with cout << vehicle
    friend std::ostream& operator<<(std::ostream& out, Vehicle& v);
};

class Car : public Vehicle {
    int seating_capacity;
    std::string fuel_Type;
    int engine_capacity;

public:
    Car();
    Car(std::string i, double p, int seats, std::string fuel, int engine);
    double calculateRent(int days);
    std::string getType();
};

class Bike : public Vehicle {
private:
    int engineCC;
    float fuel_tank;
    std::string type_of_bike;

public:
    Bike();
    Bike(std::string i, double p, int cc, float tank, std::string type);
    double calculateRent(int days);
    std::string getType();
};

class Bus : public Vehicle {
private:
    int seating_capacity;
    std::string fuel_type;

public:
    Bus();
    Bus(std::string i, double p, int seats, std::string fuel);
    double calculateRent(int days);
    std::string getType();
};

#endif
