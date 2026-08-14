# Bank Management Application (C++)

A robust, console-based banking application written in modern C++ (C++17) utilizing Object-Oriented Programming (OOP) principles, clean modular architecture, and file persistence.

## Project Structure

```text
bank-management-system-cpp/
├── include/
│   ├── Account.hpp          # Account class interface
│   └── BankManager.hpp      # Manager & operations interface
├── src/
│   ├── Account.cpp          # Account implementation & serialization
│   ├── BankManager.cpp      # File I/O, validation & business logic
│   └── main.cpp             # Entry point & interactive CLI menu
├── data/
│   └── .gitkeep             # Placeholder for data folder
├── .gitignore
├── LICENSE
└── README.md
```
## Key Features
- Account Lifecycle: Create accounts with automatic unique 5-digit ID generation.

- PIN-Protected Transactions: Strict authentication required for deposits, withdrawals, balance checks, and account closure.

- Persistent Data Store: File-based data storage (data/accounts.txt) using delimited record serialization.

- Input Sanitization: Built-in safeguards preventing stream corruption from invalid characters or negative values.

- Formatted Tabular Views: Structured console tables using std::setw and std::fixed.

## Compilation and Execution 

### Prerequisites
- GCC / G++ (supporting C++17 or higher) or Clang / MSVC
- Make or CMake (Optional)

### Linux / macOS:
 ```bash
 # 1. Ensure the data directory exists
 mkdir -p data

 # 2. Compile with optimization and standard warnings enabled
 g++ -std=c++17 -Wall -Wextra -Iinclude src/Account.cpp src/BankManager.cpp src/main.cpp -o BankSystem

 # 3. Run the executable
 ./BankSystem
```
### Windows 
 ```bash
 # 1. Compile
g++ -std=c++17 -Wall -Wextra -Iinclude src/Account.cpp src/BankManager.cpp src/main.cpp -o BankSystem.exe

# 2. Run
.\BankSystem.exe
