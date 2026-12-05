/**
 * @file FacilitiesEquipment.h
 * @brief Facility, locker, and equipment classes for the Sports Club domain (10 classes).
 */
#ifndef FACILITIES_EQUIPMENT_H
#define FACILITIES_EQUIPMENT_H

#include <string>

class ClubBudget;
class Cleaner;

/** @class TrainingZone @brief Represents a dedicated workout area inside the sports club. */
class TrainingZone {
protected:
    int zoneId;               /**< Unique zone identifier. */
    std::string zoneName;     /**< Name of the training zone. */
    int maxCapacity;          /**< Maximum simultaneous occupancy. */
    int currentOccupancy;     /**< Current number of people in the zone. */

public:
    /** @brief Constructs a TrainingZone. @param zoneId ID. @param zoneName Name. @param maxCapacity Max capacity. */
    TrainingZone(int zoneId, const std::string& zoneName, int maxCapacity);
    /** @brief Virtual destructor. */
    virtual ~TrainingZone() = default;
    /** @brief Gets max capacity. @return Maximum capacity integer. */
    int getMaxCapacity() const { return maxCapacity; }
    /** @brief Admits a person into the zone if capacity permits. */
    void admitPerson();
    /** @brief Releases one spot when a person leaves the zone. */
    void releasePerson();
    /** @brief Marks the zone as sanitized and ready. */
    void markSanitized();
};

/** @class GymHall @brief Main strength and cardio training hall. */
class GymHall : public TrainingZone {
private:
    int squatRacksCount;      /**< Number of available squat racks. */
    double floorAreaSqMeters; /**< Total floor surface area in square meters. */
    bool airConditioningOn;   /**< Climate control status flag. */

public:
    /** @brief Constructs a GymHall. @param zoneId ID. @param zoneName Name. @param maxCapacity Capacity. @param squatRacksCount Racks. @param floorAreaSqMeters Area. */
    GymHall(int zoneId, const std::string& zoneName, int maxCapacity, int squatRacksCount, double floorAreaSqMeters);
    /** @brief Toggles air conditioning system. @param enabled True to enable. */
    void setAirConditioning(bool enabled);
    /** @brief Computes available square meters per person at full capacity. @return Area per person. */
    double calculateSpacePerMember() const;
};

/** @class SwimmingPool @brief Indoor aquatic facility with water temperature and lane tracking. */
class SwimmingPool : public TrainingZone {
private:
    int lanesCount;           /**< Number of swimming lanes. */
    double waterTempCelsius;  /**< Current water temperature in Celsius. */
    double chlorinePpm;       /**< Chlorine concentration in parts per million. */
    bool heated;              /**< Pool heating system status. */

public:
    /** @brief Constructs a SwimmingPool. @param zoneId ID. @param zoneName Name. @param maxCapacity Capacity. @param lanesCount Lanes. @param waterTempCelsius Temp. */
    SwimmingPool(int zoneId, const std::string& zoneName, int maxCapacity, int lanesCount, double waterTempCelsius);
    /** @brief Adjusts pool water temperature safely. @param targetTemp Target Celsius temperature. */
    void adjustWaterTemperature(double targetTemp);
    /** @brief Checks if chlorine concentration is within safe health limits. @return True if safe. */
    bool isWaterChemistrySafe() const;
};

/** @class BoxingRing @brief Combat sports ring used for sparring and tournaments. */
class BoxingRing : public TrainingZone {
private:
    std::string ringDimension; /**< Standard ring dimensions (e.g., 6x6m). */
    bool competitionApproved;  /**< Official tournament certification flag. */
    int roundsLogged;          /**< Total sparring/match rounds hosted. */

public:
    /** @brief Constructs a BoxingRing. @param zoneId ID. @param zoneName Name. @param ringDimension Size. @param competitionApproved Certified flag. */BoxingRing(int zoneId, const std::string& zoneName, const std::string& ringDimension, bool competitionApproved);
    /** @brief Verifies if ring can host an official match. @return True if certified. */
    bool canHostOfficialMatch() const;
    /** @brief Records completed rounds in the ring. @param rounds Number of rounds. */
    void recordRounds(int rounds);
};

/** @class Locker @brief Individual storage locker assigned to a member during a visit. */
class Locker {
private:
    int lockerNumber;         /**< Physical locker number. */
    bool occupied;            /**< Current occupancy status. */
    int assignedMemberId;     /**< ID of the member currently using the locker. */
    bool electronicLock;      /**< Electronic RFID lock indicator. */

public:
    /** @brief Constructs a Locker. @param lockerNumber Number. @param electronicLock Electronic flag. */
    Locker(int lockerNumber, bool electronicLock);
    /** @brief Checks if locker is occupied. @return True if occupied. */
    bool isOccupied() const { return occupied; }
    /** @brief Assigns the locker to a member if free. @param memberId Member ID. */
    void occupy(int memberId);
    /** @brief Frees the locker when the member leaves. */
    void release();
    /** @brief Resets electronic lock state. */
    void resetLock();
};

