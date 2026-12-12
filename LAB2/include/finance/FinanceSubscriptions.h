#ifndef FINANCE_SUBSCRIPTIONS_H
#define FINANCE_SUBSCRIPTIONS_H

#include <string>

class ClubMember;
class LoyaltyAccount;

class MembershipPlan {
private:
    int planId;
    std::string planName;
    int durationDays;
    double basePrice;
public:
    MembershipPlan(int planId, const std::string& planName, int durationDays, double basePrice);
    int getPlanId() const { return planId; }
    int getDurationDays() const { return durationDays; }
    double getBasePrice() const { return basePrice; }
    double calculateAdjustedPrice(bool isVip) const;
    bool isLongTermPlan() const;
};

class DiscountPolicy {
private:
    int policyId;
    double maxDiscountCap;
    bool loyaltyStackable;
public:
    DiscountPolicy(int policyId, double maxDiscountCap, bool loyaltyStackable);
    double applyPercentageDiscount(double amount, double discountPercent) const;
    double computeLoyaltyRebate(const LoyaltyAccount& loyalty) const;
};

class PromoCode {
private:
    std::string code;
    double discountPercent;
    int remainingUses;
    bool active;
public:
    PromoCode(const std::string& code, double discountPercent, int remainingUses);
    double getDiscountPercent() const { return discountPercent; }
    void redeem();
    void deactivate();
};

class Subscription {
private:
    int subscriptionId;
    int memberId;
    int remainingDays;
    int frozenDaysUsed;
    bool frozen;
public:
    Subscription(int subscriptionId, int memberId, const MembershipPlan& plan);
    bool isValidForEntry() const;
    void freeze(int days);
    void unfreeze();
    void renew(const MembershipPlan& plan);
};

class Invoice {
private:
    int invoiceId;
    int memberId;
    double subtotalAmount;
    double taxRate;
    bool paid;
public:
    Invoice(int invoiceId, int memberId, double subtotalAmount, double taxRate);
    bool isPaid() const { return paid; }
    double calculateTotalWithTax() const;
    void applyPromo(PromoCode& promo);
    void markAsPaid();
};

class BankCard {
private:
    std::string cardNumber;
    std::string holderName;
    double availableLimit;
    bool blocked;
public:
    BankCard(const std::string& cardNumber, const std::string& holderName, double availableLimit);
    void authorizeCharge(double amount);
    void blockCard();
};

class CashRegister {
private:
    int registerId;
    double currentBalance;
    int transactionsCount;
public:
    CashRegister(int registerId, double openingFloat);
    double getCurrentBalance() const { return currentBalance; }
    void recordIncomingFunds(double amount);
    void dispenseRefund(double amount);
    double closeDailyShift();
};

class Payment {
private:
    int paymentId;
    double amount;
    std::string method;
    bool refunded;
public:
    Payment(int paymentId, double amount, const std::string& method);
    void executeCardPayment(BankCard& card, Invoice& invoice, CashRegister& reg);
    void executeWalletPayment(ClubMember& member, Invoice& invoice);
    void refundPayment(CashRegister& reg);
};

class SalarySlip {
private:
    int slipId;
    int staffId;
    double baseSalary;
    double bonusAmount;
public:
    SalarySlip(int slipId, int staffId, double baseSalary, double bonusAmount);
    double calculateNetSalary(double taxRate) const;
    void addBonus(double extraBonus);
};

class ClubBudget {
private:
    int fiscalYear;
    double totalFunds;
    double totalExpenses;
    double reserveFloor;
public:
    ClubBudget(int fiscalYear, double initialFunds, double reserveFloor);
    double getTotalFunds() const { return totalFunds; }
    void allocateExpense(double amount);
    void depositRevenue(double amount);
    double calculateNetBalance() const;
};

#endif
