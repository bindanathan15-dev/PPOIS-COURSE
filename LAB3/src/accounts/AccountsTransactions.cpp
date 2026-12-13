#include "accounts/AccountsTransactions.h"
#include "core/Constants.h"
#include "exceptions/BankingException.h"

CurrencyRate::CurrencyRate(const std::string& sourceCurrency, const std::string& targetCurrency, double exchangeRate)
    : sourceCurrency(sourceCurrency), targetCurrency(targetCurrency), exchangeRate(exchangeRate) {
    if (exchangeRate <= 0.0) {
        throw BankingException("Exchange rate must be strictly positive.");
    }
}

double CurrencyRate::convert(double amount) const {
    if (amount < 0.0) {
        throw BankingException("Amount to convert cannot be negative.");
    }
    return amount * exchangeRate;
}

void CurrencyRate::updateRate(double newRate) {
    if (newRate <= 0.0) {
        throw BankingException("Updated exchange rate must be positive.");
    }
    exchangeRate = newRate;
}

void IbanValidator::validateOrThrow(const std::string& iban) {
    if (iban.size() < 15 || iban.size() > 34) {
        throw InvalidIbanException("IBAN length must be between 15 and 34 characters.");
    }
}

std::string IbanValidator::extractCountryCode(const std::string& iban) {
    validateOrThrow(iban);
    return iban.substr(0, 2);
}

BankAccount::BankAccount(int accountId, const std::string& iban, int ownerId,
                         double initialBalance, const std::string& currency)
    : accountId(accountId),
      iban(iban),
      ownerId(ownerId),
      balance(initialBalance),
      currency(currency),
      frozen(false) {
    IbanValidator::validateOrThrow(iban);
    if (initialBalance < 0.0) {
        throw InsufficientFundsException("Initial account balance cannot be negative.");
    }
}

void BankAccount::deposit(double amount) {
    if (frozen) {
        throw AccountFrozenException("Cannot deposit into a frozen account.");
    }
    if (amount <= 0.0) {
        throw InsufficientFundsException("Deposit amount must be positive.");
    }
    balance += amount;
}

void BankAccount::withdraw(double amount) {
    if (frozen) {
        throw AccountFrozenException("Cannot withdraw from a frozen account.");
    }
    if (amount <= 0.0) {
        throw InsufficientFundsException("Withdrawal amount must be positive.");
    }
    if (amount > balance) {
        throw InsufficientFundsException("Insufficient account balance.");
    }
    balance -= amount;
}

void BankAccount::freezeAccount(const std::string& reason) {
    if (reason.empty()) {
        throw BankingException("Freeze reason must be provided.");
    }
    frozen = true;
}

void BankAccount::unfreezeAccount() {
    frozen = false;
}

CheckingAccount::CheckingAccount(int accountId, const std::string& iban, int ownerId, double initialBalance,
                                 const std::string& currency, double overdraftLimit, double dailyTransferCap)
    : BankAccount(accountId, iban, ownerId, initialBalance, currency),
      overdraftLimit(overdraftLimit),
      dailyTransferCap(dailyTransferCap),
      transferredToday(0.0) {}

void CheckingAccount::withdraw(double amount) {
    if (frozen) {
        throw AccountFrozenException("Checking account is frozen.");
    }
    if (amount <= 0.0) {
        throw InsufficientFundsException("Withdrawal amount must be positive.");
    }
    if (transferredToday + amount > dailyTransferCap) {
        throw DailyLimitExceededException("Daily checking withdrawal/transfer cap exceeded.");
    }
    if (amount > balance + overdraftLimit) {
        throw InsufficientFundsException("Amount exceeds checking balance plus overdraft limit.");
    }
    balance -= amount;
    transferredToday += amount;
}

void CheckingAccount::resetDailyCounter() {
    transferredToday = 0.0;
}

double CheckingAccount::getAvailableWithOverdraft() const {
    return balance + overdraftLimit;
}

SavingsAccount::SavingsAccount(int accountId, const std::string& iban, int ownerId, double initialBalance,
                               const std::string& currency, double annualInterestRate, int maxFreeWithdrawals)
    : BankAccount(accountId, iban, ownerId, initialBalance, currency),
      annualInterestRate(annualInterestRate),
      withdrawalsThisMonth(0),
      maxFreeWithdrawals(maxFreeWithdrawals) {}

void SavingsAccount::withdraw(double amount) {
    if (withdrawalsThisMonth >= maxFreeWithdrawals) {
        throw DailyLimitExceededException("Monthly free withdrawal limit reached for savings account.");
    }
    BankAccount::withdraw(amount);
    withdrawalsThisMonth++;
}

double SavingsAccount::accrueMonthlyInterest() {
    double interest = balance * (annualInterestRate / 100.0) / 12.0;
    balance += interest;
    return interest;
}

void SavingsAccount::resetMonthlyWithdrawals() {
    withdrawalsThisMonth = 0;
}

DepositCertificate::DepositCertificate(int certificateId, int ownerId, double principalAmount,
                                       double fixedRatePercent, int termMonths)
    : certificateId(certificateId),
      ownerId(ownerId),
      principalAmount(principalAmount),
      fixedRatePercent(fixedRatePercent),
      termMonths(termMonths),
      matured(false) {
    if (principalAmount <= 0.0 || termMonths <= 0) {
        throw BankingException("Deposit certificate principal and term must be positive.");
    }
}

