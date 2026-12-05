/**
 * @file HealthCompetitions.h
 * @brief Health tracking, medical clearance, and tournament classes (8 classes).
 */
#ifndef HEALTH_COMPETITIONS_H
#define HEALTH_COMPETITIONS_H

#include <string>
#include <vector>

class ClubMember;
class BoxingRing;

/** @class HealthProfile @brief Stores medical clearance and biometric status of a member. */
class HealthProfile {
private:
    int profileId;            /**< Health profile identifier. */
    int memberId;             /**< Associated ClubMember ID. */
    bool medicallyCleared;    /**< Active medical clearance flag. */
    double restingHeartRate;  /**< Resting heart rate in bpm. */

public:
    /** @brief Constructs a HealthProfile. @param profileId ID. @param memberId Member ID. @param restingHeartRate BPM. */
    HealthProfile(int profileId, int memberId, double restingHeartRate);
    /** @brief Gets member ID. @return Member integer ID. */
    int getMemberId() const { return memberId; }
    /** @brief Checks medical clearance status. @return True if cleared. */
    bool isCleared() const { return medicallyCleared; }
    /** @brief Approves medical clearance for high-intensity activities. */
    void approveClearance();
    /** @brief Revokes medical clearance following a severe injury or condition. */
    void revokeClearance();
    /** @brief Verifies clearance and throws if not cleared. */
    void verifyClearanceOrThrow() const;
};

/** @class BodyMeasurement @brief Records anthropometric measurements and BMI calculations. */
class BodyMeasurement {
private:
    int measurementId;        /**< Measurement record ID. */
    int memberId;             /**< Measured ClubMember ID. */
    double weightKg;          /**< Body weight in kilograms. */
    double heightMeters;      /**< Standing height in meters. */

public:
    /** @brief Constructs a BodyMeasurement. @param measurementId ID. @param memberId Member ID. @param weightKg Weight. @param heightMeters Height. */
    BodyMeasurement(int measurementId, int memberId, double weightKg, double heightMeters);
    /** @brief Computes Body Mass Index (BMI). @return Calculated BMI value. */
    double calculateBMI() const;
    /** @brief Classifies body weight category based on BMI thresholds. @return Category label. */
    std::string classifyBMICategory() const;
};

/** @class InjuryReport @brief Medical incident record documenting a member injury. */
class InjuryReport {
private:
    int reportId;             /**< Incident report ID. */
    int memberId;             /**< Injured ClubMember ID. */
    std::string description;  /**< Clinical diagnosis notes. */
    bool severeInjury;        /**< Severity indicator requiring clearance suspension. */

public:
    /** @brief Constructs an InjuryReport. @param reportId ID. @param memberId Member ID. @param description Notes. @param severeInjury Severe flag. */
    InjuryReport(int reportId, int memberId, const std::string& description, bool severeInjury);
    /** @brief Checks if injury is severe. @return True if severe. */
    bool isSevere() const { return severeInjury; }
    /** @brief Downgrades injury severity after rehabilitation recovery. */
    void markRecovered();
};

/** @class FirstAidLog @brief Emergency first-aid intervention record at the club. */
class FirstAidLog {
private:
    int logId;                /**< First-aid log identifier. */
    int memberId;             /**< Treated ClubMember ID. */
    std::string treatmentApplied; /**< Emergency treatment description. */

public:
    /** @brief Constructs a FirstAidLog. @param logId ID. @param memberId Member ID. @param treatmentApplied Treatment. */
    FirstAidLog(int logId, int memberId, const std::string& treatmentApplied);
    /** @brief Appends follow-up care instructions to the log. @param note Follow-up text. */
    void appendFollowUpNote(const std::string& note);
    /** @brief Checks if treatment record is complete. @return True if non-empty. */
    bool isCompleteRecord() const;
};/** @class DopingTest @brief Anti-doping laboratory sample record for competing athletes. */
class DopingTest {
private:
    int testId;               /**< Test identifier. */
    int athleteId;            /**< Tested ClubMember ID. */
    bool sampleNegative;      /**< Clean sample indicator. */
    bool verifiedByDoctor;    /**< Physician sign-off flag. */

public:
    /** @brief Constructs a DopingTest. @param testId ID. @param athleteId Athlete ID. @param sampleNegative Clean flag. */
    DopingTest(int testId, int athleteId, bool sampleNegative);
    /** @brief Certifies the doping test result. */
    void certifyResult();
    /** @brief Checks if athlete passes anti-doping eligibility. @return True if clean and verified. */
    bool isEligibleToCompete() const;
};

/** @class MatchResult @brief Records the outcome and score of a tournament bout. */
class MatchResult {
private:
    int matchId;              /**< Match identifier. */
    int winnerId;             /**< Winning ClubMember ID. */
    int loserId;              /**< Losing ClubMember ID. */
    int roundsPlayed;         /**< Number of rounds completed. */

public:
    /** @brief Constructs a MatchResult. @param matchId ID. @param winnerId Winner ID. @param loserId Loser ID. @param roundsPlayed Rounds. */
    MatchResult(int matchId, int winnerId, int loserId, int roundsPlayed);
    /** @brief Logs match rounds on the hosting BoxingRing. @param ring BoxingRing reference. */
    void recordOnRing(BoxingRing& ring) const;
    /** @brief Gets winner ID. @return Winner integer ID. */
    int getWinnerId() const { return winnerId; }
};

/** @class TournamentBracket @brief Manages progression and match results within a competition. */
class TournamentBracket {
private:
    int bracketId;            /**< Bracket identifier. */
    int maxSlots;             /**< Maximum tournament slots. */
    std::vector<MatchResult> matches; /**< Recorded match outcomes. */

public:
    /** @brief Constructs a TournamentBracket. @param bracketId ID. @param maxSlots Slots. */
    TournamentBracket(int bracketId, int maxSlots);
    /** @brief Records a completed match result into the bracket. @param result MatchResult instance. */
    void addMatchResult(const MatchResult& result);
    /** @brief Counts total matches played so far. @return Match count. */
    int getCompletedMatchesCount() const;
    /** @brief Resets all bracket results. */
    void resetBracket();
};

/** @class Competition @brief Internal sports club tournament or championship event. */
class Competition {
private:
    int competitionId;        /**< Competition identifier. */
    std::string eventName;    /**< Tournament title. */
    int maxParticipants;      /**< Maximum registered athletes. */
    int registeredCount;      /**< Current registered athlete count. */

public:
    /** @brief Constructs a Competition. @param competitionId ID. @param eventName Title. @param maxParticipants Capacity. */
    Competition(int competitionId, const std::string& eventName, int maxParticipants);
    /** @brief Registers a medically cleared and doping-compliant athlete. @param member ClubMember. @param profile HealthProfile. @param doping DopingTest. */
    void registerAthlete(const ClubMember& member, const HealthProfile& profile, const DopingTest& doping);
    /** @brief Computes remaining athlete slots. @return Available spots. */
    int getRemainingSlots() const;
    /** @brief Checks if tournament roster is full. @return True if full. */
    bool isFull() const;
};

#endif
