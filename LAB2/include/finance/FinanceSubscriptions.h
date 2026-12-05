/**
 * @file FinanceSubscriptions.h
 * @brief Financial, billing, and subscription classes for the Sports Club domain (10 classes).
 */
#ifndef FINANCE_SUBSCRIPTIONS_H
#define FINANCE_SUBSCRIPTIONS_H

#include <string>

class ClubMember;
class LoyaltyAccount;

/** @class MembershipPlan @brief Defines a subscription package and its pricing rules. */
class MembershipPlan {
private:
    int planId;               /**< Unique plan identifier. */
    std::string planName;     /**< Name of the plan (Monthly, Annual, VIP). */
    int durationDays;         /**< Validity period in days. */
    double basePrice;         /**< Standard price in USD before discounts. */

public:
    /** @brief Constructs a MembershipPlan. @param planId ID. @param planName Name. @param durationDays Days. @param basePrice Price. */
    MembershipPlan(int planId, const std::string& planName, int durationDays, double basePrice);
    /** @brief Gets plan ID. @return Integer ID. */
    int getPlanId() const { return planId; }
    /** @brief Gets duration in days. @return Days count. */
    int getDurationDays() const { return durationDays; }
    /** @brief Gets base price. @return Price in USD. */
    double getBasePrice() const { return basePrice; }
    /** @brief Computes price with optional VIP multiplier. @param isVip VIP tier flag. @return Adjusted price. */
    double calculateAdjustedPrice(bool isVip) const;
    /** @brief Checks if plan qualifies as long-term. @return True if >= 180 days. */
    bool isLongTermPlan() const;
};

/** @class DiscountPolicy @brief Calculates promotional and loyalty discounts. */
class DiscountPolicy {
private:
    int policyId;             /**< Policy identifier. */
    double maxDiscountCap;    /**< Maximum allowed discount percentage. */
    bool loyaltyStackable;    /**< Whether loyalty points can combine with discounts. */

public:
    /** @brief Constructs a DiscountPolicy. @param policyId ID. @param maxDiscountCap Max %. @param loyaltyStackable Stack flag. */
    DiscountPolicy(int policyId, double maxDiscountCap, bool loyaltyStackable);
    /** @brief Computes discounted price safely within cap. @param amount Original amount. @param discountPercent Requested %. @return Final price. */
    double applyPercentageDiscount(double amount, double discountPercent) const;
    /** @brief Computes extra loyalty discount from account points. @param loyalty LoyaltyAccount reference. @return Discount value in USD. */
    double computeLoyaltyRebate(const LoyaltyAccount& loyalty) const;
};

/** @class PromoCode @brief Promotional voucher code redeemable on subscriptions. */
class PromoCode {
private:
    std::string code;         /**< Alphanumeric voucher code. */
    double discountPercent;   /**< Discount percentage granted. */
    int remainingUses;        /**< Remaining redemption count. */
    bool active;              /**< Activation status flag. */

public:
    /** @brief Constructs a PromoCode. @param code String code. @param discountPercent Discount %. @param remainingUses Uses left. */
    PromoCode(const std::string& code, double discountPercent, int remainingUses);
    /** @brief Gets discount percentage. @return Percentage value. */
    double getDiscountPercent() const { return discountPercent; }
    /** @brief Validates and consumes one use of the promo code. */
    void redeem();
    /** @brief Deactivates the promo code permanently. */
    void deactivate();
};

/** @class Subscription @brief Active or frozen membership contract belonging to a ClubMember. */
class Subscription {
private:
    int subscriptionId;       /**< Subscription identifier. */
    int memberId;             /**< Owner ClubMember ID. */
    int remainingDays;        /**< Days remaining until expiration. */
    int frozenDaysUsed;       /**< Freeze days already consumed. */
    bool frozen;              /**< Current freeze status flag. */public:
    /** @brief Constructs a Subscription. @param subscriptionId ID. @param memberId Member ID. @param plan MembershipPlan reference. */
    Subscription(int subscriptionId, int memberId, const MembershipPlan& plan);
    /** @brief Checks if subscription is currently valid for club entry. @return True if active and days > 0. */
    bool isValidForEntry() const;
    /** @brief Freezes the subscription for a given number of days. @param days Days to freeze. */
    void freeze(int days);
    /** @brief Unfreezes an active frozen subscription. */
    void unfreeze();
    /** @brief Extends subscription validity using a plan. @param plan MembershipPlan reference. */
    void renew(const MembershipPlan& plan);
};

/** @class Invoice @brief Billing document generated for a membership or service purchase. */
class Invoice {
private:
    int invoiceId;            /**< Unique invoice number. */
    int memberId;             /**< Billed ClubMember ID. */
    double subtotalAmount;    /**< Pre-tax amount in USD. */
    double taxRate;           /**< Applicable VAT rate. */
    bool paid;                /**< Settlement status flag. */

public:
    /** @brief Constructs an Invoice. @param invoiceId ID. @param memberId Member ID. @param subtotalAmount Pre-tax total. @param taxRate VAT rate. */
    Invoice(int invoiceId, int memberId, double subtotalAmount, double taxRate);
    /** @brief Checks payment status. @return True if paid. */
    bool isPaid() const { return paid; }
    /** @brief Computes total payable including tax. @return Total amount in USD. */
    double calculateTotalWithTax() const;
    /** @brief Applies a promo code discount to the subtotal. @param promo PromoCode reference. */
    void applyPromo(PromoCode& promo);
    /** @brief Marks the invoice as settled. */
    void markAsPaid();
};

