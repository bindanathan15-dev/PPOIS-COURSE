#include <iostream>
#include "core/CorePeople.h"
#include "accounts/AccountsTransactions.h"
#include "loans/LoansInvestments.h"
#include "operations/OperationsSecurity.h"

int main() {
    BankClient client(1, "Nathan Binda", 22, "+375291000001", "CD998877", 15000.0);
    client.verifyKyc();

    CheckingAccount acc1(101, "BY86AKBB10100000000010000001", 1, 5000.0, "USD", 1000.0, 4000.0);
    SavingsAccount acc2(102, "BY86AKBB10100000000010000002", 1, 10000.0, "USD", 4.5, 3);

    WireTransfer swift(501, "AKBBBY2X", 1200.0, true);
    Transaction tx = swift.execute(acc1, acc2);

    std::cout << "=== Banking System CLI (Lab 3) ===\n";
    std::cout << "Client: " << client.getFullName() << " | Tier: " << client.getClientTier() << "\n";
    std::cout << "Wire Transfer Status: " << tx.getStatus() << " | Checking Balance: " << acc1.getBalance() << " USD\n";
    return 0;
}
