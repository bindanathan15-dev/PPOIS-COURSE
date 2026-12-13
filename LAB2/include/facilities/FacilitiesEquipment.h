#ifndef FACILITIES_EQUIPMENT_H
#define FACILITIES_EQUIPMENT_H

#include <string>

class Cleaner;
class ClubBudget;

class TrainingZone {
protected:
    int zoneId;
    std::string zoneName;
    int maxCapacity;
    int currentOccupancy;
public:
    TrainingZone(int zoneId, const std::string& zoneName, int maxCapacity);
    virtual ~TrainingZone() = default;
    int getMaxCapacity() const { return maxCapacity; }
    void admitPerson();
    void releasePerson();
    void markSanitized();
};

class GymHall : public TrainingZone {
private:
    int squatRacksCount;
    double floorAreaSqMeters;
    bool airConditioningOn;
public:
    GymHall(int zoneId, const std::string& zoneName, int maxCapacity, int squatRacksCount, double floorAreaSqMeters);
    void setAirConditioning(bool enabled);
    double calculateSpacePerMember() const;
};

class SwimmingPool : public TrainingZone {
private:
    int lanesCount;
    double waterTempCelsius;
    double chlorinePpm;
    bool heated;
public:
    SwimmingPool(int zoneId, const std::string& zoneName, int maxCapacity, int lanesCount, double waterTempCelsius);
    void adjustWaterTemperature(double targetTemp);
    bool isWaterChemistrySafe() const;
};

class BoxingRing : public TrainingZone {
private:
    std::string ringDimension;
    bool competitionApproved;
    int roundsLogged;
public:
    BoxingRing(int zoneId, const std::string& zoneName, const std::string& ringDimension, bool competitionApproved);
    bool canHostOfficialMatch() const;
    void recordRounds(int rounds);
};

class Locker {
private:
    int lockerNumber;
    bool occupied;
    int assignedMemberId;
    bool electronicLock;
public:
    Locker(int lockerNumber, bool electronicLock);
    bool isOccupied() const { return occupied; }
    void occupy(int memberId);
    void release();
    void resetLock();
};

class LockerRoom {
private:
    int roomId;
    std::string genderSection;
    int totalLockers;
public:
    LockerRoom(int roomId, const std::string& genderSection, int totalLockers);
    void requestSanitation(Cleaner& cleaner);
    bool isLargeFacility() const;
    double calculateOccupancyRate(int occupiedCount) const;
};

class Equipment {
protected:
    int equipmentId;
    std::string name;
    bool operational;
    int usageHours;
public:
    Equipment(int equipmentId, const std::string& name);
    virtual ~Equipment() = default;
    bool isOperational() const { return operational; }
    void logUsage(int hours);
    void markOutOfOrder();
    void restoreAfterRepair();
};

class CardioMachine : public Equipment {
private:
    std::string machineType;
    double totalDistanceKm;
    int maxSpeedKmh;
public:
    CardioMachine(int equipmentId, const std::string& name, const std::string& machineType, int maxSpeedKmh);
    void recordCardioRun(double distanceKm, int minutes);
    double estimateCaloriesBurned(double distanceKm) const;
};

class MaintenanceTicket {
private:
    int ticketId;
    int targetEquipmentId;
    double repairCost;
    bool resolved;
public:
    MaintenanceTicket(int ticketId, int targetEquipmentId, double repairCost);
    bool isResolved() const { return resolved; }
    void resolveWithBudget(ClubBudget& budget, Equipment& equipment);
    void addPartsCost(double extraCost);
};

class SportsClub {
private:
    int clubId;
    std::string clubName;
    std::string address;
    int activeMembersCount;
public:
    SportsClub(int clubId, const std::string& clubName, const std::string& address);
    std::string getClubName() const { return clubName; }
    void registerMemberEnrollment();
    void removeMemberEnrollment();
    double calculateUtilizationIndex(int maxCapacity) const;
};

#endif
