#ifndef BANKING_ACCOUNTS_TRANSACTIONS_H
#define BANKING_ACCOUNTS_TRANSACTIONS_H

#include <string>
#include <vector>

class BankClient;

class CurrencyRate {
private:
    std::string sourceCurrency;
    std::string targetCurrency;
    double exchangeRate;
public:
    CurrencyRate(const std::string& sourceCurrency, const std::string& targetCurrency, double exchangeRate);
    double convert(double amount) const;
    void updateRate(double newRate);
};

class IbanValidator {
public:
    static void validateOrThrow(const std::string& iban);
    static std::string extractCountryCode(const std::string& iban);
};

class BankAccount {
protected:
    int accountId;
    std::string iban;
    int ownerId;
    double balance;
    std::string currency;
    bool frozen;
public:
    BankAccount(int accountId, const std::string& iban, int ownerId, double initialBalance, const std::string& currency);
    virtual ~BankAccount() = default;
    int getAccountId() const { return accountId; }
    std::string getIban() const { return iban; }
    double getBalance() const { return balance; }
    bool isFrozen() const { return frozen; }
    virtual void deposit(double amount);
    virtual void withdraw(double amount);
    void freezeAccount(const std::string& reason);
    void unfreezeAccount();
};

class CheckingAccount : public BankAccount {
private:
    double overdraftLimit;
    double dailyTransferCap;
    double transferredToday;
public:
    CheckingAccount(int accountId, const std::string& iban, int ownerId, double initialBalance,
                    const std::string& currency, double overdraftLimit, double dailyTransferCap);
    void withdraw(double amount) override;
    void resetDailyCounter();
    double getAvailableWithOverdraft() const;
};

class SavingsAccount : public BankAccount {
private:
    double annualInterestRate;
    int withdrawalsThisMonth;
    int maxFreeWithdrawals;
public:
    SavingsAccount(int accountId, const std::string& iban, int ownerId, double initialBalance,
                   const std::string& currency, double annualInterestRate, int maxFreeWithdrawals);
    void withdraw(double amount) override;
    double accrueMonthlyInterest();
    void resetMonthlyWithdrawals();
};

class DepositCertificate {
private:
    int certificateId;
    int ownerId;
    double principalAmount;
    double fixedRatePercent;
    int termMonths;
    bool matured;
public:
    DepositCertificate(int certificateId, int ownerId, double principalAmount, double fixedRatePercent, int termMonths);
    double calculateMaturityPayout() const;
    void markMatured();
    double redeemEarlyWithPenalty() const;
};

class BankCard {
protected:
    std::string cardNumber;
    int linkedAccountId;
    int pinHash;
    int failedPinAttempts;
    bool blocked;
public:
    BankCard(const std::string& cardNumber, int linkedAccountId, int pinCode);
    virtual ~BankCard() = default;
    bool isBlocked() const { return blocked; }
    void verifyPin(int enteredPin);
    void blockCard();
    void unblockCard();
};

class DebitCard : public BankCard {
private:
    double dailyPosLimit;
    double spentToday;
public:
    DebitCard(const std::string& cardNumber, int linkedAccountId, int pinCode, double dailyPosLimit);
    void payAtTerminal(BankAccount& account, double amount, int pin);
    void resetDailySpend();
};

class CreditCard : public BankCard {
private:
    double creditLimit;
    double currentDebt;
    double aprPercent;
public:
    CreditCard(const std::string& cardNumber, int linkedAccountId, int pinCode, double creditLimit, double aprPercent);
    void chargePurchase(double amount, int pin);
    void repayDebt(BankAccount& sourceAccount, double amount);
    double getAvailableCredit() const;
};

class Transaction {
private:
    int transactionId;
    std::string sourceIban;
    std::string targetIban;
    double amount;
    std::string status;
public:
    Transaction(int transactionId, const std::string& sourceIban, const std::string& targetIban, double amount);
    std::string getStatus() const { return status; }
    void markCompleted();
    void markFailed();
};

class WireTransfer {
private:
    int transferId;
    std::string swiftBic;
    double amount;
    bool international;
public:
    WireTransfer(int transferId, const std::string& swiftBic, double amount, bool international);
    double calculateFee() const;
    Transaction execute(BankAccount& sender, BankAccount& receiver);
};

class StandingOrder {
private:
    int orderId;
    double recurringAmount;
    int intervalDays;
    bool active;
public:
    StandingOrder(int orderId, double recurringAmount, int intervalDays);
    bool isActive() const { return active; }
    void executeCycle(BankAccount& sender, BankAccount& receiver);
    void cancelOrder();
};

#endif
