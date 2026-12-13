#ifndef BANKING_LOANS_INVESTMENTS_H
#define BANKING_LOANS_INVESTMENTS_H

#include <string>
#include <vector>

class BankAccount;

class CreditProfile {
private:
    int clientId;
    double creditScore;
    double monthlyIncome;
    double existingMonthlyDebt;
public:
    CreditProfile(int clientId, double creditScore, double monthlyIncome, double existingMonthlyDebt);
    double calculateDebtToIncomeRatio() const;
    bool isCreditworthy() const;
    void adjustCreditScore(double delta);
};

class CollateralAsset {
private:
    int assetId;
    std::string assetType;
    double appraisedValue;
    bool pledged;
public:
    CollateralAsset(int assetId, const std::string& assetType, double appraisedValue);
    double getAppraisedValue() const { return appraisedValue; }
    bool isPledged() const { return pledged; }
    void pledgeAsset();
    void releaseAsset();
};

class LoanApplication {
private:
    int applicationId;
    int clientId;
    double requestedAmount;
    int termMonths;
    std::string status;
    std::string rejectionReason;
public:
    LoanApplication(int applicationId, int clientId, double requestedAmount, int termMonths);
    double getRequestedAmount() const { return requestedAmount; }
    std::string getStatus() const { return status; }
    void approve();
    void reject(const std::string& reason);
};

class LoanContract {
protected:
    int contractId;
    int clientId;
    double principalAmount;
    double remainingBalance;
    double annualInterestRate;
    int remainingMonths;
public:
    LoanContract(int contractId, int clientId, double principalAmount, double annualInterestRate, int termMonths);
    virtual ~LoanContract() = default;
    double getRemainingBalance() const { return remainingBalance; }
    void makeInstallmentPayment(BankAccount& sourceAccount, double amount);
    double calculateTotalInterestCost() const;
    bool isFullyRepaid() const;
};

class MortgageLoan : public LoanContract {
private:
    std::string propertyAddress;
    double propertyValuation;
    double downPayment;
public:
    MortgageLoan(int contractId, int clientId, double propertyValuation, double downPayment,
                 double annualInterestRate, int termMonths, const std::string& propertyAddress);
    double calculateLoanToValueRatio() const;
    bool requiresMortgageInsurance() const;
};

class AutoLoan : public LoanContract {
private:
    std::string vehicleVin;
    int vehicleYear;
    bool comprehensiveInsured;
public:
    AutoLoan(int contractId, int clientId, double principalAmount, double annualInterestRate,
             int termMonths, const std::string& vehicleVin, int vehicleYear);
    void verifyInsurance(bool insured);
    double estimateResidualValue() const;
};

class PaymentSchedule {
private:
    int scheduleId;
    int contractId;
    std::vector<double> installments;
    int paidCount;
public:
    PaymentSchedule(int scheduleId, int contractId, int totalInstallments, double installmentAmount);
    int getRemainingInstallments() const;
    void recordNextInstallment();
    double calculateRemainingScheduledAmount() const;
};

class StockAsset {
private:
    std::string ticker;
    int sharesQuantity;
    double currentPrice;
public:
    StockAsset(const std::string& ticker, int sharesQuantity, double currentPrice);
    double getMarketValue() const;
    void updateMarketPrice(double newPrice);
};

class BondAsset {
private:
    std::string isin;
    double faceValue;
    double couponRatePercent;
    int yearsToMaturity;
public:
    BondAsset(const std::string& isin, double faceValue, double couponRatePercent, int yearsToMaturity);
    double calculateAnnualCoupon() const;
    double calculateMaturityTotal() const;
};

class InvestmentPortfolio {
private:
    int portfolioId;
    int ownerId;
    double cashBalance;
    std::vector<StockAsset> stocks;
    std::vector<BondAsset> bonds;
public:
    InvestmentPortfolio(int portfolioId, int ownerId, double initialCash);
    void investCapital(double amount);
    void buyStock(const StockAsset& stock);
    void buyBond(const BondAsset& bond);
    double calculateTotalPortfolioValue() const;
};

#endif

