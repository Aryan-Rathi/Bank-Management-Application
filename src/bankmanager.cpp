#include "../include/BankManager.hpp"
#include <fstream>
#include <limits>
#include <random>

BankManager::BankManager(const std::string& dbPath) : filePath(dbPath) {
    loadData();
}

BankManager::~BankManager() {
    saveData();
}

void BankManager::loadData() {
    accounts.clear();
    std::ifstream inFile(filePath);
    if (!inFile.is_open()) return;

    std::string line;
    while (std::getline(inFile, line)) {
        if (!line.empty()) {
            accounts.push_back(Account::deserialize(line));
        }
    }
    inFile.close();
}

void BankManager::saveData() const {
    std::ofstream outFile(filePath, std::ios::trunc);
    if (!outFile.is_open()) {
        std::cerr << "[Error] Unable to persist account data to: " << filePath << "\n";
        return;
    }

    for (const auto& acc : accounts) {
        outFile << acc.serialize() << "\n";
    }
    outFile.close();
}

Account* BankManager::findAccount(int accNum) {
    for (auto& acc : accounts) {
        if (acc.getAccountNumber() == accNum) {
            return &acc;
        }
    }
    return nullptr;
}

int BankManager::generateUniqueAccountNumber() {
    int newAccNum;
    bool exists;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dis(10001, 99999);

    do {
        newAccNum = dis(gen);
        exists = (findAccount(newAccNum) != nullptr);
    } while (exists);

    return newAccNum;
}

int BankManager::getValidatedInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "[Invalid input] Please enter a valid number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

double BankManager::getValidatedDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "[Invalid input] Please enter a positive numerical amount.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string BankManager::getValidatedString(const std::string& prompt) {
    std::string value;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, value);
        if (!value.empty()) return value;
        std::cout << "[Invalid input] Field cannot be empty.\n";
    }
}

void BankManager::createAccount() {
    std::cout << "\n=== Create New Account ===\n";
    std::string name = getValidatedString("Enter Account Holder Name: ");
    std::string pin = getValidatedString("Set 4-Digit Security PIN: ");
    
    std::string type;
    while (true) {
        type = getValidatedString("Account Type (Savings/Current): ");
        if (type == "Savings" || type == "Current" || type == "savings" || type == "current") {
            type[0] = std::toupper(type[0]);
            break;
        }
        std::cout << "Invalid account type. Choose 'Savings' or 'Current'.\n";
    }

    double initialDeposit = getValidatedDouble("Enter Initial Deposit Amount: $");

    int accNumber = generateUniqueAccountNumber();
    accounts.emplace_back(accNumber, name, pin, initialDeposit, type);
    saveData();

    std::cout << "\n[Success] Account created successfully!\n";
    std::cout << "Your Generated Account Number is: " << accNumber << "\n";
}

void BankManager::handleDeposit() {
    std::cout << "\n=== Deposit Funds ===\n";
    int accNum = getValidatedInt("Enter Account Number: ");
    Account* acc = findAccount(accNum);

    if (!acc) {
        std::cout << "[Error] Account not found.\n";
        return;
    }

    std::string pin = getValidatedString("Enter Security PIN: ");
    if (!acc->authenticate(pin)) {
        std::cout << "[Access Denied] Incorrect PIN.\n";
        return;
    }

    double amount = getValidatedDouble("Enter Deposit Amount: $");
    if (acc->deposit(amount)) {
        saveData();
        std::cout << "[Success] Deposited $" << std::fixed << std::setprecision(2) << amount << " successfully.\n";
        std::cout << "Updated Balance: $" << acc->getBalance() << "\n";
    } else {
        std::cout << "[Error] Deposit amount must be greater than zero.\n";
    }
}

void BankManager::handleWithdrawal() {
    std::cout << "\n=== Withdraw Funds ===\n";
    int accNum = getValidatedInt("Enter Account Number: ");
    Account* acc = findAccount(accNum);

    if (!acc) {
        std::cout << "[Error] Account not found.\n";
        return;
    }

    std::string pin = getValidatedString("Enter Security PIN: ");
    if (!acc->authenticate(pin)) {
        std::cout << "[Access Denied] Incorrect PIN.\n";
        return;
    }

    double amount = getValidatedDouble("Enter Withdrawal Amount: $");
    if (acc->withdraw(amount)) {
        saveData();
        std::cout << "[Success] Withdrew $" << std::fixed << std::setprecision(2) << amount << " successfully.\n";
        std::cout << "Remaining Balance: $" << acc->getBalance() << "\n";
    } else {
        std::cout << "[Error] Transaction rejected. Insufficient funds or invalid amount.\n";
    }
}

void BankManager::handleBalanceInquiry() {
    std::cout << "\n=== Balance Inquiry ===\n";
    int accNum = getValidatedInt("Enter Account Number: ");
    Account* acc = findAccount(accNum);

    if (!acc) {
        std::cout << "[Error] Account not found.\n";
        return;
    }

    std::string pin = getValidatedString("Enter Security PIN: ");
    if (!acc->authenticate(pin)) {
        std::cout << "[Access Denied] Incorrect PIN.\n";
        return;
    }

    acc->displayAccountDetails();
}

void BankManager::displayAllAccounts() {
    if (accounts.empty()) {
        std::cout << "\n[Notice] No active accounts found in records.\n";
        return;
    }

    std::cout << "\n============================================================\n";
    std::cout << std::left << std::setw(12) << "Acc No"
              << std::setw(24) << "Holder Name"
              << std::setw(14) << "Type"
              << "Balance\n";
    std::cout << "------------------------------------------------------------\n";

    for (const auto& acc : accounts) {
        acc.displayRow();
    }
    std::cout << "============================================================\n";
}

void BankManager::closeAccount() {
    std::cout << "\n=== Close Account ===\n";
    int accNum = getValidatedInt("Enter Account Number to Close: ");

    for (auto it = accounts.begin(); it != accounts.end(); ++it) {
        if (it->getAccountNumber() == accNum) {
            std::string pin = getValidatedString("Enter Security PIN: ");
            if (!it->authenticate(pin)) {
                std::cout << "[Access Denied] Incorrect PIN.\n";
                return;
            }

            accounts.erase(it);
            saveData();
            std::cout << "[Success] Account #" << accNum << " has been permanently closed.\n";
            return;
        }
    }
    std::cout << "[Error] Account not found.\n";
}