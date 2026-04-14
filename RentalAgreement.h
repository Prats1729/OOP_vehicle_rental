#ifndef RENTALAGREEMENT_H
#define RENTALAGREEMENT_H

#include "User.h"
#include "Vehicle.h"
#include <string>

class RentalAgreement {
private:
    User customer;
    Vehicle* vehicle;
    int daysRented;
    double totalBill;

public:
    RentalAgreement(User cust, Vehicle* veh, int days);
    
    void printInvoice();
    void saveLog(std::string txtFilename, std::string csvFilename);
    
    double getBill();
    std::string getVehicleID();
    std::string getUserLicense();
};

#endif