/** @class BankCard @brief Payment card linked to a club member for electronic transactions. */
class BankCard {
private:
    std::string cardNumber;   /**< Masked or full card number. */
    std::string holderName;   /**< Cardholder full name. */
    double availableLimit;    /**< Available spending limit in USD. */
    bool blocked;             /**< Security block status. */

public:
    /** @brief Constructs a BankCard. @param cardNumber Number. @param holderName Holder. @param availableLimit Limit. */
    BankCard(const std::string& cardNumber, const std::string& holderName, double availableLimit);
    /** @brief Authorizes and deducts a charge from the card. @param amount Charge amount. */
    void authorizeCharge(double amount);
    /** @brief Blocks the card against further charges. */
    void blockCard();
};

/** @class CashRegister @brief Point-of-sale register tracking daily club cash and card receipts. */
class CashRegister {
private:
    int registerId;           /**< Register terminal ID. */
    double currentBalance;    /**< Current cash drawer balance in USD. */
    int transactionsCount;    /**< Number of processed transactions. */

public:
    /** @brief Constructs a CashRegister. @param registerId Terminal ID. @param openingFloat Opening cash balance. */
    CashRegister(int registerId, double openingFloat);
    /** @brief Gets current drawer balance. @return Balance in USD. */
    double getCurrentBalance() const { return currentBalance; }
    /** @brief Records an incoming payment into the register. @param amount Payment amount. */
    void recordIncomingFunds(double amount);
    /** @brief Dispenses a refund from the register. @param amount Refund amount. */
    void dispenseRefund(double amount);
    /** @brief Closes shift and resets transaction counter. @return Closing balance. */
    double closeDailyShift();
};

/** @class Payment @brief Financial transaction settling an Invoice via card, wallet, or cash. */
class Payment {
private:
    int paymentId;            /**< Transaction identifier. */
    double amount;            /**< Paid amount in USD. */
    std::string method;       /**< Payment method (Card, Wallet, Cash). */
    bool refunded;            /**< Refund status flag. */public:
    /** @brief Constructs a Payment. @param paymentId ID. @param amount Amount. @param method Method string. */
    Payment(int paymentId, double amount, const std::string& method);
    /** @brief Processes payment using a BankCard and settles the Invoice. @param card BankCard. @param invoice Invoice. @param reg CashRegister. */
    void executeCardPayment(BankCard& card, Invoice& invoice, CashRegister& reg);
    /** @brief Processes payment using a ClubMember's internal wallet. @param member ClubMember. @param invoice Invoice. */
    void executeWalletPayment(ClubMember& member, Invoice& invoice);
    /** @brief Refunds a completed payment back to the cash register. @param reg CashRegister. */
    void refundPayment(CashRegister& reg);
};

/** @class SalarySlip @brief Monthly payroll statement for a club staff member. */
class SalarySlip {
private:
    int slipId;               /**< Payroll document ID. */
    int staffId;              /**< Employee ID. */
    double baseSalary;        /**< Fixed monthly salary in USD. */
    double bonusAmount;       /**< Performance bonus in USD. */

public:
    /** @brief Constructs a SalarySlip. @param slipId ID. @param staffId Staff ID. @param baseSalary Base pay. @param bonusAmount Bonus. */
    SalarySlip(int slipId, int staffId, double baseSalary, double bonusAmount);
    /** @brief Computes net payout after tax deduction. @param taxRate Income tax rate. @return Net salary in USD. */
    double calculateNetSalary(double taxRate) const;
    /** @brief Adds extra performance bonus to the slip. @param extraBonus Bonus amount. */
    void addBonus(double extraBonus);
};

/** @class ClubBudget @brief Central financial ledger tracking club revenue and expenses. */
class ClubBudget {
private:
    int fiscalYear;           /**< Budget fiscal year. */
    double totalFunds;        /**< Available club capital in USD. */
    double totalExpenses;     /**< Cumulative recorded expenses in USD. */double reserveFloor;      /**< Minimum protected emergency reserve in USD. */
public:
/** @brief Constructs a ClubBudget. @param fiscalYear Year. @param initialFunds Starting capital. @param reserveFloor Minimum reserve. /
ClubBudget(int fiscalYear, double initialFunds, double reserveFloor);
/* @brief Gets available funds. @return Funds in USD. /
double getTotalFunds() const { return totalFunds; }
/* @brief Allocates funds for an approved expense if reserve allows. @param amount Expense cost. /
void allocateExpense(double amount);
/* @brief Deposits revenue into the club budget. @param amount Revenue amount. /
void depositRevenue(double amount);
/* @brief Computes net profit (funds minus expenses). @return Net balance. */
double calculateNetBalance() const;
};
#endif
