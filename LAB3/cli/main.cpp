#include <algorithm>
#include <cctype>
#include <exception>
#include <iostream>
#include <limits>
#include <string>
#include "core/CorePeople.h"
#include "accounts/AccountsTransactions.h"
#include "loans/LoansInvestments.h"
#include "operations/OperationsSecurity.h"

int readIntInput() {
    int value = 0;
    while (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a valid number: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

double readDoubleInput() {
    double value = 0.0;
    while (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid amount. Please enter a valid number: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

std::string readTextLine(const std::string& prompt) {
    std::string text;
    std::cout << prompt;
    std::getline(std::cin, text);
    while (text.empty()) {
        std::cout << "Input cannot be empty. " << prompt;
        std::getline(std::cin, text);
    }
    return text;
}

bool isDigitChar(unsigned char ch) {
    return std::isdigit(ch) != 0;
}

bool isValidPhoneNumber(const std::string& phone) {
    if (phone.size() < 11) {
        return false;
    }
    if (phone.size() > 16) {
        return false;
    }
    if (phone.front() != '+') {
        return false;
    }
    return std::all_of(phone.begin() + 1, phone.end(), isDigitChar);
}

std::string readPhoneNumber() {
    std::string phone = readTextLine("Enter client phone (e.g. +375291000001): ");
    while (!isValidPhoneNumber(phone)) {
        std::cout << "[ERROR] Invalid phone format. Must start with '+' followed by 10 to 15 digits.\n";
        phone = readTextLine("Enter client phone (e.g. +375291000001): ");
    }
    return phone;
}

void printMainMenu(const BankClient& client, const CheckingAccount& checking, const SavingsAccount& savings) {
    std::cout << "\n======================================================\n"
              << "        BANKING SYSTEM MANAGEMENT CLI (LAB 3)\n"
              << "   Client: " << client.getFullName() << " | Tier: " << client.getClientTier() << "\n"
              << "   Checking: $" << checking.getBalance() << " | Savings: $" << savings.getBalance() << "\n"
              << "======================================================\n"
              << "1. Register New Bank Client & Verify KYC\n"
              << "2. Deposit Funds into Checking Account\n"
              << "3. Withdraw Funds from Checking Account\n"
              << "4. Execute SWIFT Wire Transfer (Checking -> Savings)\n"
              << "5. Transfer Funds Back (Savings -> Checking)\n"
              << "0. Exit\n"
              << "Select an option: ";
}

int main() {
    int nextClientId = 1;
    BankClient client(nextClientId, "Nathan Binda", 22, "+375291000001", "CD998877", 15000.0);
    client.verifyKyc();

    CheckingAccount checking(101, "BY86AKBB10100000000010000001", client.getId(), 5000.0, "USD", 1000.0, 4000.0);
    SavingsAccount savings(102, "BY86AKBB10100000000010000002", client.getId(), 10000.0, "USD", 4.5, 3);
    int nextTxId = 500;

    bool running = true;
    while (running) {
        printMainMenu(client, checking, savings);
        int choice = readIntInput();
        try {
            if (choice == 1) {
                std::cout << "\n--- New Bank Client Onboarding ---\n";
                std::string fullName = readTextLine("Enter client full name: ");
                std::cout << "Enter client age: ";
                int age = readIntInput();
                std::string phone = readPhoneNumber();std::string passport = readTextLine("Enter passport / ID number (e.g. CD998877): ");
                std::cout << "Enter monthly income ($): ";
                double income = readDoubleInput();
                std::cout << "Enter initial Checking Account deposit ($): ";
                double initialChecking = readDoubleInput();
                std::cout << "Enter initial Savings Account deposit ($): ";
                double initialSavings = readDoubleInput();

                nextClientId++;
                BankClient newClient(nextClientId, fullName, age, phone, passport, income);
                newClient.verifyKyc();

                CheckingAccount newChecking(100 + nextClientId, "BY86AKBB1010000000001000000" + std::to_string(nextClientId),
                                            newClient.getId(), initialChecking, "USD", 1000.0, 4000.0);
                SavingsAccount newSavings(200 + nextClientId, "BY86AKBB1010000000002000000" + std::to_string(nextClientId),
                                          newClient.getId(), initialSavings, "USD", 4.5, 3);

                client = newClient;
                checking = newChecking;
                savings = newSavings;

                std::cout << "[OK] Client '" << client.getFullName() << "' (Tier: " << client.getClientTier()
                          << ") verified & accounts opened!\n";
            } else if (choice == 2) {
                std::cout << "Enter deposit amount ($): ";
                double amount = readDoubleInput();
                checking.deposit(amount);
                std::cout << "[OK] Deposited $" << amount << ". New Checking balance: $" << checking.getBalance() << "\n";
            } else if (choice == 3) {
                std::cout << "Enter withdrawal amount ($): ";
                double amount = readDoubleInput();
                checking.withdraw(amount);
                std::cout << "[OK] Withdrew $" << amount << ". New Checking balance: $" << checking.getBalance() << "\n";
            } else if (choice == 4) {
                std::cout << "Enter SWIFT wire transfer amount ($): ";
                double amount = readDoubleInput();
                nextTxId++;
                WireTransfer swift(nextTxId, "AKBBBY2X", amount, true);
                Transaction tx = swift.execute(checking, savings);
                std::cout << "[OK] Wire Transfer #" << nextTxId << " Status: " << tx.getStatus()
                          << " | Checking: $" << checking.getBalance()
                          << " | Savings: $" << savings.getBalance() << "\n";
            } else if (choice == 5) {
                std::cout << "Enter amount to transfer from Savings to Checking ($): ";
                double amount = readDoubleInput();
                nextTxId++;
                WireTransfer swift(nextTxId, "AKBBBY2X", amount, false);
                Transaction tx = swift.execute(savings, checking);
                std::cout << "[OK] Transfer #" << nextTxId << " Status: " << tx.getStatus()
                          << " | Checking: $" << checking.getBalance()
                          << " | Savings: $" << savings.getBalance() << "\n";
            } else if (choice == 0) {
                running = false;
                std::cout << "Exiting Banking System CLI. Goodbye!\n";
            } else {
                std::cout << "Unknown option. Please select 0-5.\n";
            }
        } catch (const std::exception& ex) {
            std::cout << "[BANKING ERROR] " << ex.what() << "\n";
        }
    }
    return 0;
}
