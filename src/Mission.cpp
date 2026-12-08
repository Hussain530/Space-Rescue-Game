#include "Mission.h"
#include "HazardFactory.h"
#include <cstdlib>

// Author: Ayesha Ghazi, Hussain Tafazzul

Mission::Mission()
    : title("Mission"), difficultyName("Easy"), multiplier(1.0), deadline(10), credits(0),
      repairCost(50), refuelCost(40), depotSupplies(90), mainLength(10), mainHazardChance(25),
      shortcutLength(6), shortcutHazardChance(60), station(nullptr), pendingHazard(nullptr), ship(nullptr),
      route(ROUTE_NONE), position(0), returning(false), turn(1), status(MISSION_IN_PROGRESS),
      endReason(""), lastMessage(""), savedCount(0), turnsLeft(0), fuelLeft(0), oxygenLeft(0),
      hullDamage(0), score(0) {
    station = new SpaceStation("Station");
    setupObjectives();
}

Mission::Mission(const std::string& missionTitle, const std::string& difficulty, double scoreMultiplier,
                 int turnLimit, int startCredits, int mainSectors, int mainChance,
                 int shortcutSectors, int shortcutChance, int repairPrice, int refuelPrice,
                 int depotSupplyAmount)
    : title(missionTitle), difficultyName(difficulty), multiplier(scoreMultiplier),
      deadline(turnLimit), credits(startCredits), repairCost(repairPrice), refuelCost(refuelPrice),
      depotSupplies(depotSupplyAmount),
      mainLength(mainSectors), mainHazardChance(mainChance),
      shortcutLength(shortcutSectors), shortcutHazardChance(shortcutChance),
      station(nullptr), pendingHazard(nullptr), ship(nullptr),
      route(ROUTE_NONE), position(0), returning(false), turn(1), status(MISSION_IN_PROGRESS),
      endReason(""), lastMessage(""), savedCount(0), turnsLeft(0), fuelLeft(0), oxygenLeft(0),
      hullDamage(0), score(0) {
    station = new SpaceStation(missionTitle);
    setupObjectives();
}

Mission::~Mission() {
    discardScan();
    delete station;
    delete pendingHazard;
}

void Mission::setupObjectives() {
    objectives[OBJECTIVE_DOCK] = Objective("Fly to the station and board the astronauts");
    objectives[OBJECTIVE_HIGH] = Objective("Keep every HIGH priority astronaut alive");
    objectives[OBJECTIVE_ALL] = Objective("Bring every astronaut home");
    objectives[OBJECTIVE_RETURN] = Objective("Return to Base before the deadline");
    for (int i = 0; i < SCAN_RANGE; i++) {
        scanResults[i] = nullptr;
        scanSectors[i] = -1;
    }
}

void Mission::updateObjectives() {
    for (int i = 0; i < station->getAstronautCount(); i++) {
        Astronaut* astronaut = station->getAstronaut(i);
        if (astronaut->getStatus() == STATUS_LOST) {
            objectives[OBJECTIVE_ALL].fail();
            if (astronaut->isHighPriority()) objectives[OBJECTIVE_HIGH].fail();
        }
    }
}

void Mission::discardScan() {
    for (int i = 0; i < SCAN_RANGE; i++) {
        delete scanResults[i];
        scanResults[i] = nullptr;
        scanSectors[i] = -1;
    }
}

void Mission::performScan() {
    discardScan();
    int direction = returning ? -1 : 1;
    int chance = (route == ROUTE_MAIN) ? mainHazardChance : shortcutHazardChance;
    std::string report = "Deep Scan:";
    int shown = 0;
    for (int i = 0; i < SCAN_RANGE; i++) {
        int sector = position + direction * (i + 1);
        if (sector <= 0 || sector >= getRouteLength()) continue;
        scanSectors[i] = sector;
        if (rand() % 100 < chance) scanResults[i] = HazardFactory::createRandomHazard();
        if (shown > 0) report = report + ",";
        report = report + " sector " + std::to_string(sector);
        if (scanResults[i] != nullptr) report = report + " " + scanResults[i]->getName();
        else report = report + " clear";
        shown++;
    }
    if (shown == 0) report = report + " open space ahead, no hazards.";
    else report = report + ".";
    lastMessage = report;
}

