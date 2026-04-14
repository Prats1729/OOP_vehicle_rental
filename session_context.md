# Current Project Context: Vehicle Rental Miniproject

## Goal
Build a strictly Object-Oriented Vehicle Rental System in C++ demonstrating Inheritance, Polymorphism, and Encapsulation for a college assignment.

## Design Rules & Strict Guidelines
- **Syntax Rule**: Do NOT use advanced or high-level C++ syntax (e.g., no class initializer lists starting with `:`. Component assignments must happen explicitly inside the constructor `{ }` body using basic assignments).
- **Structure**: The entire logic is currently implemented securely within a single `main.cpp` file for simplicity, utilizing standard libraries `<iostream>`, `<fstream>`, `<sstream>`, and `<vector>`.

## Current State & Code Architecture
- **User Class**: Fully encapsulated with basic contact data (Name, LicenseNo, Contact).
- **Vehicle Class**: The abstract base class possessing standard `id`, `basePrice`, and `available` properties (with a virtual destructor).
- **Derived Vehicles**: `Car`, `Bike`, and `Bus` implement dynamic polymorphism by safely overriding `calculateRent()` and utilizing unique specific properties internally.
- **RentalAgreement Class**: Bootstraps active associations between a `User` object and a polymorphic `Vehicle*` pointer, processing dynamic transaction calculations.

## Database File Integration
The system elegantly loads structured test data upon compiling `main()`:
1. `vehicles.csv`: Parsed through `loadVehicles()` which intelligently allocates `new Car/Bike/Bus()` depending on the very first column type.
2. `users.csv`: Parsed natively by `loadUsers()`.
3. `rentals.csv`: Parsed through `loadRentals()` tracking active memory relationships based on ID matching.
*(Note: Using `rental.saveLog()`, the system updates both the human-readable `rental_log.txt` AND the program-readable `rentals.csv` simultaneously).*

## Suggested Next Session Steps
- Erase the hard-coded testing block inside `main()`.
- Implement an interactive terminal menu using `switch` and `while` loops so a user can actively navigate the inventory, lease a vehicle securely, and view active logs.
