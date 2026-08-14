#include "../include/BankManager.hpp"
#include <iostream>

void renderBanner() {
    std::cout << "\n==================================================\n";
    std::cout << "        SECURE BANK MANAGEMENT SYSTEM             \n";
    std::cout << "==================================================\n";
    std::cout << " [1] Open New Account\n";
    std::cout << " [2] Deposit Funds\n";
    std::cout << " [3] Withdraw Funds\n";
    std::cout << " [4] Check Account Balance & Details\n";
    std::cout << " [5] Display All Records (Admin View)\n";
    std::cout << " [6] Close Existing Account\n";
    std::cout << " [7] Exit\n";
    std::cout << "==================================================\n";
}

int main() {
    BankManager bank("data/accounts.txt");
    int choice = 0;

    while (choice != 7) {
        renderBanner();
        std::cout << "Select an option (1-7): ";
        
        if (!(std::cin >> choice)) {
            std::cout << "\n[Error] Invalid selection. Please enter a number between 1 and 7.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        std::cin.ignore(10000, '\n');

        switch (choice) {
            case 1: bank.createAccount(); break;
            case 2: bank.handleDeposit(); break;
            case 3: bank.handleWithdrawal(); break;
            case 4: bank.handleBalanceInquiry(); break;
            case 5: bank.displayAllAccounts(); break;
            case 6: bank.closeAccount(); break;
            case 7:
                std::cout << "\nSaving records and exiting application. Goodbye!\n";
                break;
            default:
                std::cout << "\n[Error] Option out of range. Please choose 1 to 7.\n";
        }
    }

    return 0;
}