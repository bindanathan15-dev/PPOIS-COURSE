/**
 * @file TrainingSchedule.h
 * @brief Workout sessions, plans, schedules, and booking classes (10 classes).
 */
#ifndef TRAINING_SCHEDULE_H
#define TRAINING_SCHEDULE_H

#include <string>
#include <vector>

class ClubMember;
class Trainer;
class TrainingZone;
class LoyaltyAccount;

/** @class Exercise @brief Represents a single physical exercise within a workout routine. */
class Exercise {
private:
    int exerciseId;           /**< Unique exercise identifier. */
    std::string name;         /**< Exercise name (e.g., Barbell Squat). */
    int setsCount;            /**< Number of sets. */
    int repsPerSet;           /**< Repetitions per set. */

public:
    /** @brief Constructs an Exercise. @param exerciseId ID. @param name Name. @param setsCount Sets. @param repsPerSet Reps. */
    Exercise(int exerciseId, const std::string& name, int setsCount, int repsPerSet);
    /** @brief Computes total repetitions across all sets. @return Total reps. */
    int calculateTotalReps() const;
    /** @brief Adjusts training volume by updating sets and reps. @param newSets Sets. @param newReps Reps. */
    void updateVolume(int newSets, int newReps);
};

/** @class WorkoutPlan @brief Structured training program authored by a trainer. */
class WorkoutPlan {
private:
    int planId;               /**< Plan identifier. */
    std::string authorName;   /**< Authoring trainer name. */
    std::string fitnessGoal;  /**< Primary objective (Strength, Weight Loss). */
    std::vector<Exercise> exercises; /**< List of exercises in the routine. */

public:
    /** @brief Constructs a WorkoutPlan. @param planId ID. @param authorName Author. @param fitnessGoal Goal. */
    WorkoutPlan(int planId, const std::string& authorName, const std::string& fitnessGoal);
    /** @brief Adds an exercise to the workout routine. @param exercise Exercise instance. */
    void addExercise(const Exercise& exercise);
    /** @brief Counts total exercises in the plan. @return Exercise count. */
    int getExerciseCount() const;
    /** @brief Computes total workout repetitions across all exercises. @return Total reps. */
    int calculatePlanTotalReps() const;
};

/** @class NutritionPlan @brief Customized daily dietary and calorie plan for a member. */
class NutritionPlan {
private:
    int planId;               /**< Nutrition plan ID. */
    int memberId;             /**< Target ClubMember ID. */
    int dailyCalorieTarget;   /**< Recommended daily caloric intake (kcal). */
    std::string macroRatio;   /**< Macronutrient distribution label. */

public:
    /** @brief Constructs a NutritionPlan. @param planId ID. @param memberId Member ID. @param dailyCalorieTarget Kcal. @param macroRatio Macros. */
    NutritionPlan(int planId, int memberId, int dailyCalorieTarget, const std::string& macroRatio);
    /** @brief Adjusts daily calorie target safely. @param deltaKcal Calorie adjustment. */
    void adjustCalories(int deltaKcal);
    /** @brief Checks if plan is a caloric deficit diet. @return True if < 2000 kcal. */
    bool isWeightLossPlan() const;
};

/** @class WorkoutSession @brief Base class for scheduled training sessions in the club. */
class WorkoutSession {
protected:
    int sessionId;            /**< Session identifier. */
    std::string title;        /**< Session title. */
    int durationMinutes;      /**< Duration in minutes. */
    bool completed;           /**< Completion status flag. */

public:
    /** @brief Constructs a WorkoutSession. @param sessionId ID. @param title Title. @param durationMinutes Minutes. */
    WorkoutSession(int sessionId, const std::string& title, int durationMinutes);
    /** @brief Virtual destructor. */
    virtual ~WorkoutSession() = default;
    /** @brief Marks the session as completed. */
    void completeSession();
    /** @brief Estimates calories burned based on duration. @return Estimated kcal. */
    double estimateSessionCalories() const;
    /** @brief Checks if session is completed. @return True if completed. */
    bool isCompleted() const { return completed; }
};/** @class GroupClass @brief Scheduled group workout class with participant capacity limits. */
class GroupClass : public WorkoutSession {
private:
    int maxParticipants;      /**< Maximum class participant limit. */
    int enrolledCount;        /**< Current enrolled participants. */
    std::string difficultyLevel; /**< Intensity level (Beginner, Intermediate, Advanced). */

public:
    /** @brief Constructs a GroupClass. @param sessionId ID. @param title Title. @param durationMinutes Minutes. @param maxParticipants Capacity. @param difficultyLevel Level. */
    GroupClass(int sessionId, const std::string& title, int durationMinutes, int maxParticipants, const std::string& difficultyLevel);
    /** @brief Enrolls an active member into the group class if spots remain. @param member ClubMember reference. */
    void enrollMember(const ClubMember& member);
    /** @brief Cancels one enrollment slot. */
    void removeParticipant();
    /** @brief Computes remaining available spots. @return Available seats. */
    int getAvailableSpots() const;
};

