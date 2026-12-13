#ifndef BANKING_CONSTANTS_H
#define BANKING_CONSTANTS_H

namespace BankingConstants {
    constexpr int MIN_CLIENT_AGE = 18;
    constexpr double MIN_OPENING_DEPOSIT = 10.0;
    constexpr double MAX_DAILY_ATM_LIMIT = 5000.0;
    constexpr double SWIFT_TRANSFER_FEE = 25.0;
    constexpr double OVERDRAFT_PENALTY_RATE = 0.05;
    constexpr double MAX_LOAN_DTI_RATIO = 0.45;
    constexpr double MIN_CREDIT_SCORE = 600.0;
    constexpr double VIP_ASSETS_THRESHOLD = 50000.0;
    constexpr double VAULT_MIN_RESERVE = 10000.0;
    constexpr int MAX_PIN_ATTEMPTS = 3;
}

#endif
