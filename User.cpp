#include "User.h"

using namespace std;

User::User() {
    name = "";
    licenseNo = "";
    contact = "";
    password = "";
}

User::User(string n, string l, string c, string p) {
    name = n;
    licenseNo = l;
    contact = c;
    password = p;
}

string User::getName() { return name; }
string User::getLicense() { return licenseNo; }
string User::getContact() { return contact; }
string User::getPassword() { return password; }

// Operator overloading: allows printing User with cout << userObj
ostream& operator<<(ostream& out, User& u) {
    out << "User[Name: " << u.name 
        << ", License: " << u.licenseNo 
        << ", Contact: " << u.contact << "]";
    return out;
}