/** @class LockerRoom @brief Changing room containing multiple member lockers. */
class LockerRoom {
private:
    int roomId;               /**< Locker room identifier. */
    std::string genderSection;/**< Section label (Men, Women, VIP). */
    int totalLockers;         /**< Total capacity of lockers. */

public:
    /** @brief Constructs a LockerRoom. @param roomId ID. @param genderSection Section. @param totalLockers Capacity. */
    LockerRoom(int roomId, const std::string& genderSection, int totalLockers);
    /** @brief Requests sanitation of the locker room by a Cleaner. @param cleaner Cleaner reference. */
    void requestSanitation(Cleaner& cleaner);
    /** @brief Checks if locker room is large capacity. @return True if >= 50 lockers. */
    bool isLargeFacility() const;
    /** @brief Computes occupancy percentage. @param occupiedCount Current occupied lockers. @return Percentage 0-100. */
    double calculateOccupancyRate(int occupiedCount) const;
};

/** @class Equipment @brief Base class for physical gym equipment and machines. */
class Equipment {
protected:
    int equipmentId;          /**< Unique asset identifier. */
    std::string name;         /**< Equipment model name. */
    bool operational;         /**< Operational working status. */
    int usageHours;           /**< Cumulative operating hours. */

public:
    /** @brief Constructs an Equipment item. @param equipmentId ID. @param name Model name. */
    Equipment(int equipmentId, const std::string& name);
    /** @brief Virtual destructor. */
    virtual ~Equipment() = default;
    /** @brief Checks if operational. @return True if working. */
    bool isOperational() const { return operational; }
    /** @brief Logs usage hours if equipment is operational. @param hours Hours used. */
    void logUsage(int hours);
    /** @brief Marks equipment as out of order for repair. */
    void markOutOfOrder();
    /** @brief Restores equipment to operational status after maintenance. */
    void restoreAfterRepair();
};

/** @class CardioMachine @brief Specialized aerobic machine tracking distance and calories. */
class CardioMachine : public Equipment {
private:
    std::string machineType;  /**< Machine category (Treadmill, Bike, Rower). */
    double totalDistanceKm;   /**< Cumulative distance logged in kilometers. */
    int maxSpeedKmh;          /**< Maximum supported speed in km/h. */

public:
    /** @brief Constructs a CardioMachine. @param equipmentId ID. @param name Name. @param machineType Type. @param maxSpeedKmh Max speed. */CardioMachine(int equipmentId, const std::string& name, const std::string& machineType, int maxSpeedKmh);
    /** @brief Records a cardio workout run. @param distanceKm Distance covered. @param minutes Duration. */
    void recordCardioRun(double distanceKm, int minutes);
    /** @brief Estimates calories burned during a run. @param distanceKm Distance covered. @return Estimated kcal. */
    double estimateCaloriesBurned(double distanceKm) const;
};

/** @class MaintenanceTicket @brief Work order created to repair faulty club equipment. */
class MaintenanceTicket {
private:
    int ticketId;             /**< Maintenance ticket number. */
    int targetEquipmentId;    /**< ID of the broken equipment. */
    double repairCost;        /**< Estimated or actual repair cost in USD. */
    bool resolved;            /**< Ticket resolution status. */

public:
    /** @brief Constructs a MaintenanceTicket. @param ticketId ID. @param targetEquipmentId Equipment ID. @param repairCost Cost. */
    MaintenanceTicket(int ticketId, int targetEquipmentId, double repairCost);
    /** @brief Approves repair payment from club budget and resolves ticket. @param budget ClubBudget. @param equipment Equipment. */
    void resolveWithBudget(ClubBudget& budget, Equipment& equipment);
    /** @brief Escalates repair cost if additional parts are required. @param extraCost Additional USD cost. */
    void addPartsCost(double extraCost);
    /** @brief Checks if ticket is resolved. @return True if closed. */
    bool isResolved() const { return resolved; }
};

/** @class SportsClub @brief Top-level aggregate representing the sports club facility. */
class SportsClub {
private:
    int clubId;               /**< Club branch identifier. */
    std::string clubName;     /**< Official club brand name. */
    std::string address;      /**< Physical street address. */
    int activeMembersCount;   /**< Current count of active members. */

public:
    /** @brief Constructs a SportsClub. @param clubId ID. @param clubName Name. @param address Address. */
    SportsClub(int clubId, const std::string& clubName, const std::string& address);
    /** @brief Gets club name. @return Club name string. */
    std::string getClubName() const { return clubName; }/** @brief Registers a new active member in club statistics. /
void registerMemberEnrollment();
/* @brief Removes an expired member from active statistics. /
void removeMemberEnrollment();
/* @brief Computes overall club utilization index. @param maxCapacity Total club capacity. @return Ratio 0.0-1.0. */
double calculateUtilizationIndex(int maxCapacity) const;
};
#endif
