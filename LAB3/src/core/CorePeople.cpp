#include "core/CorePeople.h"
#include "core/Constants.h"
#include "exceptions/BankingException.h"
#include "accounts/AccountsTransactions.h"
#include "loans/LoansInvestments.h"
#include "operations/OperationsSecurity.h"
#include <cmath>

Person::Person(int id, const std::string& fullName, int age, const std::string& phone)
    : id(id), fullName(fullName), age(age), phone(phone) {
    if (fullName.empty() || age <= 0) {
        throw InvalidClientDataException("Person name must be non-empty and age positive.");
    }
}

bool Person::isAdult() const {
    return age >= BankingConstants::MIN_CLIENT_AGE;
}

void Person::updatePhone(const std::string& newPhone) {
    if (newPhone.empty()) {
        throw InvalidClientDataException("Phone number cannot be empty.");
    }
    phone = newPhone;
}

BankClient::BankClient(int id, const std::string& fullName, int age, const std::string& phone,
                       const std::string& passportNumber, double initialAssets)
    : Person(id, fullName, age, phone),
      passportNumber(passportNumber),
      clientTier("Standard"),
      totalAssets(initialAssets),
      kycVerified(false) {
    if (passportNumber.empty() || initialAssets < 0.0) {
        throw InvalidClientDataException("Invalid passport number or negative initial assets.");
    }
}

void BankClient::verifyKyc() {
    if (!isAdult()) {
        throw InvalidClientDataException("Client must be at least 18 years old for KYC.");
    }
    kycVerified = true;
}

void BankClient::updateAssets(double deltaAmount) {
    if (totalAssets + deltaAmount < 0.0) {
        throw InsufficientFundsException("Total assets cannot become negative.");
    }
    totalAssets += deltaAmount;
    evaluateVipUpgrade();
}

void BankClient::evaluateVipUpgrade() {
    if (totalAssets >= BankingConstants::VIP_ASSETS_THRESHOLD) {
        clientTier = "VIP";
    } else {
        clientTier = "Standard";
    }
}

CorporateClient::CorporateClient(int id, const std::string& fullName, int age, const std::string& phone,
                                 const std::string& passportNumber, double initialAssets,
                                 const std::string& companyName, const std::string& taxId, double annualTurnover)
    : BankClient(id, fullName, age, phone, passportNumber, initialAssets),
      companyName(companyName),
      taxId(taxId),
      annualTurnover(annualTurnover) {
    if (companyName.empty() || taxId.empty()) {
        throw InvalidClientDataException("Company name and tax ID are required.");
    }
}

bool CorporateClient::isEligibleForCorporateCredit() const {
    return isKycVerified() && annualTurnover >= 100000.0;
}

double CorporateClient::calculateCorporateFeeDiscount() const {
    return annualTurnover >= 500000.0 ? 0.25 : 0.10;
}

BankEmployee::BankEmployee(int id, const std::string& fullName, int age, const std::string& phone,
                           const std::string& employeeCode, const std::string& department, double baseSalary)
    : Person(id, fullName, age, phone),
      employeeCode(employeeCode),
      department(department),
      baseSalary(baseSalary),
      onDuty(true) {
    if (employeeCode.empty() || baseSalary < 0.0) {
        throw InvalidClientDataException("Invalid employee code or negative salary.");
    }
}

void BankEmployee::setDutyStatus(bool status) {
    onDuty = status;
}

double BankEmployee::calculateAnnualCompensation(double bonus) const {
    return (baseSalary * 12.0) + (bonus > 0.0 ? bonus : 0.0);
}

Teller::Teller(int id, const std::string& fullName, int age, const std::string& phone,
               const std::string& employeeCode, int windowNumber, double cashDrawerLimit)
    : BankEmployee(id, fullName, age, phone, employeeCode, "Retail Operations", 1800.0),
      windowNumber(windowNumber),
      transactionsHandled(0),
      cashDrawerLimit(cashDrawerLimit) {}

void Teller::processCashDeposit(BankAccount& account, double amount) {
    if (!onDuty) {
        throw UnauthorizedOperationException("Teller is not on duty.");
    }
    if (amount > cashDrawerLimit) {
        throw DailyLimitExceededException("Deposit exceeds teller cash drawer limit.");
    }
    account.deposit(amount);
    transactionsHandled++;
}

void Teller::processCashWithdrawal(BankAccount& account, double amount) {
    if (!onDuty) {
        throw UnauthorizedOperationException("Teller is not on duty.");
    }
    if (amount > cashDrawerLimit) {
        throw DailyLimitExceededException("Withdrawal exceeds teller cash drawer limit.");
    }
    account.withdraw(amount);
    transactionsHandled++;
}

