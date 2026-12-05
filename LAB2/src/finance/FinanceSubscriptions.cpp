/**
 * @file FinanceSubscriptions.cpp
 * @brief Implementation of financial, billing, and subscription classes.
 */
#include "finance/FinanceSubscriptions.h"
#include "core/Constants.h"
#include "core/CorePeople.h"
#include "exceptions/SportsClubException.h"
#include "services/ServicesAnalytics.h"

MembershipPlan::MembershipPlan(int planId, const std::string& planName, int durationDays, double basePrice)
    : planId(planId), planName(planName), durationDays(durationDays), basePrice(basePrice) {
    if (durationDays <= 0 || basePrice < 0.0) {
        throw SportsClubException("Invalid membership plan duration or price.");
    }
}

double MembershipPlan::calculateAdjustedPrice(bool isVip) const {
    return isVip ? basePrice * SportsClubConstants::PREMIUM_MULTIPLIER : basePrice;
}

bool MembershipPlan::isLongTermPlan() const {
    return durationDays >= 180;
}

DiscountPolicy::DiscountPolicy(int policyId, double maxDiscountCap, bool loyaltyStackable)
    : policyId(policyId), maxDiscountCap(maxDiscountCap), loyaltyStackable(loyaltyStackable) {}

double DiscountPolicy::applyPercentageDiscount(double amount, double discountPercent) const {
    double applied = discountPercent > maxDiscountCap ? maxDiscountCap : discountPercent;
    if (applied < 0.0) {
        applied = 0.0;
    }
    return amount * (1.0 - applied / 100.0);
}

double DiscountPolicy::computeLoyaltyRebate(const LoyaltyAccount& loyalty) const {
    if (!loyaltyStackable) {
        return 0.0;
    }
    return loyalty.getPointsBalance() * SportsClubConstants::LOYALTY_POINT_VALUE;
}

PromoCode::PromoCode(const std::string& code, double discountPercent, int remainingUses)
    : code(code), discountPercent(discountPercent), remainingUses(remainingUses), active(true) {
    if (code.empty()  discountPercent <= 0.0  discountPercent > SportsClubConstants::MAX_DISCOUNT_PERCENT) {
        throw InvalidPromoCodeException("Invalid promo code configuration: " + code);
    }
}

void PromoCode::redeem() {
    if (!active || remainingUses <= 0) {
        throw InvalidPromoCodeException("Promo code is expired or exhausted: " + code);
    }
    remainingUses--;
    if (remainingUses == 0) {
        active = false;
    }
}

void PromoCode::deactivate() {
    active = false;
}

Subscription::Subscription(int subscriptionId, int memberId, const MembershipPlan& plan)
    : subscriptionId(subscriptionId),
      memberId(memberId),
      remainingDays(plan.getDurationDays()),
      frozenDaysUsed(0),
      frozen(false) {}

bool Subscription::isValidForEntry() const {
    if (frozen) {
        throw FrozenSubscriptionException("Subscription is currently frozen.");
    }
    if (remainingDays <= 0) {
        throw ExpiredSubscriptionException("Subscription has expired.");
    }
    return true;
}

void Subscription::freeze(int days) {
    if (days <= 0 || frozenDaysUsed + days > SportsClubConstants::MAX_FREEZE_DAYS) {
        throw FrozenSubscriptionException("Freeze request exceeds maximum allowed days.");
    }
    frozen = true;
    frozenDaysUsed += days;
}

void Subscription::unfreeze() {
    frozen = false;
}

void Subscription::renew(const MembershipPlan& plan) {
    frozen = false;
    remainingDays += plan.getDurationDays();
}

Invoice::Invoice(int invoiceId, int memberId, double subtotalAmount, double taxRate)
    : invoiceId(invoiceId), memberId(memberId), subtotalAmount(subtotalAmount), taxRate(taxRate), paid(false) {}

double Invoice::calculateTotalWithTax() const {
    return subtotalAmount * (1.0 + taxRate);
}

void Invoice::applyPromo(PromoCode& promo) {
    promo.redeem();
    subtotalAmount *= (1.0 - promo.getDiscountPercent() / 100.0);
}

void Invoice::markAsPaid() {
    paid = true;
}

BankCard::BankCard(const std::string& cardNumber, const std::string& holderName, double availableLimit)
    : cardNumber(cardNumber), holderName(holderName), availableLimit(availableLimit), blocked(false) {}void BankCard::authorizeCharge(double amount) {
    if (blocked) {
        throw UnauthorizedAccessException("Bank card is blocked.");
    }
    if (amount > availableLimit) {
        throw InsufficientFundsException("Bank card limit exceeded.");
    }
    availableLimit -= amount;
}

void BankCard::blockCard() {
    blocked = true;
}

CashRegister::CashRegister(int registerId, double openingFloat)
    : registerId(registerId), currentBalance(openingFloat), transactionsCount(0) {}

void CashRegister::recordIncomingFunds(double amount) {
    if (amount <= 0.0) {
        throw InsufficientFundsException("Incoming payment must be positive.");
    }
    currentBalance += amount;
    transactionsCount++;
}

void CashRegister::dispenseRefund(double amount) {
    if (amount > currentBalance) {
        throw InsufficientFundsException("Cash register lacks funds for refund.");
    }
    currentBalance -= amount;
    transactionsCount++;
}

double CashRegister::closeDailyShift() {
    transactionsCount = 0;
    return currentBalance;
}

Payment::Payment(int paymentId, double amount, const std::string& method)
    : paymentId(paymentId), amount(amount), method(method), refunded(false) {}

void Payment::executeCardPayment(BankCard& card, Invoice& invoice, CashRegister& reg) {
    double total = invoice.calculateTotalWithTax();
    card.authorizeCharge(total);
    reg.recordIncomingFunds(total);
    invoice.markAsPaid();
    amount = total;
}

void Payment::executeWalletPayment(ClubMember& member, Invoice& invoice) {
    double total = invoice.calculateTotalWithTax();
    member.deductFromWallet(total);
    invoice.markAsPaid();
    amount = total;
}

void Payment::refundPayment(CashRegister& reg) {
    if (refunded) {
        throw SportsClubException("Payment has already been refunded.");
    }
    reg.dispenseRefund(amount);
    refunded = true;
}

SalarySlip::SalarySlip(int slipId, int staffId, double baseSalary, double bonusAmount)
    : slipId(slipId), staffId(staffId), baseSalary(baseSalary), bonusAmount(bonusAmount) {}

double SalarySlip::calculateNetSalary(double taxRate) const {
    double gross = baseSalary + bonusAmount;
    return gross * (1.0 - taxRate);
}

void SalarySlip::addBonus(double extraBonus) {
    if (extraBonus > 0.0) {
        bonusAmount += extraBonus;
    }
}

ClubBudget::ClubBudget(int fiscalYear, double initialFunds, double reserveFloor)
    : fiscalYear(fiscalYear), totalFunds(initialFunds), totalExpenses(0.0), reserveFloor(reserveFloor) {}

void ClubBudget::allocateExpense(double amount) {
    if (totalFunds - amount < reserveFloor) {
        throw InsufficientFundsException("Expense violates minimum club reserve floor.");
    }
    totalFunds -= amount;
    totalExpenses += amount;
}

void ClubBudget::depositRevenue(double amount) {
    if (amount > 0.0) {
        totalFunds += amount;
    }
}

double ClubBudget::calculateNetBalance() const {
    return totalFunds - totalExpenses;
}
