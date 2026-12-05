/**
 * @file CorePeople.h
 * @brief Core person and staff classes for the Sports Club domain (10 classes).
 */
#ifndef CORE_PEOPLE_H
#define CORE_PEOPLE_H

#include <string>

class LoyaltyAccount;
class Booking;
class WorkoutPlan;
class ClubBudget;
class Locker;
class HealthProfile;
class InjuryReport;
class NutritionPlan;
class TrainingZone;

/** @class Person @brief Base class for any individual in the sports club. */
class Person {
protected:
    int id;               /**< Unique person identifier. */
    std::string fullName; /**< Full name of the individual. */
    int age;              /**< Age in years. */
    std::string phone;    /**< Contact telephone number. */

public:
    /** @brief Constructs a Person. @param id ID. @param fullName Name. @param age Age. @param phone Phone. */
    Person(int id, const std::string& fullName, int age, const std::string& phone);
    /** @brief Virtual destructor. */
    virtual ~Person() = default;
    /** @brief Gets ID. @return Integer ID. */
    int getId() const { return id; }
    /** @brief Gets full name. @return Full name string. */
    std::string getFullName() const { return fullName; }
    /** @brief Checks legal adulthood. @return True if adult. */
    bool isAdult() const;
    /** @brief Updates phone number. @param newPhone New telephone string. */
    void updateContactPhone(const std::string& newPhone);
};

/** @class ClubMember @brief Registered sports club member. */
class ClubMember : public Person {
private:
    std::string membershipLevel; /**< Membership tier (Standard, VIP). */
    bool activeStatus;           /**< Active membership flag. */
    double walletBalance;        /**< Internal wallet balance in USD. */
    int visitsCount;             /**< Total club visits recorded. */

public:
    /** @brief Constructs a ClubMember. @param id ID. @param fullName Name. @param age Age. @param phone Phone. @param membershipLevel Tier. @param initialBalance Initial funds. */
    ClubMember(int id, const std::string& fullName, int age, const std::string& phone,
               const std::string& membershipLevel, double initialBalance);
    /** @brief Gets membership tier. @return Tier name. */
    std::string getMembershipLevel() const { return membershipLevel; }
    /** @brief Checks active status. @return True if active. */
    bool isActive() const { return activeStatus; }
    /** @brief Gets wallet balance. @return Balance in USD. */
    double getWalletBalance() const { return walletBalance; }
    /** @brief Adds funds to wallet. @param amount Deposit amount. */
    void topUpWallet(double amount);
    /** @brief Deducts funds from wallet. @param amount Charge amount. */
    void deductFromWallet(double amount);
    /** @brief Records a visit and awards points. @param loyalty Pointer to LoyaltyAccount. */
    void recordClubVisit(LoyaltyAccount* loyalty);
    /** @brief Upgrades membership tier. @param newLevel New tier name. */
    void upgradeMembershipLevel(const std::string& newLevel);
};

/** @class Trainer @brief Base class for coaching staff. */
class Trainer : public Person {
protected:
    std::string specialization; /**< Athletic specialization. */
    int experienceYears;        /**< Years of coaching experience. */
    double hourlyRate;          /**< Hourly rate in USD. */
    bool available;             /**< Duty availability status. */

public:
    /** @brief Constructs a Trainer. @param id ID. @param fullName Name. @param age Age. @param phone Phone. @param specialization Discipline. @param experienceYears Years. @param hourlyRate Rate. */
    Trainer(int id, const std::string& fullName, int age, const std::string& phone,
            const std::string& specialization, int experienceYears, double hourlyRate);
    /** @brief Checks availability. @return True if available. */bool isAvailable() const { return available; }
    /** @brief Computes fee for session duration. @param durationMinutes Minutes. @return Fee in USD. */
    double calculateSessionFee(int durationMinutes) const;
    /** @brief Updates availability status. @param status Availability flag. */
    void setDutyAvailability(bool status);
    /** @brief Checks senior coach status. @return True if senior. */
    bool isSeniorCoach() const;
};

/** @class PersonalTrainer @brief Coach for one-on-one sessions and custom plans. */
class PersonalTrainer : public Trainer {
private:
    int activeClientsCount;         /**< Current assigned clients. */
    int maxClientsLimit;            /**< Maximum client capacity. */
    double clientSatisfactionScore; /**< Client rating score. */

public:
    /** @brief Constructs a PersonalTrainer. @param id ID. @param fullName Name. @param age Age. @param phone Phone. @param specialization Discipline. @param experienceYears Years. @param hourlyRate Rate. @param maxClientsLimit Max clients. */
    PersonalTrainer(int id, const std::string& fullName, int age, const std::string& phone,
                    const std::string& specialization, int experienceYears, double hourlyRate, int maxClientsLimit);
    /** @brief Assigns a member to this trainer. @param member ClubMember reference. */
    void assignNewClient(const ClubMember& member);
    /** @brief Frees one client slot. */
    void releaseClient();
    /** @brief Creates a custom workout plan. @param planId Plan ID. @param goal Fitness goal. @return WorkoutPlan object. */
    WorkoutPlan createCustomPlan(int planId, const std::string& goal) const;
};

/** @class GroupCoach @brief Instructor leading group fitness classes. */
class GroupCoach : public Trainer {
private:
    std::string groupDiscipline; /**< Group discipline (Yoga, CrossFit). */
    int maxGroupSize;            /**< Maximum class size. */
    int classesLedThisMonth;     /**< Monthly classes taught. */

public:
    /** @brief Constructs a GroupCoach. @param id ID. @param fullName Name. @param age Age. @param phone Phone. @param groupDiscipline Discipline. @param maxGroupSize Max size. */
    GroupCoach(int id, const std::string& fullName, int age, const std::string& phone,
               const std::string& groupDiscipline, int maxGroupSize);
    /** @brief Verifies zone capacity for group. @param zone Target TrainingZone. @return True if fits. */
    bool canLeadZone(const TrainingZone& zone) const;
    /** @brief Increments monthly completed classes. */
    void logCompletedGroupClass();
};

