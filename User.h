#ifndef USER_H
#define USER_H

#include <string>
#include <iostream>

class User {
private:
    std::string name;
    std::string licenseNo;
    std::string contact;
    std::string password;

public:
    User();
    User(std::string n, std::string l, std::string c, std::string p);

    std::string getName();
    std::string getLicense();
    std::string getContact();
    std::string getPassword();

    // Operator overloading: print User with cout << user
    friend std::ostream& operator<<(std::ostream& out, User& u);
};

#endif