LoanOfficer::LoanOfficer(int id, const std::string& fullName, int age, const std::string& phone,
                         const std::string& employeeCode, double maxApprovalLimit)
    : BankEmployee(id, fullName, age, phone, employeeCode, "Credit Department", 2500.0),
      maxApprovalLimit(maxApprovalLimit),
      loansReviewed(0),
      defaultRatePercent(1.5) {}

bool LoanOfficer::reviewLoanApplication(LoanApplication& app, const CreditProfile& profile) {
    if (!onDuty) {
        throw UnauthorizedOperationException("Loan officer is off duty.");
    }
    loansReviewed++;
    if (app.getRequestedAmount() > maxApprovalLimit) {
        app.reject("Requested amount exceeds officer approval limit.");
        return false;
    }
    if (!profile.isCreditworthy()) {
        app.reject("Insufficient credit score or high debt-to-income ratio.");
        return false;
    }
    app.approve();
    return true;
}

double LoanOfficer::calculateMonthlyInstallment(double principal, double annualRate, int months) const {
    if (principal <= 0.0 || months <= 0) {
        throw LoanRejectedException("Principal and duration must be positive.");
    }
    double monthlyRate = (annualRate / 100.0) / 12.0;
    if (monthlyRate == 0.0) {
        return principal / months;
    }
    double factor = std::pow(1.0 + monthlyRate, months);
    return principal * (monthlyRate * factor) / (factor - 1.0);
}

BranchManager::BranchManager(int id, const std::string& fullName, int age, const std::string& phone,
                             const std::string& employeeCode, const std::string& branchCode, double expenseApprovalCap)
    : BankEmployee(id, fullName, age, phone, employeeCode, "Management", 4000.0),
      branchCode(branchCode),
      staffCount(10),
      expenseApprovalCap(expenseApprovalCap) {}

bool BranchManager::approveBranchExpense(BranchBudget& budget, double amount) {
    if (!onDuty || amount > expenseApprovalCap) {
        return false;
    }
    budget.spendFunds(amount);
    return true;
}

void BranchManager::freezeClientAccount(BankAccount& account, const std::string& reason) {
    if (!onDuty) {
        throw UnauthorizedOperationException("Manager must be on duty to freeze accounts.");
    }
    account.freezeAccount(reason);
}

void BranchManager::registerNewStaffMember() {
    staffCount++;
}

FinancialAdvisor::FinancialAdvisor(int id, const std::string& fullName, int age, const std::string& phone,
                                   const std::string& employeeCode, const std::string& licenseNumber, double advisoryFeeRate)
    : BankEmployee(id, fullName, age, phone, employeeCode, "Wealth Management", 3200.0),
      licenseNumber(licenseNumber),
      managedPortfolios(0),
      advisoryFeeRate(advisoryFeeRate) {}

void FinancialAdvisor::allocatePortfolioFunds(InvestmentPortfolio& portfolio, double amount) {
    if (!onDuty) {
        throw UnauthorizedOperationException("Financial advisor is off duty.");
    }
    portfolio.investCapital(amount);
    managedPortfolios++;
}

double FinancialAdvisor::estimateAdvisoryFee(double portfolioValue) const {
    return portfolioValue * (advisoryFeeRate / 100.0);
}

SecurityAuditor::SecurityAuditor(int id, const std::string& fullName, int age, const std::string& phone,
                                 const std::string& employeeCode, const std::string& clearanceLevel)
    : BankEmployee(id, fullName, age, phone, employeeCode, "Risk & Compliance", 3500.0),
      clearanceLevel(clearanceLevel),
      auditsCompleted(0),
      alertsResolved(0) {}

void SecurityAuditor::investigateFraudAlert(FraudAlert& alert, BankAccount& account) {
    if (alert.isHighSeverity()) {
        account.freezeAccount("Frozen due to high-severity fraud alert.");
    }
    alert.markResolved();
    alertsResolved++;
}

AuditReport SecurityAuditor::generateComplianceReport(int reportId, const std::string& branchCode, bool passed) {
    auditsCompleted++;
    return AuditReport(reportId, branchCode, passed, alertsResolved);
}

VaultCustodian::VaultCustodian(int id, const std::string& fullName, int age, const std::string& phone,
                               const std::string& employeeCode, const std::string& vaultZone, int accessLevel)
    : BankEmployee(id, fullName, age, phone, employeeCode, "Vault Security", 2400.0),
      vaultZone(vaultZone),
      accessLevel(accessLevel),
      boxesAssigned(0) {}

void VaultCustodian::assignSafeDepositBox(SafeDepositBox& box, const BankClient& client) {
    if (!client.isKycVerified()) {
        throw UnauthorizedOperationException("Client KYC verification required for safe deposit box.");
    }
    box.assignToClient(client.getId());
    boxesAssigned++;
}

void VaultCustodian::releaseSafeDepositBox(SafeDepositBox& box) {
    box.releaseBox();
    if (boxesAssigned > 0) {
        boxesAssigned--;
    }
}
