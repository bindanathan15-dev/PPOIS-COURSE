/**
 * @file ServicesAnalytics.cpp
 * @brief Implementation of access control, loyalty, reviews, analytics, and notification classes.
 */
#include "services/ServicesAnalytics.h"
#include "core/CorePeople.h"
#include "exceptions/SportsClubException.h"
#include "finance/FinanceSubscriptions.h"

LoyaltyAccount::LoyaltyAccount(int accountId, int memberId, int initialPoints)
    : accountId(accountId), memberId(memberId), pointsBalance(initialPoints) {}

void LoyaltyAccount::earnPoints(int points) {
    if (points > 0) {
        pointsBalance += points;
    }
}

void LoyaltyAccount::redeemPoints(int points) {
    if (points <= 0 || points > pointsBalance) {
        throw InsufficientFundsException("Insufficient loyalty points for redemption.");
    }
    pointsBalance -= points;
}

bool LoyaltyAccount::isVipLoyaltyTier() const {
    constexpr int VIP_POINTS_THRESHOLD = 500;
    return pointsBalance >= VIP_POINTS_THRESHOLD;
}

AccessCard::AccessCard(int cardId, int memberId, const std::string& rfidToken)
    : cardId(cardId), memberId(memberId), rfidToken(rfidToken), blocked(false) {}

bool AccessCard::validateAccess(const Subscription& subscription) const {
    if (blocked || rfidToken.empty()) {
        throw UnauthorizedAccessException("Access card is blocked or invalid.");
    }
    return subscription.isValidForEntry();
}

void AccessCard::blockCard() {
    blocked = true;
}

void AccessCard::unblockCard() {
    blocked = false;
}

AccessTurnstile::AccessTurnstile(int turnstileId, const std::string& location)
    : turnstileId(turnstileId), location(location), dailyEntriesCount(0) {}

void AccessTurnstile::scanAndGrantEntry(const AccessCard& card, const Subscription& subscription) {
    if (card.validateAccess(subscription)) {
        dailyEntriesCount++;
    }
}

void AccessTurnstile::resetDailyCounter() {
    dailyEntriesCount = 0;
}

FeedbackReview::FeedbackReview(int reviewId, int memberId, int ratingStars)
    : reviewId(reviewId), memberId(memberId), ratingStars(ratingStars) {
    if (ratingStars < 1 || ratingStars > 5) {
        throw SportsClubException("Review rating must be between 1 and 5 stars.");
    }
}

bool FeedbackReview::isPositiveFeedback() const {
    return ratingStars >= 4;
}

void FeedbackReview::updateRating(int newRating) {
    if (newRating < 1 || newRating > 5) {
        throw SportsClubException("Updated rating must be between 1 and 5 stars.");
    }
    ratingStars = newRating;
}

ClubAnalytics::ClubAnalytics(int reportId, int totalTrackedMembers)
    : reportId(reportId), totalTrackedMembers(totalTrackedMembers) {}

void ClubAnalytics::recordReview(const FeedbackReview& review) {
    collectedRatings.push_back(review.getRatingStars());
}

double ClubAnalytics::computeAverageRating() const {
    if (collectedRatings.empty()) {
        return 0.0;
    }
    int sum = 0;
    for (int rating : collectedRatings) {
        sum += rating;
    }
    return static_cast<double>(sum) / static_cast<double>(collectedRatings.size());
}

double ClubAnalytics::computeRetentionRate(int retainedMembers) const {
    if (totalTrackedMembers <= 0) {
        return 0.0;
    }
    return (static_cast<double>(retainedMembers) / static_cast<double>(totalTrackedMembers)) * 100.0;
}

NotificationService::NotificationService(int serviceId, const std::string& channel)
    : serviceId(serviceId), channel(channel), sentMessagesCount(0) {}

void NotificationService::sendReminder(const ClubMember& member, const std::string& message) {
    if (message.empty()) {
        throw SportsClubException("Notification message cannot be empty.");
    }
    if (!member.isActive()) {
        throw MemberNotFoundException("Cannot send reminder to inactive member.");
    }
    sentMessagesCount++;
}
