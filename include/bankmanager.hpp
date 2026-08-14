#ifndef BANKMANAGER_HPP
#define BANKMANAGER_HPP

#include "Account.hpp"
#include <vector>
#include <string>

class BankManager {
private:
    std::string filePath;
    std::vector<Account> accounts;

    void loadData();
    void saveData() const;
    Account* findAccount(int accNum);
    int generateUniqueAccountNumber();

    // Input Sanitization Helpers
    static int getValidatedInt(const std::string& prompt);
    static double getValidatedDouble(const std::string& prompt);
    static std::string getValidatedString(const std::string& prompt);

public:
    explicit BankManager(const std::string& dbPath = "data/accounts.txt");
    ~BankManager();

    void createAccount();
    void handleDeposit();
    void handleWithdrawal();
    void handleBalanceInquiry();
    void displayAllAccounts();
    void closeAccount();
};

#endif // BANKMANAGER_HPP