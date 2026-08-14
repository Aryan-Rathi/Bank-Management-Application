#include "../include/Account.hpp"

Account::Account() 
    : accountNumber(0), holderName(""), pin("0000"), balance(0.0), accountType("Savings") {}

Account::Account(int accNum, const std::string& name, const std::string& pinCode, double initialDeposit, const std::string& type)
    : accountNumber(accNum), holderName(name), pin(pinCode), balance(initialDeposit), accountType(type) {}

int Account::getAccountNumber() const { return accountNumber; }
std::string Account::getHolderName() const { return holderName; }
double Account::getBalance() const { return balance; }
std::string Account::getAccountType() const { return accountType; }

bool Account::authenticate(const std::string& inputPin) const {
    return this->pin == inputPin;
}

bool Account::deposit(double amount) {
    if (amount <= 0) return false;
    balance += amount;
    return true;
}

bool Account::withdraw(double amount) {
    if (amount <= 0 || amount > balance) return false;
    balance -= amount;
    return true;
}

void Account::displayAccountDetails() const {
    std::cout << "\n----------------------------------------\n";
    std::cout << " Account Details\n";
    std::cout << "----------------------------------------\n";
    std::cout << " Account Number : " << accountNumber << "\n";
    std::cout << " Account Holder : " << holderName << "\n";
    std::cout << " Account Type   : " << accountType << "\n";
    std::cout << " Total Balance  : $" << std::fixed << std::setprecision(2) << balance << "\n";
    std::cout << "----------------------------------------\n";
}

void Account::displayRow() const {
    std::cout << std::left << std::setw(12) << accountNumber
              << std::setw(24) << holderName
              << std::setw(14) << accountType
              << "$" << std::fixed << std::setprecision(2) << balance << "\n";
}

std::string Account::serialize() const {
    return std::to_string(accountNumber) + "|" +
           holderName + "|" +
           pin + "|" +
           std::to_string(balance) + "|" +
           accountType;
}

Account Account::deserialize(const std::string& record) {
    std::stringstream ss(record);
    std::string accNumStr, name, pinCode, balStr, type;

    if (std::getline(ss, accNumStr, '|') &&
        std::getline(ss, name, '|') &&
        std::getline(ss, pinCode, '|') &&
        std::getline(ss, balStr, '|') &&
        std::getline(ss, type)) {
        return Account(std::stoi(accNumStr), name, pinCode, std::stod(balStr), type);
    }
    return Account();
}