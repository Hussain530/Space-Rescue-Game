#ifndef MISSION_H
#define MISSION_H

#include <string>
#include "Spacecraft.h"
#include "SpaceHazard.h"
#include "SpaceStation.h"
#include "Astronaut.h"
#include "Objective.h"

const int MISSION_COUNT = 3;
const int DEPOT_SECTOR = 5;
const int DEPOT_RANGE = 2;
const int OBJECTIVE_COUNT = 4;
const int SCAN_RANGE = 3;

enum RouteChoice { ROUTE_NONE, ROUTE_MAIN, ROUTE_SHORTCUT };
enum ObjectiveIndex { OBJECTIVE_DOCK, OBJECTIVE_HIGH, OBJECTIVE_ALL, OBJECTIVE_RETURN };
enum MissionStatus { MISSION_IN_PROGRESS, MISSION_FULL_SUCCESS, MISSION_PARTIAL_SUCCESS, MISSION_FAILED };

// Author: Ayesha Ghazi, Hussain Tafazzul
class Mission {
private:

    std::string title;
    std::string difficultyName;
    double multiplier;
    int deadline;
    int credits;
    int repairCost;
    int refuelCost;
    int depotSupplies;
    int mainLength;
    int mainHazardChance;
    int shortcutLength;
    int shortcutHazardChance;

    SpaceStation* station;
    SpaceHazard* pendingHazard;

    Spacecraft* ship;

    RouteChoice route;
    int position;
    bool returning;
    int turn;
    MissionStatus status;
    std::string endReason;
    std::string lastMessage;

    int savedCount;
    int turnsLeft;
    int fuelLeft;
    int oxygenLeft;
    int hullDamage;
    int score;
    Objective objectives[OBJECTIVE_COUNT];
    SpaceHazard* scanResults[SCAN_RANGE];
    int scanSectors[SCAN_RANGE];

    bool isNearDepot() const;
    bool isStranded() const;
    void doMove();
    void endTurn();
    void finishWithSuccess();
    void finishWithFailure(const std::string& reason);
    void setupObjectives();
    void updateObjectives();
    void performScan();
    void discardScan();
    SpaceHazard* takeScannedHazard(int sector);

public:
    Mission();
    Mission(const std::string& missionTitle, const std::string& difficulty, double scoreMultiplier,
            int turnLimit, int startCredits, int mainSectors, int mainChance,
            int shortcutSectors, int shortcutChance, int repairPrice, int refuelPrice,
            int depotSupplyAmount);
    ~Mission();
    Mission(const Mission& other) = delete;
    Mission& operator=(const Mission& other) = delete;

    void addStationAstronaut(const std::string& name, Priority priority, int hours);
    void start(Spacecraft* chosenShip);
    void chooseRoute(RouteChoice choice);

    std::string getTitle() const;
    std::string getDifficultyName() const;
    double getMultiplier() const;
    int getDeadline() const;
    int getCredits() const;
    int getRepairCost() const;
    int getRefuelCost() const;
    int getDepotSupplies() const;
    int getRerouteExtraSectors() const;
    int getMainLength() const;
    int getMainHazardChance() const;
    int getShortcutLength() const;
    int getShortcutHazardChance() const;
    RouteChoice getRoute() const;
    std::string getRouteName() const;
    int getRouteLength() const;
    int getPosition() const;
    bool isReturning() const;
    int getRemainingDistance() const;
    int getTurn() const;
    MissionStatus getStatus() const;
    std::string getStatusName() const;
    std::string getEndReason() const;
    std::string getLastMessage() const;
    const SpaceStation* getStation() const;
    const Spacecraft* getShip() const;
    const SpaceHazard* getPendingHazard() const;
    bool isOver() const;
    bool hasPendingHazard() const;
    bool isNearDepotNow() const;

    int getSavedCount() const;
    int getTurnsLeft() const;
    int getFuelLeft() const;
    int getOxygenLeft() const;
    int getHullDamage() const;
    int getScore() const;
    int getObjectiveCount() const;
    const Objective* getObjective(int index) const;
    bool hasScanResults() const;
    int getScanSector(int slot) const;
    const SpaceHazard* getScanHazard(int slot) const;

    bool canMove() const;
    bool canRepair() const;
    bool canRefuel() const;
    bool canUseAbility() const;
    bool canDock() const;
    bool canReroute() const;
    bool canAbort() const;

    void moveShip();
    void useAbility();
    void repairShip();
    void refuelShip();
    void dockAstronauts(const int* indexes, int count);
    void resolveHazard(int choice);
    void abortMission();
};

#endif