SpaceHazard* Mission::takeScannedHazard(int sector) {
    SpaceHazard* found = nullptr;
    for (int i = 0; i < SCAN_RANGE; i++) {
        if (scanSectors[i] == sector && scanResults[i] != nullptr) {
            found = scanResults[i];
            scanResults[i] = nullptr;
        }
    }
    discardScan();
    return found;
}

void Mission::addStationAstronaut(const std::string& name, Priority priority, int hours) {
    station->addAstronaut(name, priority, hours);
}

void Mission::start(Spacecraft* chosenShip) {
    ship = chosenShip;
    ship->resetForMission();
    lastMessage = "Mission started. Choose your first move.";
}

void Mission::chooseRoute(RouteChoice choice) {
    route = choice;
    if (choice == ROUTE_MAIN) {
        lastMessage = "Main route chosen. A refuel depot waits near sector 5.";
    } else {
        lastMessage = "Shortcut chosen. It is short, but dangerous.";
    }
}

std::string Mission::getTitle() const { return title; }
std::string Mission::getDifficultyName() const { return difficultyName; }
double Mission::getMultiplier() const { return multiplier; }
int Mission::getDeadline() const { return deadline; }
int Mission::getCredits() const { return credits; }
int Mission::getRepairCost() const { return repairCost; }
int Mission::getRefuelCost() const { return refuelCost; }
int Mission::getDepotSupplies() const { return depotSupplies; }
int Mission::getRerouteExtraSectors() const { return mainLength - shortcutLength; }
int Mission::getMainLength() const { return mainLength; }
int Mission::getMainHazardChance() const { return mainHazardChance; }
int Mission::getShortcutLength() const { return shortcutLength; }
int Mission::getShortcutHazardChance() const { return shortcutHazardChance; }
RouteChoice Mission::getRoute() const { return route; }
int Mission::getPosition() const { return position; }
bool Mission::isReturning() const { return returning; }
int Mission::getTurn() const { return turn; }
MissionStatus Mission::getStatus() const { return status; }
std::string Mission::getEndReason() const { return endReason; }
std::string Mission::getLastMessage() const { return lastMessage; }
const SpaceStation* Mission::getStation() const { return station; }
const Spacecraft* Mission::getShip() const { return ship; }
const SpaceHazard* Mission::getPendingHazard() const { return pendingHazard; }
int Mission::getSavedCount() const { return savedCount; }
int Mission::getTurnsLeft() const { return turnsLeft; }
int Mission::getFuelLeft() const { return fuelLeft; }
int Mission::getOxygenLeft() const { return oxygenLeft; }
int Mission::getHullDamage() const { return hullDamage; }
int Mission::getScore() const { return score; }
int Mission::getObjectiveCount() const { return OBJECTIVE_COUNT; }

const Objective* Mission::getObjective(int index) const {
    if (index < 0 || index >= OBJECTIVE_COUNT) return nullptr;
    return &objectives[index];
}

bool Mission::hasScanResults() const {
    for (int i = 0; i < SCAN_RANGE; i++) {
        if (scanSectors[i] >= 0) return true;
    }
    return false;
}

int Mission::getScanSector(int slot) const {
    if (slot < 0 || slot >= SCAN_RANGE) return -1;
    return scanSectors[slot];
}

const SpaceHazard* Mission::getScanHazard(int slot) const {
    if (slot < 0 || slot >= SCAN_RANGE) return nullptr;
    return scanResults[slot];
}

bool Mission::isOver() const {
    return status != MISSION_IN_PROGRESS;
}

bool Mission::hasPendingHazard() const {
    return pendingHazard != nullptr;
}

std::string Mission::getRouteName() const {
    if (route == ROUTE_MAIN) return "Main route";
    if (route == ROUTE_SHORTCUT) return "Shortcut";
    return "No route yet";
}

std::string Mission::getStatusName() const {
    if (status == MISSION_FULL_SUCCESS) return "FULL SUCCESS";
    if (status == MISSION_PARTIAL_SUCCESS) return "PARTIAL SUCCESS";
    if (status == MISSION_FAILED) return "FAILED";
    return "IN PROGRESS";
}

