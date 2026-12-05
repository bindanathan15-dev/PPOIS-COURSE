/**
 * @file Constants.h
 * @brief Domain constants for the Sports Club management system.
 */
#ifndef SPORTS_CLUB_CONSTANTS_H
#define SPORTS_CLUB_CONSTANTS_H

/**
 * @namespace SportsClubConstants
 * @brief Named constants preventing magic numbers across the sports club domain.
 */
namespace SportsClubConstants {
    constexpr int MIN_MEMBER_AGE = 14;               /**< Minimum allowed age for club membership. */
    constexpr int MAX_MEMBER_AGE = 100;              /**< Maximum allowed age for club membership. */
    constexpr int ADULT_AGE = 18;                    /**< Legal adult age threshold. */
    constexpr int SENIOR_COACH_YEARS = 5;            /**< Minimum years of experience for senior coaches. */
    constexpr double BASE_MONTHLY_FEE = 50.0;        /**< Standard monthly membership fee in USD. */
    constexpr double PREMIUM_MULTIPLIER = 1.5;       /**< Price multiplier for premium plans. */
    constexpr double SENIOR_BONUS_MULTIPLIER = 1.25; /**< Bonus multiplier for senior trainers. */
    constexpr double SESSION_BONUS_RATE = 5.0;       /**< Base bonus per completed session in USD. */
    constexpr int MAX_FREEZE_DAYS = 30;              /**< Maximum membership freeze duration in days. */
    constexpr double DEFAULT_TAX_RATE = 0.20;        /**< Default VAT tax rate (20%). */
    constexpr double MAX_DISCOUNT_PERCENT = 50.0;    /**< Maximum allowed discount percentage. */
    constexpr int MAX_GROUP_CLASS_CAPACITY = 25;     /**< Default maximum participants in a group class. */
    constexpr int MAX_ZONE_CAPACITY = 60;            /**< Default maximum occupancy in a training zone. */
    constexpr int DEFAULT_SESSION_MINUTES = 60;      /**< Standard workout session duration in minutes. */
    constexpr double BMI_OVERWEIGHT_THRESHOLD = 25.0;/**< Body Mass Index overweight threshold. */
    constexpr double BMI_UNDERWEIGHT_THRESHOLD = 18.5;/**< Body Mass Index underweight threshold. */
    constexpr int POINTS_PER_VISIT = 10;             /**< Loyalty points awarded per club check-in. */
    constexpr double LOYALTY_POINT_VALUE = 0.5;      /**< Monetary value of one loyalty point in USD. */
    constexpr double MIN_CLEANLINESS_SCORE = 7.0;    /**< Minimum acceptable hygiene score (0-10). */
    constexpr double DEFAULT_HYGIENE_SCORE = 9.5;    /**< Default hygiene rating after cleaning. */
    constexpr double BASE_HOURLY_TRAINER_RATE = 25.0;/**< Standard trainer hourly rate in USD. */
    constexpr double BASE_STAFF_SALARY = 1200.0;     /**< Base monthly salary for staff in USD. */
    constexpr double PROTEIN_GAIN_FACTOR = 2.0;      /**< Grams of protein per kg for muscle gain. */
    constexpr double PROTEIN_MAINTAIN_FACTOR = 1.4;  /**< Grams of protein per kg for maintenance. */
}

#endif
