# Banking System Management (PPOIS — Lab Assignment #3)

## Overview
Object-oriented C++17 model of a commercial banking and financial services system (**Банковская система**), organized into modular headers (`include/`), implementations (`src/`), CLI application (`cli/`), and automated unit tests (`tests/`).

## Quantitative Summary
- **Classes:** 52
- **Fields:** 208
- **Substantive Behaviors (Methods):** 159
- **Associations:** 56
- **Custom Exception Classes:** 13

## Classes Specification

| Class | Fields | Methods | Related Classes |
| :--- | :---: | :---: | :--- |
| `Person` | 4 | 4 | Base class |
| `BankClient` | 4 | 6 | `Person` |
| `CorporateClient` | 3 | 3 | `BankClient` |
| `BankEmployee` | 4 | 3 | `Person` |
| `Teller` | 3 | 3 | `BankEmployee`, `BankAccount` |
| `LoanOfficer` | 3 | 2 | `BankEmployee`, `LoanApplication`, `CreditProfile` |
| `BranchManager` | 3 | 3 | `BankEmployee`, `BranchBudget`, `BankAccount` |
| `FinancialAdvisor` | 3 | 2 | `BankEmployee`, `InvestmentPortfolio` |
| `SecurityAuditor` | 3 | 2 | `BankEmployee`, `FraudAlert`, `BankAccount`, `AuditReport` |
| `VaultCustodian` | 3 | 2 | `BankEmployee`, `SafeDepositBox`, `BankClient` |
| `CurrencyRate` | 3 | 2 | Standalone |
| `IbanValidator` | 0 | 2 | `BankAccount` |
| `BankAccount` | 6 | 7 | `IbanValidator` |
| `CheckingAccount` | 3 | 3 | `BankAccount` |
| `SavingsAccount` | 3 | 3 | `BankAccount` |
| `DepositCertificate` | 6 | 3 | `BankClient` |
| `BankCard` | 5 | 4 | `BankAccount` |
| `DebitCard` | 2 | 2 | `BankCard`, `BankAccount` |
| `CreditCard` | 3 | 3 | `BankCard`, `BankAccount` |
| `Transaction` | 5 | 3 | `BankAccount` |
| `WireTransfer` | 4 | 2 | `BankAccount`, `Transaction` |
| `StandingOrder` | 4 | 3 | `BankAccount` |
| `CreditProfile` | 4 | 3 | `BankClient` |
| `CollateralAsset` | 4 | 3 | `LoanContract` |
| `LoanApplication` | 6 | 4 | `BankClient` |
| `LoanContract` | 6 | 4 | `BankAccount` |
| `MortgageLoan` | 3 | 2 | `LoanContract` |
| `AutoLoan` | 3 | 2 | `LoanContract` |
| `PaymentSchedule` | 4 | 3 | `LoanContract` |
| `StockAsset` | 3 | 2 | `InvestmentPortfolio` |
| `BondAsset` | 4 | 2 | `InvestmentPortfolio` |
| `InvestmentPortfolio` | 5 | 4 | `StockAsset`, `BondAsset` |
| `BankBranch` | 4 | 4 | `BankClient` |
| `AtmMachine` | 4 | 5 | `BankAccount`, `BankCard` |
| `SafeDepositBox` | 4 | 3 | `BankClient` |
| `BankVault` | 4 | 3 | `SafeDepositBox` |
| `BranchBudget` | 3 | 3 | `BankBranch` |
| `FraudAlert` | 5 | 3 | `BankAccount` |
| `FraudDetector` | 2 | 2 | `FraudAlert` |
| `AuditLog` | 2 | 3 | Standalone |
| `AuditReport` | 4 | 2 | `BankBranch` |
| `AccountStatement` | 5 | 2 | `BankAccount` |
| `NotificationGateway` | 2 | 2 | `BankClient` |
| `CentralBankSystem` | 3 | 3 | `BankBranch` |
| `AtmMaintenanceTicket` | 4 | 3 | `BranchBudget`, `AtmMachine` |
| `ExchangeDesk` | 4 | 2 | `BankBranch` |
| `ComplianceChecklist` | 4 | 2 | `BankClient` |
| `RiskAssessmentModel` | 3 | 2 | `CreditProfile` |
| `InterbankClearingHouse` | 3 | 2 | `CentralBankSystem` |
| `ClientFeedbackTicket` | 4 | 2 | `BankClient` |
| `BranchSchedule` | 4 | 2 | `BankBranch` |
| `LoanCollateralRegistry` | 3 | 2 | `CollateralAsset` |

## Custom Exceptions (13)
1. `BankingException` (base exception inheriting from `std::runtime_error`)
2. `InsufficientFundsException`
3. `AccountFrozenException`
4. `CardBlockedException`
5. `InvalidPinException`
6. `DailyLimitExceededException`
7. `LoanRejectedException`
8. `FraudDetectedException`
9. `InvalidIbanException`
10. `AtmOutOfCashException`
11. `InvalidClientDataException`
12. `UnauthorizedOperationException`
13. `VaultCapacityException`
