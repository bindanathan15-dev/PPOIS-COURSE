#include "gtest_compat.h"
#include "core/Constants.h"
#include "core/CorePeople.h"
#include "exceptions/BankingException.h"
#include "accounts/AccountsTransactions.h"
#include "loans/LoansInvestments.h"
#include "operations/OperationsSecurity.h"

TEST(CorePeopleTest, ClientsAndCorporateOperations) {
    EXPECT_THROW(Person(1, "", 20, "123"), InvalidClientDataException);
    EXPECT_THROW(Person(1, "John", -5, "123"), InvalidClientDataException);

    BankClient client(1, "Ivan Petrov", 25, "+375291111111", "MP123456", 20000.0);
    EXPECT_TRUE(client.isAdult());
    client.updatePhone("+375292222222");
    EXPECT_THROW(client.updatePhone(""), InvalidClientDataException);
    client.verifyKyc();
    EXPECT_TRUE(client.isKycVerified());
    EXPECT_EQ(client.getClientTier(), "Standard");

    client.updateAssets(40000.0);
    EXPECT_EQ(client.getClientTier(), "VIP");
    EXPECT_DOUBLE_EQ(client.getTotalAssets(), 60000.0);
    client.updateAssets(-30000.0);
    EXPECT_EQ(client.getClientTier(), "Standard");
    EXPECT_THROW(client.updateAssets(-90000.0), InsufficientFundsException);

    BankClient minor(2, "Young", 16, "123", "MP000", 100.0);
    EXPECT_THROW(minor.verifyKyc(), InvalidClientDataException);
    EXPECT_THROW(BankClient(3, "Bad", 20, "123", "", 100.0), InvalidClientDataException);

    CorporateClient corp(4, "Elena Boss", 35, "123", "MP999", 100000.0, "BelTech LLC", "190123456", 600000.0);
    corp.verifyKyc();
    EXPECT_EQ(corp.getCompanyName(), "BelTech LLC");
    EXPECT_TRUE(corp.isEligibleForCorporateCredit());
    EXPECT_DOUBLE_EQ(corp.calculateCorporateFeeDiscount(), 0.25);
    EXPECT_THROW(CorporateClient(5, "X", 30, "123", "MP1", 0.0, "", "123", 1000.0), InvalidClientDataException);
}

