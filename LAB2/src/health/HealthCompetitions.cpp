/**
 * @file HealthCompetitions.cpp
 * @brief Implementation of health tracking, medical clearance, and tournament classes.
 */
#include "health/HealthCompetitions.h"
#include "core/Constants.h"
#include "core/CorePeople.h"
#include "exceptions/SportsClubException.h"
#include "facilities/FacilitiesEquipment.h"

HealthProfile::HealthProfile(int profileId, int memberId, double restingHeartRate)
    : profileId(profileId), memberId(memberId), medicallyCleared(false), restingHeartRate(restingHeartRate) {}

void HealthProfile::approveClearance() {
    medicallyCleared = true;
}

void HealthProfile::revokeClearance() {
    medicallyCleared = false;
}

void HealthProfile::verifyClearanceOrThrow() const {
    if (!medicallyCleared) {
        throw MedicalClearanceRequiredException("Valid medical clearance is required for this activity.");
    }
}

BodyMeasurement::BodyMeasurement(int measurementId, int memberId, double weightKg, double heightMeters)
    : measurementId(measurementId), memberId(memberId), weightKg(weightKg), heightMeters(heightMeters) {
    if (weightKg <= 0.0 || heightMeters <= 0.0) {
        throw SportsClubException("Body weight and height must be positive.");
    }
}

double BodyMeasurement::calculateBMI() const {
    return weightKg / (heightMeters * heightMeters);
}

std::string BodyMeasurement::classifyBMICategory() const {
    double bmi = calculateBMI();
    if (bmi < SportsClubConstants::BMI_UNDERWEIGHT_THRESHOLD) {
        return "Underweight";
    }
    if (bmi > SportsClubConstants::BMI_OVERWEIGHT_THRESHOLD) {
        return "Overweight";
    }
    return "Normal";
}

InjuryReport::InjuryReport(int reportId, int memberId, const std::string& description, bool severeInjury)
    : reportId(reportId), memberId(memberId), description(description), severeInjury(severeInjury) {}

void InjuryReport::markRecovered() {
    severeInjury = false;
}

FirstAidLog::FirstAidLog(int logId, int memberId, const std::string& treatmentApplied)
    : logId(logId), memberId(memberId), treatmentApplied(treatmentApplied) {}

void FirstAidLog::appendFollowUpNote(const std::string& note) {
    if (!note.empty()) {
        treatmentApplied += " | Follow-up: " + note;
    }
}

bool FirstAidLog::isCompleteRecord() const {
    return !treatmentApplied.empty();
}

DopingTest::DopingTest(int testId, int athleteId, bool sampleNegative)
    : testId(testId), athleteId(athleteId), sampleNegative(sampleNegative), verifiedByDoctor(false) {}

void DopingTest::certifyResult() {
    verifiedByDoctor = true;
}

bool DopingTest::isEligibleToCompete() const {
    return sampleNegative && verifiedByDoctor;
}

MatchResult::MatchResult(int matchId, int winnerId, int loserId, int roundsPlayed)
    : matchId(matchId), winnerId(winnerId), loserId(loserId), roundsPlayed(roundsPlayed) {}

void MatchResult::recordOnRing(BoxingRing& ring) const {
    if (!ring.canHostOfficialMatch()) {
        throw SportsClubException("Boxing ring is not certified for official competition matches.");
    }
    ring.recordRounds(roundsPlayed);
}

TournamentBracket::TournamentBracket(int bracketId, int maxSlots)
    : bracketId(bracketId), maxSlots(maxSlots) {}

void TournamentBracket::addMatchResult(const MatchResult& result) {
    if (static_cast<int>(matches.size()) >= maxSlots) {
        throw CapacityExceededException("Tournament bracket match capacity reached.");
    }
    matches.push_back(result);
}

int TournamentBracket::getCompletedMatchesCount() const {
    return static_cast<int>(matches.size());
}

void TournamentBracket::resetBracket() {
    matches.clear();
}

Competition::Competition(int competitionId, const std::string& eventName, int maxParticipants)
    : competitionId(competitionId), eventName(eventName), maxParticipants(maxParticipants), registeredCount(0) {}void Competition::registerAthlete(const ClubMember& member, const HealthProfile& profile, const DopingTest& doping) {
    if (!member.isActive()) {
        throw ExpiredSubscriptionException("Athlete must have an active membership.");
    }
    profile.verifyClearanceOrThrow();
    if (!doping.isEligibleToCompete()) {
        throw UnauthorizedAccessException("Athlete failed or lacks certified anti-doping test.");
    }
    if (registeredCount >= maxParticipants) {
        throw CapacityExceededException("Competition roster is full: " + eventName);
    }
    registeredCount++;
}

int Competition::getRemainingSlots() const {
    return maxParticipants - registeredCount;
}

bool Competition::isFull() const {
    return registeredCount >= maxParticipants;
}
