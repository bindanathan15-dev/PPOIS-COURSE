#include "loans/LoansInvestments.h"
#include "core/Constants.h"
#include "exceptions/BankingException.h"
#include "accounts/AccountsTransactions.h"

CreditProfile::CreditProfile(int clientId, double creditScore, double monthlyIncome, double existingMonthlyDebt)
    : clientId(clientId),
      creditScore(creditScore),
      monthlyIncome(monthlyIncome),
      existingMonthlyDebt(existingMonthlyDebt) {
    if (monthlyIncome <= 0.0 || existingMonthlyDebt < 0.0) {
        throw InvalidClientDataException("Monthly income must be positive and debt non-negative.");
    }
}

double CreditProfile::calculateDebtToIncomeRatio() const {
    return existingMonthlyDebt / monthlyIncome;
}

bool CreditProfile::isCreditworthy() const {
    return creditScore >= BankingConstants::MIN_CREDIT_SCORE &&
           calculateDebtToIncomeRatio() <= BankingConstants::MAX_LOAN_DTI_RATIO;
}

void CreditProfile::adjustCreditScore(double delta) {
    creditScore += delta;
    if (creditScore < 300.0) {
        creditScore = 300.0;
    } else if (creditScore > 850.0) {
        creditScore = 850.0;
    }
}

CollateralAsset::CollateralAsset(int assetId, const std::string& assetType, double appraisedValue)
    : assetId(assetId), assetType(assetType), appraisedValue(appraisedValue), pledged(false) {
    if (assetType.empty() || appraisedValue <= 0.0) {
        throw BankingException("Collateral asset type and positive valuation are required.");
    }
}

void CollateralAsset::pledgeAsset() {
    if (pledged) {
        throw UnauthorizedOperationException("Collateral asset is already pledged.");
    }
    pledged = true;
}

void CollateralAsset::releaseAsset() {
    pledged = false;
}

LoanApplication::LoanApplication(int applicationId, int clientId, double requestedAmount, int termMonths)
    : applicationId(applicationId),
      clientId(clientId),
      requestedAmount(requestedAmount),
      termMonths(termMonths),
      status("Pending") {
    if (requestedAmount <= 0.0 || termMonths <= 0) {
        throw LoanRejectedException("Requested loan amount and term must be positive.");
    }
}

void LoanApplication::approve() {
    status = "Approved";
    rejectionReason.clear();
}

void LoanApplication::reject(const std::string& reason) {
    status = "Rejected";
    rejectionReason = reason;
}

LoanContract::LoanContract(int contractId, int clientId, double principalAmount,
                           double annualInterestRate, int termMonths)
    : contractId(contractId),
      clientId(clientId),
      principalAmount(principalAmount),
      remainingBalance(principalAmount),
      annualInterestRate(annualInterestRate),
      remainingMonths(termMonths) {
    if (principalAmount <= 0.0 || termMonths <= 0 || annualInterestRate < 0.0) {
        throw LoanRejectedException("Invalid loan contract parameters.");
    }
}

void LoanContract::makeInstallmentPayment(BankAccount& sourceAccount, double amount) {
    if (isFullyRepaid()) {
        throw BankingException("Loan contract is already fully repaid.");
    }
    if (amount <= 0.0) {
        throw BankingException("Installment payment must be positive.");
    }
    double applied = amount > remainingBalance ? remainingBalance : amount;
    sourceAccount.withdraw(applied);
    remainingBalance -= applied;
    if (remainingMonths > 0) {
        remainingMonths--;
    }
}

double LoanContract::calculateTotalInterestCost() const {
    double years = static_cast<double>(remainingMonths) / 12.0;
    return principalAmount * (annualInterestRate / 100.0) * years;
}

bool LoanContract::isFullyRepaid() const {
    return remainingBalance <= 0.001;
}

MortgageLoan::MortgageLoan(int contractId, int clientId, double propertyValuation, double downPayment,
                           double annualInterestRate, int termMonths, const std::string& propertyAddress)
    : LoanContract(contractId, clientId, propertyValuation - downPayment, annualInterestRate, termMonths),
      propertyAddress(propertyAddress),
      propertyValuation(propertyValuation),
      downPayment(downPayment) {
    if (downPayment < 0.0 || downPayment >= propertyValuation || propertyAddress.empty()) {
        throw LoanRejectedException("Invalid mortgage down payment or property address.");
    }
}

double MortgageLoan::calculateLoanToValueRatio() const {
    return (principalAmount / propertyValuation) * 100.0;
}

bool MortgageLoan::requiresMortgageInsurance() const {
    return calculateLoanToValueRatio() > 80.0;
}