TEST(CorePeopleTest, StaffRolesAndOperations) {
    EXPECT_THROW(BankEmployee(1, "Emp", 25, "123", "", "Dept", 1000.0), InvalidClientDataException);
    BankAccount acc(10, "BY86AKBB10100000000010000010", 1, 5000.0, "USD");

    Teller teller(2, "Anna Teller", 26, "123", "EMP01", 1, 2000.0);
    EXPECT_TRUE(teller.isOnDuty());
    EXPECT_DOUBLE_EQ(teller.calculateAnnualCompensation(500.0), 22100.0);
    teller.processCashDeposit(acc, 500.0);
    teller.processCashWithdrawal(acc, 200.0);
    EXPECT_EQ(teller.getTransactionsHandled(), 2);
    EXPECT_THROW(teller.processCashDeposit(acc, 5000.0), DailyLimitExceededException);
    EXPECT_THROW(teller.processCashWithdrawal(acc, 5000.0), DailyLimitExceededException);
    teller.setDutyStatus(false);
    EXPECT_THROW(teller.processCashDeposit(acc, 100.0), UnauthorizedOperationException);
    EXPECT_THROW(teller.processCashWithdrawal(acc, 100.0), UnauthorizedOperationException);

    LoanOfficer officer(3, "Pavel Credit", 34, "123", "EMP02", 50000.0);
    CreditProfile goodProfile(1, 750.0, 4000.0, 500.0);
    CreditProfile badProfile(2, 500.0, 2000.0, 1500.0);
    LoanApplication app1(1, 1, 20000.0, 24);
    LoanApplication app2(2, 1, 80000.0, 36);
    LoanApplication app3(3, 2, 10000.0, 12);
    EXPECT_TRUE(officer.reviewLoanApplication(app1, goodProfile));
    EXPECT_EQ(app1.getStatus(), "Approved");
    EXPECT_FALSE(officer.reviewLoanApplication(app2, goodProfile));
    EXPECT_EQ(app2.getStatus(), "Rejected");
    EXPECT_FALSE(officer.reviewLoanApplication(app3, badProfile));
    EXPECT_GT(officer.calculateMonthlyInstallment(12000.0, 12.0, 12), 1000.0);
    EXPECT_DOUBLE_EQ(officer.calculateMonthlyInstallment(1200.0, 0.0, 12), 100.0);
    EXPECT_THROW(officer.calculateMonthlyInstallment(-100.0, 5.0, 12), LoanRejectedException);
    officer.setDutyStatus(false);
    EXPECT_THROW(officer.reviewLoanApplication(app1, goodProfile), UnauthorizedOperationException);

    BranchManager mgr(4, "Director", 45, "123", "EMP03", "BR01", 3000.0);
    BranchBudget budget("BR01", 10000.0);
    EXPECT_TRUE(mgr.approveBranchExpense(budget, 1500.0));
    EXPECT_FALSE(mgr.approveBranchExpense(budget, 5000.0));
    mgr.registerNewStaffMember();
    mgr.freezeClientAccount(acc, "Suspicious activity");
    EXPECT_TRUE(acc.isFrozen());
    acc.unfreezeAccount();
    mgr.setDutyStatus(false);
    EXPECT_THROW(mgr.freezeClientAccount(acc, "Test"), UnauthorizedOperationException);

    FinancialAdvisor advisor(5, "Advisor", 38, "123", "EMP04", "LIC99", 1.5);
    InvestmentPortfolio port(1, 1, 1000.0);
    advisor.allocatePortfolioFunds(port, 4000.0);
    EXPECT_DOUBLE_EQ(advisor.estimateAdvisoryFee(10000.0), 150.0);
    advisor.setDutyStatus(false);
    EXPECT_THROW(advisor.allocatePortfolioFunds(port, 500.0), UnauthorizedOperationException);

    SecurityAuditor auditor(6, "Auditor", 41, "123", "EMP05", "TOP");
    FraudAlert alert(1, 10, 9000.0, 5);
    auditor.investigateFraudAlert(alert, acc);
    EXPECT_TRUE(alert.isResolved());
    EXPECT_TRUE(acc.isFrozen());
    AuditReport rep = auditor.generateComplianceReport(1, "BR01", true);
    EXPECT_TRUE(rep.isCompliant());
    EXPECT_EQ(rep.generateSummary(), "Branch BR01: COMPLIANT");

    BankClient client(1, "Ivan", 25, "123", "MP123", 1000.0);
    VaultCustodian custodian(7, "Custodian", 33, "123", "EMP06", "VAULT-A", 3);
    SafeDepositBox box(101, 250.0);
    EXPECT_THROW(custodian.assignSafeDepositBox(box, client), UnauthorizedOperationException);
    client.verifyKyc();
    custodian.assignSafeDepositBox(box, client);
    EXPECT_TRUE(box.isOccupied());
    custodian.releaseSafeDepositBox(box);
    EXPECT_FALSE(box.isOccupied());
}

