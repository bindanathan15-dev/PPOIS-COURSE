/**
 * @file TrainingSchedule.cpp
 * @brief Implementation of workout sessions, plans, schedules, and booking classes.
 */
#include "training/TrainingSchedule.h"
#include "core/Constants.h"
#include "core/CorePeople.h"
#include "exceptions/SportsClubException.h"
#include "services/ServicesAnalytics.h"

Exercise::Exercise(int exerciseId, const std::string& name, int setsCount, int repsPerSet)
    : exerciseId(exerciseId), name(name), setsCount(setsCount), repsPerSet(repsPerSet) {}

int Exercise::calculateTotalReps() const {
    return setsCount * repsPerSet;
}

void Exercise::updateVolume(int newSets, int newReps) {
    if (newSets <= 0 || newReps <= 0) {
        throw SportsClubException("Exercise sets and reps must be positive.");
    }
    setsCount = newSets;
    repsPerSet = newReps;
}

WorkoutPlan::WorkoutPlan(int planId, const std::string& authorName, const std::string& fitnessGoal)
    : planId(planId), authorName(authorName), fitnessGoal(fitnessGoal) {}

void WorkoutPlan::addExercise(const Exercise& exercise) {
    exercises.push_back(exercise);
}

int WorkoutPlan::getExerciseCount() const {
    return static_cast<int>(exercises.size());
}

int WorkoutPlan::calculatePlanTotalReps() const {
    int total = 0;
    for (const auto& exercise : exercises) {
        total += exercise.calculateTotalReps();
    }
    return total;
}

NutritionPlan::NutritionPlan(int planId, int memberId, int dailyCalorieTarget, const std::string& macroRatio)
    : planId(planId), memberId(memberId), dailyCalorieTarget(dailyCalorieTarget), macroRatio(macroRatio) {}

void NutritionPlan::adjustCalories(int deltaKcal) {
    constexpr int MIN_SAFE_CALORIES = 1200;
    if (dailyCalorieTarget + deltaKcal < MIN_SAFE_CALORIES) {
        throw SportsClubException("Caloric target cannot drop below safe threshold.");
    }
    dailyCalorieTarget += deltaKcal;
}

bool NutritionPlan::isWeightLossPlan() const {
    constexpr int DEFICIT_THRESHOLD = 2000;
    return dailyCalorieTarget < DEFICIT_THRESHOLD;
}

WorkoutSession::WorkoutSession(int sessionId, const std::string& title, int durationMinutes)
    : sessionId(sessionId), title(title), durationMinutes(durationMinutes), completed(false) {}

void WorkoutSession::completeSession() {
    completed = true;
}

double WorkoutSession::estimateSessionCalories() const {
    constexpr double KCAL_PER_MINUTE = 8.5;
    return static_cast<double>(durationMinutes) * KCAL_PER_MINUTE;
}

GroupClass::GroupClass(int sessionId, const std::string& title, int durationMinutes,
                       int maxParticipants, const std::string& difficultyLevel)
    : WorkoutSession(sessionId, title, durationMinutes),
      maxParticipants(maxParticipants),
      enrolledCount(0),
      difficultyLevel(difficultyLevel) {}

void GroupClass::enrollMember(const ClubMember& member) {
    if (!member.isActive()) {
        throw ExpiredSubscriptionException("Member must have an active subscription to join group class.");
    }
    if (enrolledCount >= maxParticipants) {
        throw CapacityExceededException("Group class is full: " + title);
    }
    enrolledCount++;
}

void GroupClass::removeParticipant() {
    if (enrolledCount > 0) {
        enrolledCount--;
    }
}

int GroupClass::getAvailableSpots() const {
    return maxParticipants - enrolledCount;
}

PersonalSession::PersonalSession(int sessionId, const std::string& title, int durationMinutes,
                                 int memberId, const Trainer& trainer)
    : WorkoutSession(sessionId, title, durationMinutes),
      memberId(memberId),
      trainerId(trainer.getId()),
      sessionPrice(trainer.calculateSessionFee(durationMinutes)) {}

void PersonalSession::settleSessionPayment(ClubMember& member) {
    member.deductFromWallet(sessionPrice);
}

TimeSlot::TimeSlot(int slotId, int startHour, int endHour)
    : slotId(slotId), startHour(startHour), endHour(endHour) {
    if (startHour < 0  endHour > 24  startHour >= endHour) {
        throw ScheduleConflictException("Invalid time slot interval.");
    }
}bool TimeSlot::overlapsWith(const TimeSlot& other) const {
    return startHour < other.endHour && other.startHour < endHour;
}

int TimeSlot::getDurationHours() const {
    return endHour - startHour;
}

Schedule::Schedule(int scheduleId, int ownerId)
    : scheduleId(scheduleId), ownerId(ownerId) {}

void Schedule::addTimeSlot(const TimeSlot& slot) {
    if (!isSlotAvailable(slot)) {
        throw ScheduleConflictException("Time slot conflicts with an existing schedule entry.");
    }
    bookedSlots.push_back(slot);
}

bool Schedule::isSlotAvailable(const TimeSlot& candidate) const {
    for (const auto& existing : bookedSlots) {
        if (existing.overlapsWith(candidate)) {
            return false;
        }
    }
    return true;
}

void Schedule::clearSchedule() {
    bookedSlots.clear();
}

Booking::Booking(int bookingId, int memberId, int classId)
    : bookingId(bookingId), memberId(memberId), classId(classId), confirmed(false) {}

void Booking::confirm() {
    confirmed = true;
}

void Booking::cancel(GroupClass& groupClass) {
    if (confirmed) {
        groupClass.removeParticipant();
        confirmed = false;
    }
}

AttendanceRecord::AttendanceRecord(int recordId, int memberId, int sessionId)
    : recordId(recordId), memberId(memberId), sessionId(sessionId) {}

void AttendanceRecord::rewardAttendance(LoyaltyAccount& loyalty) const {
    loyalty.earnPoints(SportsClubConstants::POINTS_PER_VISIT);
}