AutoLoan::AutoLoan(int contractId, int clientId, double principalAmount, double annualInterestRate,
                   int termMonths, const std::string& vehicleVin, int vehicleYear)
    : LoanContract(contractId, clientId, principalAmount, annualInterestRate, termMonths),
      vehicleVin(vehicleVin),
      vehicleYear(vehicleYear),
      comprehensiveInsured(false) {
    if (vehicleVin.empty() || vehicleYear < 1990) {
        throw LoanRejectedException("Invalid vehicle VIN or manufacturing year.");
    }
}

void AutoLoan::verifyInsurance(bool insured) {
    if (!insured) {
        throw LoanRejectedException("Comprehensive auto insurance is mandatory.");
    }
    comprehensiveInsured = true;
}

double AutoLoan::estimateResidualValue() const {
    return principalAmount * 0.45;
}

PaymentSchedule::PaymentSchedule(int scheduleId, int contractId, int totalInstallments, double installmentAmount)
    : scheduleId(scheduleId), contractId(contractId), paidCount(0) {
    if (totalInstallments <= 0 || installmentAmount <= 0.0) {
        throw BankingException("Installment count and amount must be positive.");
    }
    installments.assign(totalInstallments, installmentAmount);
}

int PaymentSchedule::getRemainingInstallments() const {
    return static_cast<int>(installments.size()) - paidCount;
}

void PaymentSchedule::recordNextInstallment() {
    if (paidCount >= static_cast<int>(installments.size())) {
        throw BankingException("All scheduled installments have already been paid.");
    }
    paidCount++;
}

double PaymentSchedule::calculateRemainingScheduledAmount() const {
    double sum = 0.0;
    for (int i = paidCount; i < static_cast<int>(installments.size()); ++i) {
        sum += installments[i];
    }
    return sum;
}

StockAsset::StockAsset(const std::string& ticker, int sharesQuantity, double currentPrice)
    : ticker(ticker), sharesQuantity(sharesQuantity), currentPrice(currentPrice) {
    if (ticker.empty() || sharesQuantity <= 0 || currentPrice <= 0.0) {
        throw BankingException("Invalid stock asset parameters.");
    }
}

double StockAsset::getMarketValue() const {
    return static_cast<double>(sharesQuantity) * currentPrice;
}

void StockAsset::updateMarketPrice(double newPrice) {
    if (newPrice <= 0.0) {
        throw BankingException("Stock market price must be positive.");
    }
    currentPrice = newPrice;
}

BondAsset::BondAsset(const std::string& isin, double faceValue, double couponRatePercent, int yearsToMaturity)
    : isin(isin), faceValue(faceValue), couponRatePercent(couponRatePercent), yearsToMaturity(yearsToMaturity) {
    if (isin.empty() || faceValue <= 0.0 || yearsToMaturity <= 0) {
        throw BankingException("Invalid bond asset parameters.");
    }
}

double BondAsset::calculateAnnualCoupon() const {
    return faceValue * (couponRatePercent / 100.0);
}

double BondAsset::calculateMaturityTotal() const {
    return faceValue + (calculateAnnualCoupon() * yearsToMaturity);
}

InvestmentPortfolio::InvestmentPortfolio(int portfolioId, int ownerId, double initialCash)
    : portfolioId(portfolioId), ownerId(ownerId), cashBalance(initialCash) {
    if (initialCash < 0.0) {
        throw InsufficientFundsException("Initial portfolio cash cannot be negative.");
    }
}

void InvestmentPortfolio::investCapital(double amount) {
    if (amount <= 0.0) {
        throw InsufficientFundsException("Capital investment must be positive.");
    }
    cashBalance += amount;
}

void InvestmentPortfolio::buyStock(const StockAsset& stock) {
    double cost = stock.getMarketValue();
    if (cost > cashBalance) {
        throw InsufficientFundsException("Insufficient portfolio cash to buy stock.");
    }
    cashBalance -= cost;
    stocks.push_back(stock);
}

void InvestmentPortfolio::buyBond(const BondAsset& bond) {
    double cost = bond.calculateMaturityTotal() > 0.0 ? bond.calculateAnnualCoupon() + 100.0 : 100.0;
    if (cost > cashBalance) {
        throw InsufficientFundsException("Insufficient portfolio cash to buy bond.");
    }
    cashBalance -= cost;
    bonds.push_back(bond);
}

double InvestmentPortfolio::calculateTotalPortfolioValue() const {
    double total = cashBalance;
    for (const auto& stock : stocks) {
        total += stock.getMarketValue();
    }
    for (const auto& bond : bonds) {
        total += bond.calculateMaturityTotal();
    }
    return total;
}