TEST(AccountsTransactionsTest, AccountsCardsAndTransfers) {
    CurrencyRate usdToByn("USD", "BYN", 3.25);
    EXPECT_DOUBLE_EQ(usdToByn.convert(100.0), 325.0);
    usdToByn.updateRate(3.30);
    EXPECT_THROW(usdToByn.convert(-5.0), BankingException);
    EXPECT_THROW(usdToByn.updateRate(0.0), BankingException);
    EXPECT_THROW(CurrencyRate("USD", "EUR", -1.0), BankingException);

    EXPECT_EQ(IbanValidator::extractCountryCode("BY86AKBB10100000000010000001"), "BY");
    EXPECT_THROW(IbanValidator::validateOrThrow("SHORT"), InvalidIbanException);

    CheckingAccount chk(1, "BY86AKBB10100000000010000001", 1, 1000.0, "USD", 500.0, 1200.0);
    EXPECT_EQ(chk.getAccountId(), 1);
    EXPECT_DOUBLE_EQ(chk.getAvailableWithOverdraft(), 1500.0);
    chk.withdraw(1100.0);
    EXPECT_DOUBLE_EQ(chk.getBalance(), -100.0);
    EXPECT_THROW(chk.withdraw(200.0), DailyLimitExceededException);
    chk.resetDailyCounter();
    EXPECT_THROW(chk.withdraw(500.0), InsufficientFundsException);
    chk.deposit(600.0);
    chk.freezeAccount("Audit");
    EXPECT_THROW(chk.deposit(50.0), AccountFrozenException);
    EXPECT_THROW(chk.withdraw(50.0), AccountFrozenException);
    chk.unfreezeAccount();

    SavingsAccount sav(2, "BY86AKBB10100000000010000002", 1, 1200.0, "USD", 6.0, 2);
    EXPECT_DOUBLE_EQ(sav.accrueMonthlyInterest(), 6.0);
    sav.withdraw(100.0);
    sav.withdraw(50.0);
    EXPECT_THROW(sav.withdraw(50.0), DailyLimitExceededException);
    sav.resetMonthlyWithdrawals();

    DepositCertificate cert(1, 1, 10000.0, 6.0, 12);
    EXPECT_DOUBLE_EQ(cert.calculateMaturityPayout(), 10600.0);
    EXPECT_DOUBLE_EQ(cert.redeemEarlyWithPenalty(), 9500.0);
    cert.markMatured();
    EXPECT_DOUBLE_EQ(cert.redeemEarlyWithPenalty(), 10600.0);

    DebitCard debit("4111222233334444", 1, 1234, 500.0);
    EXPECT_THROW(debit.verifyPin(9999), InvalidPinException);
    EXPECT_THROW(debit.verifyPin(9999), InvalidPinException);
    EXPECT_THROW(debit.verifyPin(9999), CardBlockedException);
    EXPECT_TRUE(debit.isBlocked());
    debit.unblockCard();
    debit.payAtTerminal(chk, 200.0, 1234);
    EXPECT_THROW(debit.payAtTerminal(chk, 400.0, 1234), DailyLimitExceededException);
    debit.resetDailySpend();

    CreditCard credit("5500111122223333", 1, 4321, 1000.0, 18.0);
    credit.chargePurchase(400.0, 4321);
    EXPECT_DOUBLE_EQ(credit.getAvailableCredit(), 600.0);
    EXPECT_THROW(credit.chargePurchase(700.0, 4321), DailyLimitExceededException);
    credit.repayDebt(chk, 200.0);
    EXPECT_DOUBLE_EQ(credit.getAvailableCredit(), 800.0);

    WireTransfer wire(10, "AKBBBY2X", 100.0, true);
    EXPECT_DOUBLE_EQ(wire.calculateFee(), 25.0);
    Transaction tx = wire.execute(sav, chk);
    EXPECT_EQ(tx.getStatus(), "Completed");
    tx.markFailed();
    EXPECT_EQ(tx.getStatus(), "Failed");

    StandingOrder order(1, 50.0, 30);
    EXPECT_TRUE(order.isActive());
    order.executeCycle(sav, chk);
    order.cancelOrder();
    EXPECT_THROW(order.executeCycle(sav, chk), UnauthorizedOperationException);
}

