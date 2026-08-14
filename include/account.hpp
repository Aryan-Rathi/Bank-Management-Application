#ifndef ACCOUNT_HPP
#define ACCOUNT_HPP

#include <string>
#include <iostream>
#include <iomanip>
#include <sstream>

class Account {
private:
    int accountNumber;
    std::string holderName;
    std::string pin;
    double balance;
    std::string accountType; // "Savings" or "Current"

public:
    Account();
    Account(int accNum, const std::string& name, const std::string& pinCode, double initialDeposit, const std::string& type);

    // Getters
    int getAccountNumber() const;
    std::string getHolderName() const;
    double getBalance() const;
    std::string getAccountType() const;

    // Security & Operations
    bool authenticate(const std::string& inputPin) const;
    bool deposit(double amount);
    bool withdraw(double amount);

    // Display
    void displayAccountDetails() const;
    void displayRow() const;

    // Serialization for File I/O
    std::string serialize() const;
    static Account deserialize(const std::string& record);
};

#endif // ACCOUNT_HPP