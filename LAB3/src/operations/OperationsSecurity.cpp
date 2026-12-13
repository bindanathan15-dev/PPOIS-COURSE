#include "operations/OperationsSecurity.h"
#include "core/Constants.h"
#include "exceptions/BankingException.h"
#include "accounts/AccountsTransactions.h"

BankBranch::BankBranch(const std::string& branchCode, const std::string& city, const std::string& address)
    : branchCode(branchCode), city(city), address(address), activeClients(0) {
    if (branchCode.empty() || city.empty()) {
        throw BankingException("Branch code and city cannot be empty.");
    }
}

void BankBranch::registerClient() {
    activeClients++;
}

void BankBranch::removeClient() {
    if (activeClients > 0) {
        activeClients--;
    }
}

double BankBranch::calculateClientDensity(int maxCapacity) const {
    if (maxCapacity <= 0) {
        return 0.0;
    }
    return (static_cast<double>(activeClients) / static_cast<double>(maxCapacity)) * 100.0;
}

AtmMachine::AtmMachine(int atmId, const std::string& location, double initialCash)
    : atmId(atmId), location(location), cashAvailable(initialCash), online(true) {
    if (initialCash < 0.0) {
        throw AtmOutOfCashException("Initial ATM cash cannot be negative.");
    }
}

void AtmMachine::dispenseCash(BankAccount& account, BankCard& card, int pin, double amount) {
    if (!online) {
        throw AtmOutOfCashException("ATM is currently offline.");
    }
    card.verifyPin(pin);
    if (amount <= 0.0 || amount > BankingConstants::MAX_DAILY_ATM_LIMIT) {
        throw DailyLimitExceededException("ATM withdrawal exceeds daily limit.");
    }
    if (amount > cashAvailable) {
        throw AtmOutOfCashException("ATM does not have sufficient physical banknotes.");
    }
    account.withdraw(amount);
    cashAvailable -= amount;
}

void AtmMachine::refillCash(double amount) {
    if (amount <= 0.0) {
        throw AtmOutOfCashException("ATM refill amount must be positive.");
    }
    cashAvailable += amount;
}

void AtmMachine::setOnlineStatus(bool status) {
    online = status;
}

SafeDepositBox::SafeDepositBox(int boxNumber, double annualRent)
    : boxNumber(boxNumber), assignedClientId(-1), occupied(false), annualRent(annualRent) {
    if (boxNumber <= 0 || annualRent <= 0.0) {
        throw BankingException("Safe deposit box number and rent must be positive.");
    }
}

void SafeDepositBox::assignToClient(int clientId) {
    if (occupied) {
        throw VaultCapacityException("Safe deposit box is already occupied.");
    }
    assignedClientId = clientId;
    occupied = true;
}

void SafeDepositBox::releaseBox() {
    assignedClientId = -1;
    occupied = false;
}

BankVault::BankVault(int vaultId, double initialReserves, int totalBoxes)
    : vaultId(vaultId), cashReserves(initialReserves), totalBoxes(totalBoxes), occupiedBoxes(0) {
    if (initialReserves < 0.0 || totalBoxes <= 0) {
        throw VaultCapacityException("Invalid vault reserves or box count.");
    }
}

void BankVault::depositReserves(double amount) {
    if (amount <= 0.0) {
        throw InsufficientFundsException("Vault deposit amount must be positive.");
    }
    cashReserves += amount;
}

void BankVault::withdrawReserves(double amount) {
    if (cashReserves - amount < BankingConstants::VAULT_MIN_RESERVE) {
        throw VaultCapacityException("Withdrawal violates mandatory vault minimum reserve.");
    }
    cashReserves -= amount;
}

void BankVault::allocateBoxSlot() {
    if (occupiedBoxes >= totalBoxes) {
        throw VaultCapacityException("All vault safe deposit boxes are occupied.");
    }
    occupiedBoxes++;
}

BranchBudget::BranchBudget(const std::string& branchCode, double allocatedFunds)
    : branchCode(branchCode), allocatedFunds(allocatedFunds), spentAmount(0.0) {
    if (allocatedFunds < 0.0) {
        throw InsufficientFundsException("Allocated branch budget cannot be negative.");
    }
}