double DepositCertificate::calculateMaturityPayout() const {
    double years = static_cast<double>(termMonths) / 12.0;
    return principalAmount * (1.0 + (fixedRatePercent / 100.0) * years);
}

void DepositCertificate::markMatured() {
    matured = true;
}

double DepositCertificate::redeemEarlyWithPenalty() const {
    if (matured) {
        return calculateMaturityPayout();
    }
    return principalAmount * (1.0 - BankingConstants::OVERDRAFT_PENALTY_RATE);
}

BankCard::BankCard(const std::string& cardNumber, int linkedAccountId, int pinCode)
    : cardNumber(cardNumber),
      linkedAccountId(linkedAccountId),
      pinHash(pinCode * 31 + 7),
      failedPinAttempts(0),
      blocked(false) {
    if (cardNumber.empty() || pinCode < 1000 || pinCode > 9999) {
        throw BankingException("Card number cannot be empty and PIN must be 4 digits.");
    }
}

void BankCard::verifyPin(int enteredPin) {
    if (blocked) {
        throw CardBlockedException("Bank card is blocked.");
    }
    if (enteredPin * 31 + 7 != pinHash) {
        failedPinAttempts++;
        if (failedPinAttempts >= BankingConstants::MAX_PIN_ATTEMPTS) {
            blocked = true;
            throw CardBlockedException("Card blocked after maximum failed PIN attempts.");
        }
        throw InvalidPinException("Incorrect PIN entered.");
    }
    failedPinAttempts = 0;
}

void BankCard::blockCard() {
    blocked = true;
}

void BankCard::unblockCard() {
    blocked = false;
    failedPinAttempts = 0;
}

DebitCard::DebitCard(const std::string& cardNumber, int linkedAccountId, int pinCode, double dailyPosLimit)
    : BankCard(cardNumber, linkedAccountId, pinCode),
      dailyPosLimit(dailyPosLimit),
      spentToday(0.0) {}

void DebitCard::payAtTerminal(BankAccount& account, double amount, int pin) {
    verifyPin(pin);
    if (spentToday + amount > dailyPosLimit) {
        throw DailyLimitExceededException("Debit card daily POS limit exceeded.");
    }
    account.withdraw(amount);
    spentToday += amount;
}

void DebitCard::resetDailySpend() {
    spentToday = 0.0;
}

CreditCard::CreditCard(const std::string& cardNumber, int linkedAccountId, int pinCode,
                       double creditLimit, double aprPercent)
    : BankCard(cardNumber, linkedAccountId, pinCode),
      creditLimit(creditLimit),
      currentDebt(0.0),
      aprPercent(aprPercent) {}

void CreditCard::chargePurchase(double amount, int pin) {
    verifyPin(pin);
    if (amount <= 0.0) {
        throw BankingException("Purchase amount must be positive.");
    }
    if (currentDebt + amount > creditLimit) {
        throw DailyLimitExceededException("Credit card limit exceeded.");
    }
    currentDebt += amount;
}

void CreditCard::repayDebt(BankAccount& sourceAccount, double amount) {
    if (amount <= 0.0 || amount > currentDebt) {
        throw BankingException("Repayment amount must be positive and not exceed current debt.");
    }
    sourceAccount.withdraw(amount);
    currentDebt -= amount;
}

double CreditCard::getAvailableCredit() const {
    return creditLimit - currentDebt;
}

Transaction::Transaction(int transactionId, const std::string& sourceIban,
                         const std::string& targetIban, double amount)
    : transactionId(transactionId),
      sourceIban(sourceIban),
      targetIban(targetIban),
      amount(amount),
      status("Pending") {}

void Transaction::markCompleted() {
    status = "Completed";
}

void Transaction::markFailed() {
    status = "Failed";
}

WireTransfer::WireTransfer(int transferId, const std::string& swiftBic, double amount, bool international)
    : transferId(transferId), swiftBic(swiftBic), amount(amount), international(international) {
    if (swiftBic.size() < 8) {
        throw BankingException("SWIFT/BIC code must be at least 8 characters.");
    }
}

double WireTransfer::calculateFee() const {
    return international ? BankingConstants::SWIFT_TRANSFER_FEE : 0.0;
}

Transaction WireTransfer::execute(BankAccount& sender, BankAccount& receiver) {
    double totalDebit = amount + calculateFee();
    sender.withdraw(totalDebit);
    receiver.deposit(amount);
    Transaction tx(transferId, sender.getIban(), receiver.getIban(), amount);
    tx.markCompleted();
    return tx;
}

StandingOrder::StandingOrder(int orderId, double recurringAmount, int intervalDays)
    : orderId(orderId), recurringAmount(recurringAmount), intervalDays(intervalDays), active(true) {
    if (recurringAmount <= 0.0 || intervalDays <= 0) {
        throw BankingException("Standing order amount and interval must be positive.");
    }
}

void StandingOrder::executeCycle(BankAccount& sender, BankAccount& receiver) {
    if (!active) {
        throw UnauthorizedOperationException("Standing order is inactive.");
}
sender.withdraw(recurringAmount);
receiver.deposit(recurringAmount);
}
void StandingOrder::cancelOrder() {
active = false;
}