/** @class Manager @brief Club manager handling expenses and bonuses. */
class Manager : public Person {
private:
    std::string department; /**< Managed department. */
    double approvalLimit;   /**< Single expense approval limit. */
    int managedStaffCount;  /**< Number of supervised employees. */

public:
    /** @brief Constructs a Manager. @param id ID. @param fullName Name. @param age Age. @param phone Phone. @param department Department. @param approvalLimit Limit. */
    Manager(int id, const std::string& fullName, int age, const std::string& phone,
            const std::string& department, double approvalLimit);
    /** @brief Approves a budget expense. @param budget ClubBudget. @param amount Cost. @param reason Note. @return True if approved. */
    bool approveExpense(ClubBudget& budget, double amount, const std::string& reason) const;
    /** @brief Calculates trainer bonus. @param trainer Trainer. @param completedSessions Sessions count. @return Bonus in USD. */
    double calculateStaffBonus(const Trainer& trainer, int completedSessions) const;
    /** @brief Increments managed staff count. */
    void registerSubordinate();
};

/** @class Receptionist @brief Front-desk receptionist managing check-ins and lockers. */
class Receptionist : public Person {
private:
    std::string shiftType; /**< Shift type (Morning, Evening). */
    int checkInsProcessed; /**< Total check-ins handled. */
    int deskNumber;        /**< Desk station number. */public:
    /** @brief Constructs a Receptionist. @param id ID. @param fullName Name. @param age Age. @param phone Phone. @param shiftType Shift. @param deskNumber Desk ID. */
    Receptionist(int id, const std::string& fullName, int age, const std::string& phone,
                 const std::string& shiftType, int deskNumber);
    /** @brief Assigns a locker to a member. @param locker Locker. @param member ClubMember. */
    void assignLockerToMember(Locker& locker, const ClubMember& member);
    /** @brief Checks in a member. @param member ClubMember. @param loyalty LoyaltyAccount pointer. */
    void checkInMember(ClubMember& member, LoyaltyAccount* loyalty);
    /** @brief Confirms a booking. @param booking Booking reference. */
    void confirmMemberBooking(Booking& booking);
};

/** @class MedicalSpecialist @brief Sports physician managing clearances and injuries. */
class MedicalSpecialist : public Person {
private:
    std::string medicalLicenseId;  /**< Medical license identifier. */
    std::string clinicalSpecialty; /**< Clinical specialty. */
    int examinationsCount;         /**< Total examinations performed. */

public:
    /** @brief Constructs a MedicalSpecialist. @param id ID. @param fullName Name. @param age Age. @param phone Phone. @param medicalLicenseId License. @param clinicalSpecialty Specialty. */
    MedicalSpecialist(int id, const std::string& fullName, int age, const std::string& phone,
                      const std::string& medicalLicenseId, const std::string& clinicalSpecialty);
    /** @brief Grants medical clearance. @param profile HealthProfile reference. */
    void grantMedicalClearance(HealthProfile& profile);
    /** @brief Diagnoses an injury. @param reportId ID. @param profile HealthProfile. @param description Notes. @param severe Severity. @return InjuryReport. */
    InjuryReport diagnoseInjury(int reportId, HealthProfile& profile, const std::string& description, bool severe);
    /** @brief Verifies doping compliance. @param sampleClean Lab result. @return True if clean. */bool verifyDopingCompliance(bool sampleClean);
};
/** @class Nutritionist @brief Certified dietitian designing member meal plans. */
class Nutritionist : public Person {
private:
std::string certificationBoard; /< Accrediting board. */
int activeDietPlans;            /< Active plans created. */
double consultationFee;         /**< Consultation fee in USD. */
public:
/** @brief Constructs a Nutritionist. @param id ID. @param fullName Name. @param age Age. @param phone Phone. @param certificationBoard Board. @param consultationFee Fee. /
Nutritionist(int id, const std::string& fullName, int age, const std::string& phone,
const std::string& certificationBoard, double consultationFee);
/* @brief Creates a nutrition plan. @param planId ID. @param member ClubMember. @param targetCalories Daily kcal. @return NutritionPlan. /
NutritionPlan buildNutritionPlan(int planId, const ClubMember& member, int targetCalories);
/* @brief Calculates daily protein needs. @param bodyWeightKg Weight in kg. @param muscleGainGoal Hypertrophy flag. @return Grams of protein. */
double calculateDailyProteinGrams(double bodyWeightKg, bool muscleGainGoal) const;
};
/** @class Cleaner @brief Sanitation staff maintaining facility hygiene. */
class Cleaner : public Person {
private:
std::string assignedSector;  /< Assigned facility sector. */
int shiftsCompleted;         /< Completed cleaning shifts. */
double hygieneStandardScore; /**< Hygiene quality score. */
public:
/** @brief Constructs a Cleaner. @param id ID. @param fullName Name. @param age Age. @param phone Phone. @param assignedSector Sector. /
Cleaner(int id, const std::string& fullName, int age, const std::string& phone,
const std::string& assignedSector);
/* @brief Sanitizes a training zone. @param zone Target TrainingZone. /
void sanitizeZone(TrainingZone& zone);
/* @brief Reports broken equipment. @param equipmentId Equipment ID. @param issueNote Issue description. */
void reportEquipmentIssue(int equipmentId, const std::string& issueNote);
};
#endif