TEST(LoansInvestmentsTest, LoansMortgagesAndPortfolios) {
    CreditProfile cp(1, 700.0, 5000.0, 1000.0);
    EXPECT_TRUE(cp.isCreditworthy());
    cp.adjustCreditScore(-200.0);
    EXPECT_FALSE(cp.isCreditworthy());
    cp.adjustCreditScore(500.0);

    CollateralAsset asset(1, "Apartment", 120000.0);
    EXPECT_DOUBLE_EQ(asset.getAppraisedValue(), 120000.0);
    asset.pledgeAsset();
    EXPECT_TRUE(asset.isPledged());
    EXPECT_THROW(asset.pledgeAsset(), UnauthorizedOperationException);
    asset.releaseAsset();

    BankAccount acc(1, "BY86AKBB10100000000010000001", 1, 20000.0, "USD");
    MortgageLoan mortgage(1, 1, 100000.0, 10000.0, 5.0, 120, "Minsk, Nezavisimosti 10");
    EXPECT_DOUBLE_EQ(mortgage.calculateLoanToValueRatio(), 90.0);
    EXPECT_TRUE(mortgage.requiresMortgageInsurance());
    EXPECT_GT(mortgage.calculateTotalInterestCost(), 0.0);
    mortgage.makeInstallmentPayment(acc, 5000.0);
    EXPECT_DOUBLE_EQ(mortgage.getRemainingBalance(), 85000.0);

    AutoLoan autoLoan(2, 1, 10000.0, 8.0, 24, "VIN123456789", 2023);
    EXPECT_THROW(autoLoan.verifyInsurance(false), LoanRejectedException);
    autoLoan.verifyInsurance(true);
    EXPECT_DOUBLE_EQ(autoLoan.estimateResidualValue(), 4500.0);
    autoLoan.makeInstallmentPayment(acc, 10000.0);
    EXPECT_TRUE(autoLoan.isFullyRepaid());
    EXPECT_THROW(autoLoan.makeInstallmentPayment(acc, 100.0), BankingException);

    PaymentSchedule sched(1, 1, 3, 500.0);
    EXPECT_EQ(sched.getRemainingInstallments(), 3);
    sched.recordNextInstallment();
EXPECT_DOUBLE_EQ(sched.calculateRemainingScheduledAmount(), 1000.0);
InvestmentPortfolio port(1, 1, 5000.0);
StockAsset stock("AAPL", 10, 200.0);
stock.updateMarketPrice(210.0);
port.buyStock(stock);
BondAsset bond("US912828", 1000.0, 5.0, 2);
port.buyBond(bond);
EXPECT_GT(port.calculateTotalPortfolioValue(), 5000.0);
}
TEST(OperationsSecurityTest, BranchAtmVaultAndAudit) {
BankBranch branch("BR01", "Minsk", "Lenina 1");
EXPECT_EQ(branch.getBranchCode(), "BR01");
branch.registerClient();
EXPECT_DOUBLE_EQ(branch.calculateClientDensity(100), 1.0);
EXPECT_DOUBLE_EQ(branch.calculateClientDensity(0), 0.0);
branch.removeClient();
BankAccount acc(1, "BY86AKBB10100000000010000001", 1, 5000.0, "USD");
BankCard card("4111222233334444", 1, 1111);
AtmMachine atm(1, "Minsk Mall", 2000.0);
EXPECT_TRUE(atm.isOnline());
atm.dispenseCash(acc, card, 1111, 500.0);
EXPECT_DOUBLE_EQ(atm.getCashAvailable(), 1500.0);
EXPECT_THROW(atm.dispenseCash(acc, card, 1111, 1800.0), AtmOutOfCashException);
atm.refillCash(1000.0);
atm.setOnlineStatus(false);
EXPECT_THROW(atm.dispenseCash(acc, card, 1111, 100.0), AtmOutOfCashException);
BankVault vault(1, 50000.0, 2);
vault.depositReserves(10000.0);
EXPECT_DOUBLE_EQ(vault.getCashReserves(), 60000.0);
vault.withdrawReserves(20000.0);
EXPECT_THROW(vault.withdrawReserves(35000.0), VaultCapacityException);
vault.allocateBoxSlot();
vault.allocateBoxSlot();
EXPECT_THROW(vault.allocateBoxSlot(), VaultCapacityException);
FraudDetector detector(5000.0);
EXPECT_TRUE(detector.isTransactionSuspicious(3000.0, true));
EXPECT_FALSE(detector.isTransactionSuspicious(1000.0, false));
FraudAlert alert = detector.createAlert(1, 1, 6000.0, false);
EXPECT_TRUE(alert.isHighSeverity());
EXPECT_THROW(detector.createAlert(2, 1, 500.0, false), FraudDetectedException);
AuditLog log(1);
log.recordEntry("User login");
EXPECT_EQ(log.getEntriesCount(), 1);
log.clearLogs();
AccountStatement stmt(1, 1, "2026-12", 1000.0, 1500.0);
EXPECT_DOUBLE_EQ(stmt.calculateNetChange(), 500.0);
EXPECT_TRUE(stmt.hasPositiveGrowth());
NotificationGateway sms("SMS");
sms.sendSecuritySms("+375291111111", "OTP: 1234");
EXPECT_EQ(sms.getMessagesSent(), 1);
CentralBankSystem cb("NBRB", 9.5);
cb.updateRefinancingRate(9.0);
cb.registerBranch();
EXPECT_DOUBLE_EQ(cb.calculateInterbankFee(1000.0), 3.5);
}
TEST(OperationsSecurityTest, ExtendedBankOperations) {
    BranchBudget budget("BR01", 5000.0);
    AtmMachine atm(2, "Airport", 1000.0);
    atm.setOnlineStatus(false);
    AtmMaintenanceTicket ticket(1, 2, 300.0);
    ticket.addComponentCost(50.0);
    ticket.completeRepair(budget, atm);
    EXPECT_TRUE(ticket.isCompleted());
    EXPECT_TRUE(atm.isOnline());

    ExchangeDesk desk(1, "BR01", 2000.0);
    EXPECT_DOUBLE_EQ(desk.exchangeToLocal(100.0, 3.2), 320.0);
    desk.replenishUsdPool(500.0);
    EXPECT_THROW(desk.exchangeToLocal(5000.0, 3.2), InsufficientFundsException);

    BankClient client(10, "Olga", 29, "123", "MP777", 10000.0);
    ComplianceChecklist check(1);
    EXPECT_THROW(check.verifyAll(client), UnauthorizedOperationException);
    client.verifyKyc();
    check.verifyAll(client);
    EXPECT_TRUE(check.isFullyPassed());

    RiskAssessmentModel model("v2.1", 1.5);
    double score = model.computeClientRiskScore(0.30, true);
    EXPECT_TRUE(model.isHighRiskProfile(score));

    CentralBankSystem cb("NBRB", 9.5);
    InterbankClearingHouse clearing("CLR-BY");
    clearing.submitTransfer(1000.0);
    EXPECT_GT(clearing.settleDailyBatch(cb), 990.0);
    EXPECT_THROW(clearing.submitTransfer(-10.0), BankingException);

    ClientFeedbackTicket fb(1, 10, 5);
    EXPECT_TRUE(fb.isPositive());
    fb.closeTicket();
    EXPECT_THROW(ClientFeedbackTicket(2, 10, 9), BankingException);

    BranchSchedule sched("BR01", 9, 18, false);
    EXPECT_TRUE(sched.isOpenAtHour(12, false));
    EXPECT_FALSE(sched.isOpenAtHour(12, true));
    sched.extendEveningHours(2);
    EXPECT_TRUE(sched.isOpenAtHour(19, false));

    LoanCollateralRegistry reg(1);
    EXPECT_DOUBLE_EQ(reg.calculateAverageValuation(), 0.0);
    reg.registerValuation(100000.0);
    reg.registerValuation(200000.0);
    EXPECT_DOUBLE_EQ(reg.calculateAverageValuation(), 150000.0);
}
