#include "operations/OperationsSecurity.h"
#include "core/Constants.h"
#include "core/CorePeople.h"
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
AtmMaintenanceTicket::AtmMaintenanceTicket(int ticketId, int targetAtmId, double repairCost)
    : ticketId(ticketId), targetAtmId(targetAtmId), repairCost(repairCost), completed(false) {
    if (repairCost < 0.0) {
        throw BankingException("Repair cost cannot be negative.");
    }
}

void AtmMaintenanceTicket::completeRepair(BranchBudget& budget, AtmMachine& atm) {
    budget.spendFunds(repairCost);
    atm.setOnlineStatus(true);
    completed = true;
}

void AtmMaintenanceTicket::addComponentCost(double extraCost) {
    if (extraCost > 0.0) {
        repairCost += extraCost;
    }
}

ExchangeDesk::ExchangeDesk(int deskId, const std::string& branchCode, double initialCashPool)
    : deskId(deskId), branchCode(branchCode), cashPoolUsd(initialCashPool), exchangesCount(0) {
    if (initialCashPool < 0.0) {
        throw InsufficientFundsException("Initial exchange pool cannot be negative.");
    }
}

double ExchangeDesk::exchangeToLocal(double usdAmount, double rate) {
    if (usdAmount <= 0.0 || usdAmount > cashPoolUsd) {
        throw InsufficientFundsException("Invalid or insufficient USD pool at exchange desk.");
    }
    cashPoolUsd -= usdAmount;
    exchangesCount++;
    return usdAmount * rate;
}

void ExchangeDesk::replenishUsdPool(double amount) {
    if (amount > 0.0) {
        cashPoolUsd += amount;
    }
}

ComplianceChecklist::ComplianceChecklist(int checklistId)
    : checklistId(checklistId), kycChecked(false), amlChecked(false), taxChecked(false) {}

void ComplianceChecklist::verifyAll(const BankClient& client) {
    if (!client.isKycVerified()) {
        throw UnauthorizedOperationException("Client failed KYC compliance check.");
    }
    kycChecked = true;
    amlChecked = true;
    taxChecked = true;
}

bool ComplianceChecklist::isFullyPassed() const {
    return kycChecked && amlChecked && taxChecked;
}

RiskAssessmentModel::RiskAssessmentModel(const std::string& modelVersion, double baseRiskWeight)
    : modelVersion(modelVersion), baseRiskWeight(baseRiskWeight), evaluationsRun(0) {}

double RiskAssessmentModel::computeClientRiskScore(double debtRatio, bool hasAlerts) {
    evaluationsRun++;
    double score = debtRatio * 100.0 * baseRiskWeight;
    if (hasAlerts) {
        score += 30.0;
    }
    return score;
}

bool RiskAssessmentModel::isHighRiskProfile(double riskScore) const {
    return riskScore >= 65.0;
}

InterbankClearingHouse::InterbankClearingHouse(const std::string& clearingCode)
    : clearingCode(clearingCode), pendingVolume(0.0), settledBatches(0) {}

void InterbankClearingHouse::submitTransfer(double amount) {
    if (amount <= 0.0) {
        throw BankingException("Clearing transfer amount must be positive.");
    }
    pendingVolume += amount;
}

double InterbankClearingHouse::settleDailyBatch(CentralBankSystem& centralBank) {
    double fee = centralBank.calculateInterbankFee(pendingVolume);
    double netSettled = pendingVolume - fee;
    pendingVolume = 0.0;
    settledBatches++;
    return netSettled > 0.0 ? netSettled : 0.0;
}

ClientFeedbackTicket::ClientFeedbackTicket(int feedbackId, int clientId, int satisfactionScore)
    : feedbackId(feedbackId), clientId(clientId), satisfactionScore(satisfactionScore), closed(false) {
    if (satisfactionScore < 1 || satisfactionScore > 5) {
        throw BankingException("Satisfaction score must be between 1 and 5.");
    }
}

bool ClientFeedbackTicket::isPositive() const {
    return satisfactionScore >= 4;
}

void ClientFeedbackTicket::closeTicket() {
    closed = true;
}

BranchSchedule::BranchSchedule(const std::string& branchCode, int openHour, int closeHour, bool weekendOpen)
    : branchCode(branchCode), openHour(openHour), closeHour(closeHour), weekendOpen(weekendOpen) {
    if (openHour < 0 || closeHour > 24 || openHour >= closeHour) {
        throw BankingException("Invalid branch operating hours.");
    }
}

bool BranchSchedule::isOpenAtHour(int hour, bool isWeekend) const {
    if (isWeekend && !weekendOpen) {
        return false;
    }
    return hour >= openHour && hour < closeHour;
}

void BranchSchedule::extendEveningHours(int extraHours) {
    if (extraHours > 0 && closeHour + extraHours <= 23) {
        closeHour += extraHours;
    }
}

LoanCollateralRegistry::LoanCollateralRegistry(int registryId)
    : registryId(registryId), registeredItemsCount(0), totalPledgedValuation(0.0) {}

void LoanCollateralRegistry::registerValuation(double assetValue) {
    if (assetValue <= 0.0) {
        throw BankingException("Collateral valuation must be positive.");
    }
    registeredItemsCount++;
    totalPledgedValuation += assetValue;
}

double LoanCollateralRegistry::calculateAverageValuation() const {
    if (registeredItemsCount == 0) {
        return 0.0;
    }
    return totalPledgedValuation / (registeredItemsCount * 1.0);
}