void BranchBudget::spendFunds(double amount) {
    if (amount <= 0.0 || spentAmount + amount > allocatedFunds) {
        throw InsufficientFundsException("Expense exceeds available branch budget.");
    }
    spentAmount += amount;
}

void BranchBudget::addBudgetAllocation(double amount) {
    if (amount > 0.0) {
        allocatedFunds += amount;
    }
}

FraudAlert::FraudAlert(int alertId, int accountId, double flaggedAmount, int severityLevel)
    : alertId(alertId),
      accountId(accountId),
      flaggedAmount(flaggedAmount),
      severityLevel(severityLevel),
      resolved(false) {
    if (severityLevel < 1 || severityLevel > 5) {
        throw FraudDetectedException("Fraud severity level must be between 1 and 5.");
    }
}

void FraudAlert::markResolved() {
    resolved = true;
}

FraudDetector::FraudDetector(double suspiciousAmountThreshold)
    : suspiciousAmountThreshold(suspiciousAmountThreshold), alertsGenerated(0) {}

bool FraudDetector::isTransactionSuspicious(double amount, bool foreignCountry) const {
    return amount >= suspiciousAmountThreshold || (foreignCountry && amount >= suspiciousAmountThreshold * 0.5);
}

FraudAlert FraudDetector::createAlert(int alertId, int accountId, double amount, bool foreignCountry) {
    if (!isTransactionSuspicious(amount, foreignCountry)) {
        throw FraudDetectedException("Transaction does not meet suspicious risk criteria.");
    }
    alertsGenerated++;
    int severity = amount >= suspiciousAmountThreshold * 2.0 ? 5 : 4;
    return FraudAlert(alertId, accountId, amount, severity);
}

AuditLog::AuditLog(int logId) : logId(logId) {}

void AuditLog::recordEntry(const std::string& actionDescription) {
    if (actionDescription.empty()) {
        throw BankingException("Audit log entry cannot be empty.");
    }
    entries.push_back(actionDescription);
}

void AuditLog::clearLogs() {
    entries.clear();
}

AuditReport::AuditReport(int reportId, const std::string& branchCode, bool compliancePassed, int resolvedAlertsCount)
    : reportId(reportId),
      branchCode(branchCode),
      compliancePassed(compliancePassed),
      resolvedAlertsCount(resolvedAlertsCount) {}

std::string AuditReport::generateSummary() const {
    return "Branch " + branchCode + (compliancePassed ? ": COMPLIANT" : ": NON-COMPLIANT");
}

AccountStatement::AccountStatement(int statementId, int accountId, const std::string& periodLabel,
                                   double openingBalance, double closingBalance)
    : statementId(statementId),
      accountId(accountId),
      periodLabel(periodLabel),
      openingBalance(openingBalance),
      closingBalance(closingBalance) {}

double AccountStatement::calculateNetChange() const {
    return closingBalance - openingBalance;
}

bool AccountStatement::hasPositiveGrowth() const {
    return closingBalance > openingBalance;
}

NotificationGateway::NotificationGateway(const std::string& channel)
    : channel(channel), messagesSent(0) {
    if (channel.empty()) {
        throw BankingException("Notification channel cannot be empty.");
    }
}

void NotificationGateway::sendSecuritySms(const std::string& phone, const std::string& message) {
    if (phone.empty() || message.empty()) {
        throw InvalidClientDataException("Phone and message are required to send SMS.");
    }
    messagesSent++;
}

CentralBankSystem::CentralBankSystem(const std::string& systemName, double baseRefinancingRate)
    : systemName(systemName), baseRefinancingRate(baseRefinancingRate), registeredBranches(0) {
    if (systemName.empty() || baseRefinancingRate < 0.0) {
        throw BankingException("Invalid central bank system parameters.");
    }
}

void CentralBankSystem::updateRefinancingRate(double newRate) {
    if (newRate < 0.0) {
        throw BankingException("Refinancing rate cannot be negative.");
    }
    baseRefinancingRate = newRate;
}

void CentralBankSystem::registerBranch() {
    registeredBranches++;
}

double CentralBankSystem::calculateInterbankFee(double transferAmount) const {
    return transferAmount * 0.002 + 1.5;
}