/** @class PersonalSession @brief One-on-one coaching session between a PersonalTrainer and a ClubMember. */
class PersonalSession : public WorkoutSession {
private:
    int memberId;             /**< Client ClubMember ID. */
    int trainerId;            /**< Assigned PersonalTrainer ID. */
    double sessionPrice;      /**< Calculated price in USD. */

public:
    /** @brief Constructs a PersonalSession. @param sessionId ID. @param title Title. @param durationMinutes Minutes. @param memberId Member ID. @param trainer Trainer reference. */
    PersonalSession(int sessionId, const std::string& title, int durationMinutes, int memberId, const Trainer& trainer);
    /** @brief Charges the member wallet for this session. @param member ClubMember reference. */
    void settleSessionPayment(ClubMember& member);
    /** @brief Gets session fee. @return Price in USD. */
    double getSessionPrice() const { return sessionPrice; }
};

/** @class TimeSlot @brief Represents a discrete time window in a daily schedule. */
class TimeSlot {
private:
    int slotId;               /**< Time slot identifier. */
    int startHour;            /**< Start hour (0-23). */
    int endHour;              /**< End hour (1-24). */

public:
    /** @brief Constructs a TimeSlot. @param slotId ID. @param startHour Start hour. @param endHour End hour. */
    TimeSlot(int slotId, int startHour, int endHour);
    /** @brief Checks if this time slot overlaps with another slot. @param other Another TimeSlot. @return True if overlapping. */
    bool overlapsWith(const TimeSlot& other) const;
    /** @brief Computes slot duration in hours. @return Duration in hours. */
    int getDurationHours() const;
};

/** @class Schedule @brief Manages non-overlapping time slots for a trainer or facility. */
class Schedule {
private:
    int scheduleId;           /**< Schedule identifier. */
    int ownerId;              /**< Associated trainer or zone ID. */
    std::vector<TimeSlot> bookedSlots; /**< Collection of reserved time slots. */

public:
    /** @brief Constructs a Schedule. @param scheduleId ID. @param ownerId Owner ID. */
    Schedule(int scheduleId, int ownerId);
    /** @brief Adds a time slot after verifying no schedule conflict exists. @param slot TimeSlot to reserve. */
    void addTimeSlot(const TimeSlot& slot);
    /** @brief Checks if a candidate time slot is free. @param candidate TimeSlot to test. @return True if free. */
    bool isSlotAvailable(const TimeSlot& candidate) const;
    /** @brief Clears all scheduled slots for a new week. */
    void clearSchedule();
};

/** @class Booking @brief Reservation record linking a ClubMember to a GroupClass. */
class Booking {
private:
    int bookingId;            /**< Unique booking reference. */
    int memberId;             /**< Reserving ClubMember ID. */
    int classId;              /**< Target GroupClass ID. */
    bool confirmed;           /**< Confirmation status flag. */public:
    /** @brief Constructs a Booking. @param bookingId ID. @param memberId Member ID. @param classId Class ID. */
    Booking(int bookingId, int memberId, int classId);
    /** @brief Confirms the booking reservation. */
    void confirm();
    /** @brief Cancels the booking and releases the seat in GroupClass. @param groupClass GroupClass reference. */
    void cancel(GroupClass& groupClass);
    /** @brief Checks confirmation status. @return True if confirmed. */
    bool isConfirmed() const { return confirmed; }
};

/** @class AttendanceRecord @brief Logs member participation in a completed workout session. */
class AttendanceRecord {
private:
    int recordId;             /**< Attendance log ID. */
    int memberId;             /**< Attending ClubMember ID. */
    int sessionId;            /**< Attended WorkoutSession ID. */

public:
    /** @brief Constructs an AttendanceRecord. @param recordId ID. @param memberId Member ID. @param sessionId Session ID. */
    AttendanceRecord(int recordId, int memberId, int sessionId);
    /** @brief Validates attendance and awards loyalty points to member. @param loyalty LoyaltyAccount reference. */
    void rewardAttendance(LoyaltyAccount& loyalty) const;
    /** @brief Gets attended session ID. @return Session integer ID. */
    int getSessionId() const { return sessionId; }
};

#endif