int Mission::getRouteLength() const {
    if (route == ROUTE_MAIN) return mainLength;
    if (route == ROUTE_SHORTCUT) return shortcutLength;
    return 0;
}

int Mission::getRemainingDistance() const {
    if (returning) return position;
    return getRouteLength() - position;
}

bool Mission::isNearDepot() const {
    int difference = position - DEPOT_SECTOR;
    if (difference < 0) difference = -difference;
    return difference <= DEPOT_RANGE;
}

bool Mission::isNearDepotNow() const {
    return route == ROUTE_MAIN && isNearDepot();
}

bool Mission::canMove() const {
    if (isOver() || hasPendingHazard() || route == ROUTE_NONE) return false;
    if (getRemainingDistance() <= 0) return false;
    return ship->getFuel() >= ship->getFuelPerSector();
}

bool Mission::isStranded() const {
    if (getRemainingDistance() <= 0) return false;
    return ship->getFuel() < ship->getFuelPerSector() && !canRefuel();
}

bool Mission::canRepair() const {
    if (isOver() || hasPendingHazard()) return false;
    return credits >= repairCost && ship->getHull() < ship->getMaxHull();
}

bool Mission::canRefuel() const {
    if (isOver() || hasPendingHazard()) return false;
    if (!isNearDepotNow()) return false;
    return credits >= refuelCost && depotSupplies >= REFUEL_AMOUNT && ship->getFuel() < ship->getMaxFuel();
}

bool Mission::canUseAbility() const {
    if (isOver() || hasPendingHazard() || route == ROUTE_NONE) return false;
    if (!ship->canUseAbility()) return false;
    if (ship->abilityActsAsMove()) return canMove();
    return true;
}

bool Mission::canReroute() const {
    return hasPendingHazard() && route == ROUTE_SHORTCUT;
}

bool Mission::canAbort() const {
    return !isOver() && !hasPendingHazard() && route != ROUTE_NONE;
}

bool Mission::canDock() const {
    if (isOver() || hasPendingHazard() || route == ROUTE_NONE) return false;
    if (returning || position != getRouteLength()) return false;
    return station->countWaiting() > 0 && ship->getFreeSeats() > 0;
}

void Mission::doMove() {
    int wanted = ship->takeMoveDistance();
    int affordable = ship->getFuel() / ship->getFuelPerSector();
    int distance = wanted;
    if (affordable < distance) distance = affordable;
    if (getRemainingDistance() < distance) distance = getRemainingDistance();

    ship->useFuel(distance * ship->getFuelPerSector());
    if (returning) position = position - distance;
    else position = position + distance;
    lastMessage = "Moved " + std::to_string(distance) + " sectors.";

    if (ship->isScanCharged()) {
        ship->clearScan();
        SpaceHazard* found = takeScannedHazard(position);
        if (found != nullptr) {
            pendingHazard = found;
            lastMessage = lastMessage + " WARNING: " + pendingHazard->getName() + " ahead, as the scan showed!";
            return;
        }
        lastMessage = lastMessage + " The scanned sector was clear.";
        endTurn();
        return;
    }
    int chance = (route == ROUTE_MAIN) ? mainHazardChance : shortcutHazardChance;
    if (position > 0 && position < getRouteLength() && rand() % 100 < chance) {
        pendingHazard = HazardFactory::createRandomHazard();
        lastMessage = lastMessage + " WARNING: " + pendingHazard->getName() + " ahead!";
        return;
    }
    endTurn();
}

void Mission::moveShip() {
    if (!canMove()) return;
    doMove();
}

void Mission::useAbility() {
    if (!canUseAbility()) return;
    ship->useSpecialAbility();
    if (ship->abilityActsAsMove()) {
        doMove();
    } else {
        lastMessage = ship->getAbilityName() + " used.";
        if (ship->isScanCharged()) performScan();
        endTurn();
    }
}

void Mission::repairShip() {
    if (!canRepair()) return;
    credits = credits - repairCost;
    ship->repair();
    lastMessage = "Hull repaired by " + std::to_string(REPAIR_AMOUNT) + ".";
    endTurn();
}

