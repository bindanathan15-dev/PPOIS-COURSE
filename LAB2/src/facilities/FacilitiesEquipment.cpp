/**
 * @file FacilitiesEquipment.cpp
 * @brief Implementation of facility, locker, and equipment classes.
 */
#include "facilities/FacilitiesEquipment.h"
#include "core/CorePeople.h"
#include "exceptions/SportsClubException.h"
#include "finance/FinanceSubscriptions.h"

TrainingZone::TrainingZone(int zoneId, const std::string& zoneName, int maxCapacity)
    : zoneId(zoneId), zoneName(zoneName), maxCapacity(maxCapacity), currentOccupancy(0) {
    if (maxCapacity <= 0 || zoneName.empty()) {
        throw SportsClubException("Invalid training zone configuration.");
    }
}

void TrainingZone::admitPerson() {
    if (currentOccupancy >= maxCapacity) {
        throw CapacityExceededException("Training zone capacity reached: " + zoneName);
    }
    currentOccupancy++;
}

void TrainingZone::releasePerson() {
    if (currentOccupancy > 0) {
        currentOccupancy--;
    }
}

void TrainingZone::markSanitized() {
    if (currentOccupancy < 0) {
        currentOccupancy = 0;
    }
}

GymHall::GymHall(int zoneId, const std::string& zoneName, int maxCapacity, int squatRacksCount, double floorAreaSqMeters)
    : TrainingZone(zoneId, zoneName, maxCapacity),
      squatRacksCount(squatRacksCount),
      floorAreaSqMeters(floorAreaSqMeters),
      airConditioningOn(true) {}

void GymHall::setAirConditioning(bool enabled) {
    airConditioningOn = enabled;
}

double GymHall::calculateSpacePerMember() const {
    return floorAreaSqMeters / static_cast<double>(maxCapacity);
}

SwimmingPool::SwimmingPool(int zoneId, const std::string& zoneName, int maxCapacity, int lanesCount, double waterTempCelsius)
    : TrainingZone(zoneId, zoneName, maxCapacity),
      lanesCount(lanesCount),
      waterTempCelsius(waterTempCelsius),
      chlorinePpm(1.5),
      heated(true) {}

void SwimmingPool::adjustWaterTemperature(double targetTemp) {
    if (targetTemp < 22.0 || targetTemp > 32.0) {
        throw SportsClubException("Unsafe swimming pool temperature requested.");
    }
    waterTempCelsius = targetTemp;
}

bool SwimmingPool::isWaterChemistrySafe() const {
    return chlorinePpm >= 1.0 && chlorinePpm <= 3.0;
}

BoxingRing::BoxingRing(int zoneId, const std::string& zoneName, const std::string& ringDimension, bool competitionApproved)
    : TrainingZone(zoneId, zoneName, 4),
      ringDimension(ringDimension),
      competitionApproved(competitionApproved),
      roundsLogged(0) {}

bool BoxingRing::canHostOfficialMatch() const {
    return competitionApproved;
}

void BoxingRing::recordRounds(int rounds) {
    if (rounds > 0) {
        roundsLogged += rounds;
    }
}

Locker::Locker(int lockerNumber, bool electronicLock)
    : lockerNumber(lockerNumber), occupied(false), assignedMemberId(-1), electronicLock(electronicLock) {}

void Locker::occupy(int memberId) {
    if (occupied) {
        throw LockerUnavailableException("Locker is already occupied.");
    }
    occupied = true;
    assignedMemberId = memberId;
}

void Locker::release() {
    occupied = false;
    assignedMemberId = -1;
}

void Locker::resetLock() {
    occupied = false;
    assignedMemberId = -1;
}

LockerRoom::LockerRoom(int roomId, const std::string& genderSection, int totalLockers)
    : roomId(roomId), genderSection(genderSection), totalLockers(totalLockers) {}

void LockerRoom::requestSanitation(Cleaner& cleaner) {
    TrainingZone tempZone(roomId, genderSection + " Locker Area", totalLockers);
    cleaner.sanitizeZone(tempZone);
}

bool LockerRoom::isLargeFacility() const {
    return totalLockers >= 50;
}

double LockerRoom::calculateOccupancyRate(int occupiedCount) const {
    if (totalLockers <= 0) {
        return 0.0;
    }
    return (static_cast<double>(occupiedCount) / static_cast<double>(totalLockers)) * 100.0;
}

Equipment::Equipment(int equipmentId, const std::string& name)
    : equipmentId(equipmentId), name(name), operational(true), usageHours(0) {}void Equipment::logUsage(int hours) {
    if (!operational) {
        throw EquipmentOutOfOrderException("Equipment is out of order: " + name);
    }
    if (hours > 0) {
        usageHours += hours;
    }
}

void Equipment::markOutOfOrder() {
    operational = false;
}

void Equipment::restoreAfterRepair() {
    operational = true;
}

CardioMachine::CardioMachine(int equipmentId, const std::string& name, const std::string& machineType, int maxSpeedKmh)
    : Equipment(equipmentId, name), machineType(machineType), totalDistanceKm(0.0), maxSpeedKmh(maxSpeedKmh) {}

void CardioMachine::recordCardioRun(double distanceKm, int minutes) {
    if (!operational) {
        throw EquipmentOutOfOrderException("Cardio machine is out of order: " + name);
    }
    if (distanceKm > 0.0) {
        totalDistanceKm += distanceKm;
    }
    int hours = (minutes + 59) / 60;
    logUsage(hours);
}

double CardioMachine::estimateCaloriesBurned(double distanceKm) const {
    constexpr double KCAL_PER_KM = 65.0;
    return distanceKm * KCAL_PER_KM;
}

MaintenanceTicket::MaintenanceTicket(int ticketId, int targetEquipmentId, double repairCost)
    : ticketId(ticketId), targetEquipmentId(targetEquipmentId), repairCost(repairCost), resolved(false) {}

void MaintenanceTicket::resolveWithBudget(ClubBudget& budget, Equipment& equipment) {
    budget.allocateExpense(repairCost);
    equipment.restoreAfterRepair();
    resolved = true;
}

void MaintenanceTicket::addPartsCost(double extraCost) {
    if (extraCost > 0.0) {
        repairCost += extraCost;
    }
}

SportsClub::SportsClub(int clubId, const std::string& clubName, const std::string& address)
    : clubId(clubId), clubName(clubName), address(address), activeMembersCount(0) {}

void SportsClub::registerMemberEnrollment() {
    activeMembersCount++;
}

void SportsClub::removeMemberEnrollment() {
    if (activeMembersCount > 0) {
        activeMembersCount--;
    }
}

double SportsClub::calculateUtilizationIndex(int maxCapacity) const {
    if (maxCapacity <= 0) {
        return 0.0;
    }
    return static_cast<double>(activeMembersCount) / static_cast<double>(maxCapacity);
}
