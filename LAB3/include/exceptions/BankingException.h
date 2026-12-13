#ifndef BANKING_EXCEPTION_H
#define BANKING_EXCEPTION_H

#include <stdexcept>
#include <string>

class BankingException : public std::runtime_error {
public:
    explicit BankingException(const std::string& message) : std::runtime_error(message) {}
};

class InsufficientFundsException : public BankingException {
public:
    explicit InsufficientFundsException(const std::string& message) : BankingException(message) {}
};

class AccountFrozenException : public BankingException {
public:
    explicit AccountFrozenException(const std::string& message) : BankingException(message) {}
};

class CardBlockedException : public BankingException {
public:
    explicit CardBlockedException(const std::string& message) : BankingException(message) {}
};

class InvalidPinException : public BankingException {
public:
    explicit InvalidPinException(const std::string& message) : BankingException(message) {}
};

class DailyLimitExceededException : public BankingException {
public:
    explicit DailyLimitExceededException(const std::string& message) : BankingException(message) {}
};

class LoanRejectedException : public BankingException {
public:
    explicit LoanRejectedException(const std::string& message) : BankingException(message) {}
};

class FraudDetectedException : public BankingException {
public:
    explicit FraudDetectedException(const std::string& message) : BankingException(message) {}
};

class InvalidIbanException : public BankingException {
public:
    explicit InvalidIbanException(const std::string& message) : BankingException(message) {}
};

class AtmOutOfCashException : public BankingException {
public:
    explicit AtmOutOfCashException(const std::string& message) : BankingException(message) {}
};

class InvalidClientDataException : public BankingException {
public:
    explicit InvalidClientDataException(const std::string& message) : BankingException(message) {}
};

class UnauthorizedOperationException : public BankingException {
public:
    explicit UnauthorizedOperationException(const std::string& message) : BankingException(message) {}
};

class VaultCapacityException : public BankingException {
public:
    explicit VaultCapacityException(const std::string& message) : BankingException(message) {}
};

#endif