void Mission::refuelShip() {
    if (!canRefuel()) return;
    credits = credits - refuelCost;
    depotSupplies = depotSupplies - REFUEL_AMOUNT;
    ship->refuel();
    lastMessage = "Fuel tanks filled by " + std::to_string(REFUEL_AMOUNT) + ".";
    endTurn();
}

void Mission::dockAstronauts(const int* indexes, int count) {
    if (!canDock()) return;
    int loaded = 0;
    for (int i = 0; i < count; i++) {
        Astronaut* astronaut = station->getAstronaut(indexes[i]);
        if (astronaut != nullptr && astronaut->isWaiting() && ship->getFreeSeats() > 0) {
            ship->addAstronaut(astronaut);
            astronaut->loadOnShip();
            loaded++;
        }
    }
    if (loaded == 0) return;
    returning = true;
    objectives[OBJECTIVE_DOCK].complete();
    lastMessage = std::to_string(loaded) + " astronaut(s) on board. Fly back to Base!";
    endTurn();
}

void Mission::resolveHazard(int choice) {
    if (pendingHazard == nullptr) return;
    if (choice == 2) {
        if (!canReroute()) return;

        int extra = getRerouteExtraSectors();
        route = ROUTE_MAIN;
        if (returning) position = position + extra;
        lastMessage = "You flew around it onto the main route: +" + std::to_string(extra) + " sectors.";
    } else if (choice == 0) {
        lastMessage = pendingHazard->brace(ship);
    } else {
        lastMessage = pendingHazard->dodge(ship);
    }
    delete pendingHazard;
    pendingHazard = nullptr;
    endTurn();
}

void Mission::abortMission() {
    if (!canAbort()) return;
    finishWithFailure("You aborted the mission.");
}

void Mission::endTurn() {
    ship->useOxygen(2 + ship->getAstronautCount());
    std::string lostText = station->tickOxygen();
    if (lostText != "") lastMessage = lastMessage + " " + lostText;
    updateObjectives();

    if (ship->getHull() <= 0) {
        finishWithFailure("The hull was destroyed.");
    } else if (ship->getOxygen() <= 0) {
        finishWithFailure("The ship ran out of oxygen.");
    } else if (returning && position == 0) {
        if (station->allHighPriorityAboard()) finishWithSuccess();
        else finishWithFailure("A HIGH priority astronaut was left behind.");
    } else if (ship->getFuel() <= 0 || isStranded()) {
        finishWithFailure("The ship ran out of fuel.");
    } else if (station->hasLostHighPriority()) {
        finishWithFailure("A HIGH priority astronaut was lost.");
    } else {
        turn = turn + 1;
        if (turn > deadline) finishWithFailure("Time ran out.");
    }
}

void Mission::finishWithSuccess() {
    updateObjectives();
    savedCount = ship->getAstronautCount();
    for (int i = 0; i < savedCount; i++) {
        ship->getAstronaut(i)->rescue();
    }
    turnsLeft = deadline - turn;
    fuelLeft = ship->getFuel();
    oxygenLeft = ship->getOxygen();
    hullDamage = ship->getMaxHull() - ship->getHull();

    int points = 100 * savedCount + fuelLeft + oxygenLeft + 5 * turnsLeft - 2 * hullDamage;
    if (points < 0) points = 0;
    score = (int)(points * multiplier + 0.5);

    if (savedCount == station->getAstronautCount()) {
        status = MISSION_FULL_SUCCESS;
        endReason = "Everyone came home safely!";
        objectives[OBJECTIVE_ALL].complete();
    } else {
        status = MISSION_PARTIAL_SUCCESS;
        endReason = "The HIGH priority astronauts are safe, but not everyone was saved.";
        objectives[OBJECTIVE_ALL].fail();
    }
    objectives[OBJECTIVE_DOCK].complete();
    objectives[OBJECTIVE_HIGH].complete();
    objectives[OBJECTIVE_RETURN].complete();
}

void Mission::finishWithFailure(const std::string& reason) {
    updateObjectives();
    for (int i = 0; i < OBJECTIVE_COUNT; i++) objectives[i].fail();
    status = MISSION_FAILED;
    endReason = reason;
    score = 0;
}
