/**
 * @file CorePeople.cpp
 * @brief Implementation of core person and staff classes.
 */
#include "core/CorePeople.h"
#include "core/Constants.h"
#include "exceptions/SportsClubException.h"
#include "facilities/FacilitiesEquipment.h"
#include "finance/FinanceSubscriptions.h"
#include "health/HealthCompetitions.h"
#include "services/ServicesAnalytics.h"
#include "training/TrainingSchedule.h"

Person::Person(int id, const std::string& fullName, int age, const std::string& phone)
    : id(id), fullName(fullName), age(age), phone(phone) {
    if (fullName.empty() || age < SportsClubConstants::MIN_MEMBER_AGE) {
        throw SportsClubException("Invalid person data: name empty or age below minimum.");
    }
}

bool Person::isAdult() const {
    return age >= SportsClubConstants::ADULT_AGE;
}

void Person::updateContactPhone(const std::string& newPhone) {
    if (newPhone.empty()) {
        throw SportsClubException("Phone number cannot be empty.");
    }
    phone = newPhone;
}

ClubMember::ClubMember(int id, const std::string& fullName, int age, const std::string& phone,
                       const std::string& membershipLevel, double initialBalance)
    : Person(id, fullName, age, phone),
      membershipLevel(membershipLevel),
      activeStatus(true),
      walletBalance(initialBalance),
      visitsCount(0) {
    if (initialBalance < 0.0) {
        throw InsufficientFundsException("Initial balance cannot be negative.");
    }
}

void ClubMember::topUpWallet(double amount) {
    if (amount <= 0.0) {
        throw InsufficientFundsException("Top-up amount must be positive.");
    }
    walletBalance += amount;
}

void ClubMember::deductFromWallet(double amount) {
    if (amount <= 0.0) {
        throw InsufficientFundsException("Deduction amount must be positive.");
    }
    if (walletBalance < amount) {
        throw InsufficientFundsException("Insufficient wallet funds for member: " + fullName);
    }
    walletBalance -= amount;
}

void ClubMember::recordClubVisit(LoyaltyAccount* loyalty) {
    visitsCount++;
    if (loyalty != nullptr) {
        loyalty->earnPoints(SportsClubConstants::POINTS_PER_VISIT);
    }
}

void ClubMember::upgradeMembershipLevel(const std::string& newLevel) {
    if (newLevel.empty()) {
        throw SportsClubException("Membership level cannot be empty.");
    }
    membershipLevel = newLevel;
}

Trainer::Trainer(int id, const std::string& fullName, int age, const std::string& phone,
                 const std::string& specialization, int experienceYears, double hourlyRate)
    : Person(id, fullName, age, phone),
      specialization(specialization),
      experienceYears(experienceYears),
      hourlyRate(hourlyRate),
      available(true) {}

double Trainer::calculateSessionFee(int durationMinutes) const {
    double hours = static_cast<double>(durationMinutes) / 60.0;
    return hourlyRate * hours;
}

void Trainer::setDutyAvailability(bool status) {
    available = status;
}

bool Trainer::isSeniorCoach() const {
    return experienceYears >= SportsClubConstants::SENIOR_COACH_YEARS;
}

PersonalTrainer::PersonalTrainer(int id, const std::string& fullName, int age, const std::string& phone,
                                 const std::string& specialization, int experienceYears, double hourlyRate,
                                 int maxClientsLimit)
    : Trainer(id, fullName, age, phone, specialization, experienceYears, hourlyRate),
      activeClientsCount(0),
      maxClientsLimit(maxClientsLimit),
      clientSatisfactionScore(5.0) {}

void PersonalTrainer::assignNewClient(const ClubMember& member) {
    if (!available || activeClientsCount >= maxClientsLimit) {
        throw TrainerUnavailableException("Personal trainer cannot accept more clients: " + fullName);
    }
    if (!member.isActive()) {
        throw ExpiredSubscriptionException("Cannot assign inactive member to personal trainer.");
    }
    activeClientsCount++;
}

void PersonalTrainer::releaseClient() {
    if (activeClientsCount > 0) {
        activeClientsCount--;
    }
}WorkoutPlan PersonalTrainer::createCustomPlan(int planId, const std::string& goal) const {
    return WorkoutPlan(planId, fullName, goal);
}

GroupCoach::GroupCoach(int id, const std::string& fullName, int age, const std::string& phone,
                       const std::string& groupDiscipline, int maxGroupSize)
    : Trainer(id, fullName, age, phone, groupDiscipline, 3, SportsClubConstants::BASE_HOURLY_TRAINER_RATE),
      groupDiscipline(groupDiscipline),
      maxGroupSize(maxGroupSize),
      classesLedThisMonth(0) {}

