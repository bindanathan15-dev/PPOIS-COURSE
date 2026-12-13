/**
 * @file SportsClubException.h
 * @brief Custom exception hierarchy for the Sports Club domain (13 exception classes).
 */
#ifndef SPORTS_CLUB_EXCEPTION_H
#define SPORTS_CLUB_EXCEPTION_H

#include <stdexcept>
#include <string>

/**
 * @class SportsClubException
 * @brief Base exception class for all sports club domain errors.
 */
class SportsClubException : public std::runtime_error {
public:
    /**
     * @brief Constructs a base sports club exception.
     * @param message Detailed description of the error.
     */
    explicit SportsClubException(const std::string& message)
        : std::runtime_error(message) {}
};/**
 * @class MemberNotFoundException
 * @brief Thrown when a requested member identifier cannot be found.
 */
class MemberNotFoundException : public SportsClubException {
public:
    /** @brief Constructs exception with error message. @param message Error details. */
    explicit MemberNotFoundException(const std::string& message)
        : SportsClubException(message) {}
};

/**
 * @class ExpiredSubscriptionException
 * @brief Thrown when an operation requires an active, non-expired subscription.
 */
class ExpiredSubscriptionException : public SportsClubException {
public:
    /** @brief Constructs exception with error message. @param message Error details. */
    explicit ExpiredSubscriptionException(const std::string& message)
        : SportsClubException(message) {}
};

/**
 * @class FrozenSubscriptionException
 * @brief Thrown when a member attempts access while their subscription is frozen.
 */
class FrozenSubscriptionException : public SportsClubException {
public:
    /** @brief Constructs exception with error message. @param message Error details. */
    explicit FrozenSubscriptionException(const std::string& message)
        : SportsClubException(message) {}
};

/**
 * @class InsufficientFundsException
 * @brief Thrown when a wallet, card, or club budget has insufficient funds.
 */
class InsufficientFundsException : public SportsClubException {
public:
    /** @brief Constructs exception with error message. @param message Error details. */
    explicit InsufficientFundsException(const std::string& message)
        : SportsClubException(message) {}
};

/**
 * @class InvalidPromoCodeException
 * @brief Thrown when an invalid, expired, or inactive promo code is applied.
 */
class InvalidPromoCodeException : public SportsClubException {
public:
    /** @brief Constructs exception with error message. @param message Error details. */
    explicit InvalidPromoCodeException(const std::string& message)
        : SportsClubException(message) {}
};

/**
 * @class ScheduleConflictException
 * @brief Thrown when two sessions overlap in time for the same trainer or facility.
 */
class ScheduleConflictException : public SportsClubException {
public:
    /** @brief Constructs exception with error message. @param message Error details. */
    explicit ScheduleConflictException(const std::string& message)
        : SportsClubException(message) {}
};

/**
 * @class CapacityExceededException
 * @brief Thrown when a group class, training zone, or competition is full.
 */
class CapacityExceededException : public SportsClubException {
public:
    /** @brief Constructs exception with error message. @param message Error details. */
    explicit CapacityExceededException(const std::string& message)
        : SportsClubException(message) {}
};

/**
 * @class TrainerUnavailableException
 * @brief Thrown when a trainer is off-duty or has reached maximum client capacity.
 */
class TrainerUnavailableException : public SportsClubException {
public:
    /** @brief Constructs exception with error message. @param message Error details. */
    explicit TrainerUnavailableException(const std::string& message)
        : SportsClubException(message) {}
};

/**
 * @class EquipmentOutOfOrderException
 * @brief Thrown when attempting to use equipment marked as broken or under repair.
 */
class EquipmentOutOfOrderException : public SportsClubException {
public:
    /** @brief Constructs exception with error message. @param message Error details. */
    explicit EquipmentOutOfOrderException(const std::string& message)
        : SportsClubException(message) {}
};

/**
 * @class LockerUnavailableException
 * @brief Thrown when a requested locker is already occupied or unavailable.
 */
class LockerUnavailableException : public SportsClubException {
public:
    /** @brief Constructs exception with error message. @param message Error details. */
    explicit LockerUnavailableException(const std::string& message)
        : SportsClubException(message) {}
};/**
 * @class MedicalClearanceRequiredException
 * @brief Thrown when a member lacks valid medical clearance for high-intensity events.
 */
class MedicalClearanceRequiredException : public SportsClubException {
public:
    /** @brief Constructs exception with error message. @param message Error details. */
    explicit MedicalClearanceRequiredException(const std::string& message)
        : SportsClubException(message) {}
};

/**
 * @class UnauthorizedAccessException
 * @brief Thrown when an invalid or blocked access card is presented at the turnstile.
 */
class UnauthorizedAccessException : public SportsClubException {
public:
    /** @brief Constructs exception with error message. @param message Error details. */
    explicit UnauthorizedAccessException(const std::string& message)
        : SportsClubException(message) {}
};

#endif
