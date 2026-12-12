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

class Person {
protected:
    int id;
    std::string fullName;
    int age;
    std::string phone;
public:
    Person(int id, const std::string& fullName, int age, const std::string& phone);
    virtual ~Person() = default;
    int getId() const { return id; }
    std::string getFullName() const { return fullName; }
    bool isAdult() const;
    void updateContactPhone(const std::string& newPhone);
};

class ClubMember : public Person {
private:
    std::string membershipLevel;
    bool activeStatus;
    double walletBalance;
    int visitsCount;
public:
    ClubMember(int id, const std::string& fullName, int age, const std::string& phone, const std::string& membershipLevel, double initialBalance);
    std::string getMembershipLevel() const { return membershipLevel; }
    bool isActive() const { return activeStatus; }
    double getWalletBalance() const { return walletBalance; }
    int getVisitsCount() const { return visitsCount; }
    void topUpWallet(double amount);
    void deductFromWallet(double amount);
    void recordClubVisit(LoyaltyAccount* loyalty);
    void upgradeMembershipLevel(const std::string& newLevel);
};

class Trainer : public Person {
protected:
    std::string specialization;
    int experienceYears;
    double hourlyRate;
    bool available;
public:
    Trainer(int id, const std::string& fullName, int age, const std::string& phone, const std::string& specialization, int experienceYears, double hourlyRate);
    bool isAvailable() const { return available; }
    double calculateSessionFee(int durationMinutes) const;
    void setDutyAvailability(bool status);
    bool isSeniorCoach() const;
};

class PersonalTrainer : public Trainer {
private:
    int activeClientsCount;
    int maxClientsLimit;
    double clientSatisfactionScore;
public:
    PersonalTrainer(int id, const std::string& fullName, int age, const std::string& phone, const std::string& specialization, int experienceYears, double hourlyRate, int maxClientsLimit);
    void assignNewClient(const ClubMember& member);
    void releaseClient();
    WorkoutPlan createCustomPlan(int planId, const std::string& goal) const;
};

class GroupCoach : public Trainer {
private:
    std::string groupDiscipline;
    int maxGroupSize;
    int classesLedThisMonth;
public:
    GroupCoach(int id, const std::string& fullName, int age, const std::string& phone, const std::string& groupDiscipline, int maxGroupSize);
    bool canLeadZone(const TrainingZone& zone) const;
    void logCompletedGroupClass();
};

class Manager : public Person {
private:
    std::string department;
    double approvalLimit;
    int managedStaffCount;
public:
    Manager(int id, const std::string& fullName, int age, const std::string& phone, const std::string& department, double approvalLimit);
    bool approveExpense(ClubBudget& budget, double amount, const std::string& reason) const;
    double calculateStaffBonus(const Trainer& trainer, int completedSessions) const;
    void registerSubordinate();
};

class Receptionist : public Person {
private:
    std::string shiftType;
    int checkInsProcessed;
    int deskNumber;
public:
    Receptionist(int id, const std::string& fullName, int age, const std::string& phone, const std::string& shiftType, int deskNumber);
    void assignLockerToMember(Locker& locker, const ClubMember& member);
    void checkInMember(ClubMember& member, LoyaltyAccount* loyalty);
    void confirmMemberBooking(Booking& booking);
};

class MedicalSpecialist : public Person {
private:
    std::string medicalLicenseId;
    std::string clinicalSpecialty;
    int examinationsCount;
public:
    MedicalSpecialist(int id, const std::string& fullName, int age, const std::string& phone, const std::string& medicalLicenseId, const std::string& clinicalSpecialty);
    void grantMedicalClearance(HealthProfile& profile);
    InjuryReport diagnoseInjury(int reportId, HealthProfile& profile, const std::string& description, bool severe);
    bool verifyDopingCompliance(bool sampleClean);
};

class Nutritionist : public Person {
private:
    std::string certificationBoard;
    int activeDietPlans;
    double consultationFee;
public:
    Nutritionist(int id, const std::string& fullName, int age, const std::string& phone, const std::string& certificationBoard, double consultationFee);
    NutritionPlan buildNutritionPlan(int planId, const ClubMember& member, int targetCalories);
    double calculateDailyProteinGrams(double bodyWeightKg, bool muscleGainGoal) const;
};

class Cleaner : public Person {
private:
    std::string assignedSector;
    int shiftsCompleted;
    double hygieneStandardScore;
public:
    Cleaner(int id, const std::string& fullName, int age, const std::string& phone, const std::string& assignedSector);
    void sanitizeZone(TrainingZone& zone);
    void reportEquipmentIssue(int equipmentId, const std::string& issueNote);
};

#endif
