/**
 * @file ServicesAnalytics.h
 * @brief Access control, loyalty, reviews, analytics, and notification classes (6 classes).
 */
#ifndef SERVICES_ANALYTICS_H
#define SERVICES_ANALYTICS_H

#include <string>
#include <vector>

class Subscription;
class ClubMember;

/** @class LoyaltyAccount @brief Tracks accumulated reward points for a ClubMember. */
class LoyaltyAccount {
private:
    int accountId;            /**< Loyalty account identifier. */
    int memberId;             /**< Owner ClubMember ID. */
    int pointsBalance;        /**< Available reward points. */

public:
    /** @brief Constructs a LoyaltyAccount. @param accountId ID. @param memberId Member ID. @param initialPoints Starting points. */
    LoyaltyAccount(int accountId, int memberId, int initialPoints);
    /** @brief Gets points balance. @return Points integer. */
    int getPointsBalance() const { return pointsBalance; }
    /** @brief Adds reward points to the balance. @param points Positive points earned. */
    void earnPoints(int points);
    /** @brief Redeems reward points if sufficient balance exists. @param points Points to spend. */
    void redeemPoints(int points);
    /** @brief Checks if member qualifies for VIP loyalty tier. @return True if >= 500 points. */
    bool isVipLoyaltyTier() const;
};

/** @class AccessCard @brief RFID entry card issued to a club member. */
class AccessCard {
private:
    int cardId;               /**< Card identifier. */
    int memberId;             /**< Assigned ClubMember ID. */
    std::string rfidToken;    /**< Unique RFID badge code. */
    bool blocked;             /**< Security block status. */

public:
    /** @brief Constructs an AccessCard. @param cardId ID. @param memberId Member ID. @param rfidToken Token string. */
    AccessCard(int cardId, int memberId, const std::string& rfidToken);
    /** @brief Validates card status and linked subscription before entry. @param subscription Subscription reference. @return True if valid. */
    bool validateAccess(const Subscription& subscription) const;
    /** @brief Blocks the RFID card immediately. */
    void blockCard();
    /** @brief Reactivates a blocked RFID card. */
    void unblockCard();
};

/** @class AccessTurnstile @brief Physical entry gate validating member AccessCards. */
class AccessTurnstile {
private:
    int turnstileId;          /**< Gate identifier. */
    std::string location;     /**< Gate placement (Main Entrance, Pool Gate). */
    int dailyEntriesCount;    /**< Total entries granted today. */

public:
    /** @brief Constructs an AccessTurnstile. @param turnstileId ID. @param location Gate location. */
    AccessTurnstile(int turnstileId, const std::string& location);
    /** @brief Scans card and grants entry if subscription is valid. @param card AccessCard. @param subscription Subscription. */
    void scanAndGrantEntry(const AccessCard& card, const Subscription& subscription);
    /** @brief Resets daily entry counter at end of day. */
    void resetDailyCounter();
};

/** @class FeedbackReview @brief Member rating and review submitted after a workout session. */
class FeedbackReview {
private:
    int reviewId;             /**< Review identifier. */
    int memberId;             /**< Author ClubMember ID. */
    int ratingStars;          /**< Star rating from 1 to 5. */

public:
    /** @brief Constructs a FeedbackReview. @param reviewId ID. @param memberId Member ID. @param ratingStars Rating (1-5). */
    FeedbackReview(int reviewId, int memberId, int ratingStars);
    /** @brief Gets star rating. @return Integer 1-5. */
    int getRatingStars() const { return ratingStars; }
    /** @brief Checks if review is considered positive. @return True if >= 4 stars. */
    bool isPositiveFeedback() const;
    /** @brief Updates the star rating within valid bounds. @param newRating New rating (1-5). */
    void updateRating(int newRating);
};/** @class ClubAnalytics @brief Aggregates member satisfaction and retention metrics. */
class ClubAnalytics {
private:
    int reportId;             /**< Analytics report identifier. */
    std::vector<int> collectedRatings; /**< Stored review ratings. */
    int totalTrackedMembers;  /**< Baseline member count for retention calculation. */

public:
    /** @brief Constructs a ClubAnalytics engine. @param reportId ID. @param totalTrackedMembers Baseline members. */
    ClubAnalytics(int reportId, int totalTrackedMembers);
    /** @brief Records a FeedbackReview into analytics dataset. @param review FeedbackReview reference. */
    void recordReview(const FeedbackReview& review);
    /** @brief Computes average satisfaction rating across all reviews. @return Average stars. */
    double computeAverageRating() const;
    /** @brief Computes member retention rate percentage. @param retainedMembers Active retained count. @return Percentage 0-100. */
    double computeRetentionRate(int retainedMembers) const;
};

/** @class NotificationService @brief Dispatches renewal and booking reminders to members. */
class NotificationService {
private:
    int serviceId;            /**< Service instance ID. */
    std::string channel;      /**< Delivery channel (SMS, Email, Push). */
    int sentMessagesCount;    /**< Total notifications dispatched. */

public:
    /** @brief Constructs a NotificationService. @param serviceId ID. @param channel Delivery channel. */
    NotificationService(int serviceId, const std::string& channel);
    /** @brief Sends a personalized reminder message to a member. @param member Target ClubMember. @param message Notification body. */
    void sendReminder(const ClubMember& member, const std::string& message);
    /** @brief Gets total messages sent. @return Sent count. */
    int getSentMessagesCount() const { return sentMessagesCount; }
};

#endif
