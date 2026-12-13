#ifndef BANKING_CORE_PEOPLE_H
#define BANKING_CORE_PEOPLE_H

#include <string>

class BankAccount;
class LoanApplication;
class BranchBudget;
class SafeDepositBox;
class FraudAlert;
class CreditProfile;
class AuditReport;
class InvestmentPortfolio;

class Person {
protected:
    int id;
    std::string fullName;
    int age;
    std::string phone;
public:
    Person(int id, const std::string& fullName, int age, const std::string& phone);
    virtual ~Person() = default;
    int getId() const { return id; }
    std::string getFullName() const { return fullName; }
    bool isAdult() const;
    void updatePhone(const std::string& newPhone);
};

class BankClient : public Person {
private:
    std::string passportNumber;
    std::string clientTier;
    double totalAssets;
    bool kycVerified;
public:
    BankClient(int id, const std::string& fullName, int age, const std::string& phone,
               const std::string& passportNumber, double initialAssets);
    std::string getClientTier() const { return clientTier; }
    double getTotalAssets() const { return totalAssets; }
    bool isKycVerified() const { return kycVerified; }
    void verifyKyc();
    void updateAssets(double deltaAmount);
    void evaluateVipUpgrade();
};

class CorporateClient : public BankClient {
private:
    std::string companyName;
    std::string taxId;
    double annualTurnover;
public:
    CorporateClient(int id, const std::string& fullName, int age, const std::string& phone,
                    const std::string& passportNumber, double initialAssets,
                    const std::string& companyName, const std::string& taxId, double annualTurnover);
    std::string getCompanyName() const { return companyName; }
    bool isEligibleForCorporateCredit() const;
    double calculateCorporateFeeDiscount() const;
};

class BankEmployee : public Person {
protected:
    std::string employeeCode;
    std::string department;
    double baseSalary;
    bool onDuty;
public:
    BankEmployee(int id, const std::string& fullName, int age, const std::string& phone,
                 const std::string& employeeCode, const std::string& department, double baseSalary);
    bool isOnDuty() const { return onDuty; }
    void setDutyStatus(bool status);
    double calculateAnnualCompensation(double bonus) const;
};

class Teller : public BankEmployee {
private:
    int windowNumber;
    int transactionsHandled;
    double cashDrawerLimit;
public:
    Teller(int id, const std::string& fullName, int age, const std::string& phone,
           const std::string& employeeCode, int windowNumber, double cashDrawerLimit);
    void processCashDeposit(BankAccount& account, double amount);
    void processCashWithdrawal(BankAccount& account, double amount);
    int getTransactionsHandled() const { return transactionsHandled; }
};

class LoanOfficer : public BankEmployee {
private:
    double maxApprovalLimit;
    int loansReviewed;
    double defaultRatePercent;
public:
    LoanOfficer(int id, const std::string& fullName, int age, const std::string& phone,
                const std::string& employeeCode, double maxApprovalLimit);
    bool reviewLoanApplication(LoanApplication& app, const CreditProfile& profile);
    double calculateMonthlyInstallment(double principal, double annualRate, int months) const;
};

class BranchManager : public BankEmployee {
private:
    std::string branchCode;
    int staffCount;
    double expenseApprovalCap;
public:
    BranchManager(int id, const std::string& fullName, int age, const std::string& phone,
                  const std::string& employeeCode, const std::string& branchCode, double expenseApprovalCap);
    bool approveBranchExpense(BranchBudget& budget, double amount);
    void freezeClientAccount(BankAccount& account, const std::string& reason);
    void registerNewStaffMember();
};

class FinancialAdvisor : public BankEmployee {
private:
    std::string licenseNumber;
    int managedPortfolios;
    double advisoryFeeRate;
public:
    FinancialAdvisor(int id, const std::string& fullName, int age, const std::string& phone,
                     const std::string& employeeCode, const std::string& licenseNumber, double advisoryFeeRate);
    void allocatePortfolioFunds(InvestmentPortfolio& portfolio, double amount);
    double estimateAdvisoryFee(double portfolioValue) const;
};

class SecurityAuditor : public BankEmployee {
private:
    std::string clearanceLevel;
    int auditsCompleted;
    int alertsResolved;
public:
    SecurityAuditor(int id, const std::string& fullName, int age, const std::string& phone,
                    const std::string& employeeCode, const std::string& clearanceLevel);
    void investigateFraudAlert(FraudAlert& alert, BankAccount& account);
    AuditReport generateComplianceReport(int reportId, const std::string& branchCode, bool passed);
};

class VaultCustodian : public BankEmployee {
private:
    std::string vaultZone;
    int accessLevel;
    int boxesAssigned;
public:
    VaultCustodian(int id, const std::string& fullName, int age, const std::string& phone,
                   const std::string& employeeCode, const std::string& vaultZone, int accessLevel);
    void assignSafeDepositBox(SafeDepositBox& box, const BankClient& client);
    void releaseSafeDepositBox(SafeDepositBox& box);
};

#endif