bool GroupCoach::canLeadZone(const TrainingZone& zone) const {
    return available && zone.getMaxCapacity() >= maxGroupSize;
}

void GroupCoach::logCompletedGroupClass() {
    classesLedThisMonth++;
}

Manager::Manager(int id, const std::string& fullName, int age, const std::string& phone,
                 const std::string& department, double approvalLimit)
    : Person(id, fullName, age, phone),
      department(department),
      approvalLimit(approvalLimit),
      managedStaffCount(0) {}

bool Manager::approveExpense(ClubBudget& budget, double amount, const std::string& reason) const {
    if (amount > approvalLimit || reason.empty()) {
        return false;
    }
    budget.allocateExpense(amount);
    return true;
}

double Manager::calculateStaffBonus(const Trainer& trainer, int completedSessions) const {
    double baseBonus = completedSessions * SportsClubConstants::SESSION_BONUS_RATE;
    return trainer.isSeniorCoach() ? baseBonus * SportsClubConstants::SENIOR_BONUS_MULTIPLIER : baseBonus;
}

void Manager::registerSubordinate() {
    managedStaffCount++;
}

Receptionist::Receptionist(int id, const std::string& fullName, int age, const std::string& phone,
                           const std::string& shiftType, int deskNumber)
    : Person(id, fullName, age, phone),
      shiftType(shiftType),
      checkInsProcessed(0),
      deskNumber(deskNumber) {}

void Receptionist::assignLockerToMember(Locker& locker, const ClubMember& member) {
    locker.occupy(member.getId());
}

void Receptionist::checkInMember(ClubMember& member, LoyaltyAccount* loyalty) {
    if (!member.isActive()) {
        throw ExpiredSubscriptionException("Member subscription is inactive.");
    }
    member.recordClubVisit(loyalty);
    checkInsProcessed++;
}

void Receptionist::confirmMemberBooking(Booking& booking) {
    booking.confirm();
}

MedicalSpecialist::MedicalSpecialist(int id, const std::string& fullName, int age, const std::string& phone,
                                     const std::string& medicalLicenseId, const std::string& clinicalSpecialty)
    : Person(id, fullName, age, phone),
      medicalLicenseId(medicalLicenseId),
      clinicalSpecialty(clinicalSpecialty),
      examinationsCount(0) {}

void MedicalSpecialist::grantMedicalClearance(HealthProfile& profile) {
    profile.approveClearance();
    examinationsCount++;
}

InjuryReport MedicalSpecialist::diagnoseInjury(int reportId, HealthProfile& profile,
                                               const std::string& description, bool severe) {
    if (severe) {
        profile.revokeClearance();
    }
    examinationsCount++;
    return InjuryReport(reportId, profile.getMemberId(), description, severe);
}

bool MedicalSpecialist::verifyDopingCompliance(bool sampleClean) {
    examinationsCount++;
    return sampleClean;
}

Nutritionist::Nutritionist(int id, const std::string& fullName, int age, const std::string& phone,
                           const std::string& certificationBoard, double consultationFee)
    : Person(id, fullName, age, phone),
      certificationBoard(certificationBoard),
      activeDietPlans(0),
      consultationFee(consultationFee) {}

NutritionPlan Nutritionist::buildNutritionPlan(int planId, const ClubMember& member, int targetCalories) {
    activeDietPlans++;
    return NutritionPlan(planId, member.getId(), targetCalories, "Balanced Macros");
}double Nutritionist::calculateDailyProteinGrams(double bodyWeightKg, bool muscleGainGoal) const {
    double multiplier = muscleGainGoal ? SportsClubConstants::PROTEIN_GAIN_FACTOR
                                       : SportsClubConstants::PROTEIN_MAINTAIN_FACTOR;
    return bodyWeightKg * multiplier;
}

Cleaner::Cleaner(int id, const std::string& fullName, int age, const std::string& phone,
                 const std::string& assignedSector)
    : Person(id, fullName, age, phone),
      assignedSector(assignedSector),
      shiftsCompleted(0),
      hygieneStandardScore(SportsClubConstants::DEFAULT_HYGIENE_SCORE) {}

void Cleaner::sanitizeZone(TrainingZone& zone) {
    zone.markSanitized();
    shiftsCompleted++;
}

void Cleaner::reportEquipmentIssue(int equipmentId, const std::string& issueNote) {
    if (issueNote.empty() || equipmentId <= 0) {
        throw SportsClubException("Invalid equipment maintenance report.");
    }
    shiftsCompleted++;
}
