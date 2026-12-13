#ifndef BANKING_OPERATIONS_SECURITY_H
#define BANKING_OPERATIONS_SECURITY_H

#include <string>
#include <vector>

class BankAccount;
class BankCard;
class BankClient;

class BankBranch {
private:
    std::string branchCode;
    std::string city;
    std::string address;
    int activeClients;
public:
    BankBranch(const std::string& branchCode, const std::string& city, const std::string& address);
    std::string getBranchCode() const { return branchCode; }
    void registerClient();
    void removeClient();
    double calculateClientDensity(int maxCapacity) const;
};

class AtmMachine {
private:
    int atmId;
    std::string location;
    double cashAvailable;
    bool online;
public:
    AtmMachine(int atmId, const std::string& location, double initialCash);
    double getCashAvailable() const { return cashAvailable; }
    bool isOnline() const { return online; }
    void dispenseCash(BankAccount& account, BankCard& card, int pin, double amount);
    void refillCash(double amount);
    void setOnlineStatus(bool status);
};

class SafeDepositBox {
private:
    int boxNumber;
    int assignedClientId;
    bool occupied;
    double annualRent;
public:
    SafeDepositBox(int boxNumber, double annualRent);
    bool isOccupied() const { return occupied; }
    void assignToClient(int clientId);
    void releaseBox();
};

class BankVault {
private:
    int vaultId;
    double cashReserves;
    int totalBoxes;
    int occupiedBoxes;
public:
    BankVault(int vaultId, double initialReserves, int totalBoxes);
    double getCashReserves() const { return cashReserves; }
    void depositReserves(double amount);
    void withdrawReserves(double amount);
    void allocateBoxSlot();
};

class BranchBudget {
private:
    std::string branchCode;
    double allocatedFunds;
    double spentAmount;
public:
    BranchBudget(const std::string& branchCode, double allocatedFunds);
    double getRemainingFunds() const { return allocatedFunds - spentAmount; }
    void spendFunds(double amount);
    void addBudgetAllocation(double amount);
};

class FraudAlert {
private:
    int alertId;
    int accountId;
    double flaggedAmount;
    int severityLevel;
    bool resolved;
public:
    FraudAlert(int alertId, int accountId, double flaggedAmount, int severityLevel);
    bool isHighSeverity() const { return severityLevel >= 4; }
    bool isResolved() const { return resolved; }
    void markResolved();
};

class FraudDetector {
private:
    double suspiciousAmountThreshold;
    int alertsGenerated;
public:
    explicit FraudDetector(double suspiciousAmountThreshold);
    bool isTransactionSuspicious(double amount, bool foreignCountry) const;
    FraudAlert createAlert(int alertId, int accountId, double amount, bool foreignCountry);
};

class AuditLog {
private:
    int logId;
    std::vector<std::string> entries;
public:
    explicit AuditLog(int logId);
    void recordEntry(const std::string& actionDescription);
    int getEntriesCount() const { return static_cast<int>(entries.size()); }
    void clearLogs();
};

class AuditReport {
private:
    int reportId;
    std::string branchCode;
    bool compliancePassed;
    int resolvedAlertsCount;
public:
    AuditReport(int reportId, const std::string& branchCode, bool compliancePassed, int resolvedAlertsCount);
    bool isCompliant() const { return compliancePassed; }
    std::string generateSummary() const;
};

class AccountStatement {
private:
    int statementId;
    int accountId;
    std::string periodLabel;
    double openingBalance;
    double closingBalance;
public:
    AccountStatement(int statementId, int accountId, const std::string& periodLabel,
                     double openingBalance, double closingBalance);
    double calculateNetChange() const;
    bool hasPositiveGrowth() const;
};

class NotificationGateway {
private:
    std::string channel;
    int messagesSent;
public:
    explicit NotificationGateway(const std::string& channel);
    void sendSecuritySms(const std::string& phone, const std::string& message);
    int getMessagesSent() const { return messagesSent; }
};

class CentralBankSystem {
private:
    std::string systemName;
    double baseRefinancingRate;
    int registeredBranches;
public:
    CentralBankSystem(const std::string& systemName, double baseRefinancingRate);
    void updateRefinancingRate(double newRate);
    void registerBranch();
    double calculateInterbankFee(double transferAmount) const;
};

class AtmMaintenanceTicket {
private:
    int ticketId;
    int targetAtmId;
    double repairCost;
    bool completed;
public:
    AtmMaintenanceTicket(int ticketId, int targetAtmId, double repairCost);
    bool isCompleted() const { return completed; }
    void completeRepair(BranchBudget& budget, AtmMachine& atm);
    void addComponentCost(double extraCost);
};

class ExchangeDesk {
private:
    int deskId;
    std::string branchCode;
    double cashPoolUsd;
    int exchangesCount;
public:
    ExchangeDesk(int deskId, const std::string& branchCode, double initialCashPool);
    double exchangeToLocal(double usdAmount, double rate);
    void replenishUsdPool(double amount);
};

class ComplianceChecklist {
private:
    int checklistId;
    bool kycChecked;
    bool amlChecked;
    bool taxChecked;
public:
    explicit ComplianceChecklist(int checklistId);
    void verifyAll(const BankClient& client);
    bool isFullyPassed() const;
};

class RiskAssessmentModel {
private:
    std::string modelVersion;
    double baseRiskWeight;
    int evaluationsRun;
public:
    RiskAssessmentModel(const std::string& modelVersion, double baseRiskWeight);
    double computeClientRiskScore(double debtRatio, bool hasAlerts);
    bool isHighRiskProfile(double riskScore) const;
};

class InterbankClearingHouse {
private:
    std::string clearingCode;
    double pendingVolume;
    int settledBatches;
public:
    explicit InterbankClearingHouse(const std::string& clearingCode);
    void submitTransfer(double amount);
    double settleDailyBatch(CentralBankSystem& centralBank);
};

class ClientFeedbackTicket {
private:
    int feedbackId;
    int clientId;
    int satisfactionScore;
    bool closed;
public:
    ClientFeedbackTicket(int feedbackId, int clientId, int satisfactionScore);
    bool isPositive() const;
    void closeTicket();
};

class BranchSchedule {
private:
    std::string branchCode;
    int openHour;
    int closeHour;
    bool weekendOpen;
public:
    BranchSchedule(const std::string& branchCode, int openHour, int closeHour, bool weekendOpen);
    bool isOpenAtHour(int hour, bool isWeekend) const;
    void extendEveningHours(int extraHours);
};

class LoanCollateralRegistry {
private:
    int registryId;
    int registeredItemsCount;
    double totalPledgedValuation;
public:
    explicit LoanCollateralRegistry(int registryId);
    void registerValuation(double assetValue);
    double calculateAverageValuation() const;
};
class BranchSchedule {
private:
    std::string branchCode;
    int openHour;
    int closeHour;
    bool weekendOpen;
public:
    BranchSchedule(const std::string& branchCode, int openHour, int closeHour, bool weekendOpen);
    bool isOpenAtHour(int hour, bool isWeekend) const;
    void extendEveningHours(int extraHours);
};

class LoanCollateralRegistry {
private:
    int registryId;
    int registeredItemsCount;
    double totalPledgedValuation;
public:
    explicit LoanCollateralRegistry(int registryId);
    void registerValuation(double assetValue);
    double calculateAverageValuation() const;
};


#endif
