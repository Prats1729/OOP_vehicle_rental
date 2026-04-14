#ifndef SYSTEMMANAGER_H
#define SYSTEMMANAGER_H

#include "User.h"
#include "Vehicle.h"
#include "RentalAgreement.h"
#include <vector>
#include <string>

class SystemManager {
public:
    std::vector<User> customer_list;
    std::vector<Vehicle*> inventory;
    std::vector<RentalAgreement> rental_history;

    void loadVehicles(std::string filename);
    void loadUsers(std::string filename);
    void loadRentals(std::string filename);
    void saveVehicles(std::string filename);
    void saveUsers(std::string filename);
    
    User* findUser(std::string license);
    Vehicle* findVehicle(std::string vehicleId);
    void addUser(User u);
    
    ~SystemManager();
};

#endif
