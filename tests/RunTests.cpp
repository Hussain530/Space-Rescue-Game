#include <iostream>
#include <sstream>
#include <fstream>
#include <cstdio>
#include <cstdlib>
#include <string>
#include "../src/Astronaut.h"
#include "../src/SpaceStation.h"
#include "../src/Spacecraft.h"
#include "../src/RescueShip.h"
#include "../src/CargoShip.h"
#include "../src/ExplorerShip.h"
#include "../src/SpacecraftFactory.h"
#include "../src/SpaceHazard.h"
#include "../src/AsteroidField.h"
#include "../src/SolarFlare.h"
#include "../src/DebrisStorm.h"
#include "../src/SystemMalfunction.h"
#include "../src/HazardFactory.h"
#include "../src/Objective.h"
#include "../src/Mission.h"
#include "../src/MissionFactory.h"
#include "../src/ScoreRecord.h"
#include "../src/MissionControl.h"

int failures = 0;
int checks = 0;

void check(bool condition, const std::string& name) {
    checks++;
    if (!condition) {
        std::cout << "FAIL: " << name << std::endl;
        failures++;
    }
}

void testAstronaut() {
    Astronaut a("Ana", PRIORITY_HIGH, 3);
    check(a.getName() == "Ana" && a.isHighPriority() && a.isWaiting(), "astronaut starts waiting");
    a.loseOneHour();
    a.loseOneHour();
    check(a.getOxygenHours() == 1 && a.isWaiting(), "oxygen counts down");
    a.loseOneHour();
    check(a.getStatus() == STATUS_LOST, "astronaut is lost at 0 hours");
    Astronaut b("Ben", PRIORITY_LOW, 5);
    b.loadOnShip();
    check(b.getStatus() == STATUS_ABOARD, "loaded astronaut is aboard");
    b.rescue();
    check(b.getStatus() == STATUS_RESCUED, "rescued status");
    Astronaut c("Ana", PRIORITY_HIGH, 9);
    check(a == c && !(a == b), "astronaut operator==");
    std::ostringstream text;
    text << a;
    check(text.str().find("Ana") != std::string::npos, "astronaut operator<<");
}

void testStation() {
    SpaceStation station("S");
    station.addAstronaut("A", PRIORITY_HIGH, 2);
    station.addAstronaut(Astronaut("B", PRIORITY_LOW, 4));
    check(station.getAstronautCount() == 2 && station.countWaiting() == 2, "station holds astronauts");
    station.tickOxygen();
    station.tickOxygen();
    check(station.hasLostHighPriority(), "high priority astronaut lost after air runs out");
    check(station.getAstronaut(5) == nullptr, "bad index gives nullptr");
    for (int i = 0; i < 10; i++) station.addAstronaut("X", PRIORITY_LOW, 9);
    check(station.getAstronautCount() == MAX_ASTRONAUTS, "station capacity");
}

void testStationCopy() {
    SpaceStation original("Original");
    original.addAstronaut("A", PRIORITY_HIGH, 5);
    original.addAstronaut("B", PRIORITY_LOW, 6);
    SpaceStation copy(original);
    check(copy.getName() == "Original" && copy.getAstronautCount() == 2, "copy constructor copies name and count");
    check(copy.getAstronaut(0) != original.getAstronaut(0), "copy has its own astronaut objects");
    copy.getAstronaut(0)->loadOnShip();
    check(original.getAstronaut(0)->isWaiting(), "changing the copy leaves the original alone");
    copy.tickOxygen();
    check(original.getAstronaut(1)->getOxygenHours() == 6, "air ticks on the copy only");

    SpaceStation other("Other");
    other.addAstronaut("X", PRIORITY_MEDIUM, 3);
    other = original;
    check(other.getName() == "Original" && other.getAstronautCount() == 2, "assignment copies name and count");
    check(other.getAstronaut(0) != original.getAstronaut(0), "assignment gives its own astronaut objects");
    other.getAstronaut(1)->rescue();
    check(original.getAstronaut(1)->isWaiting(), "changing the assigned station leaves the original alone");
    other = other;
    check(other.getAstronautCount() == 2 && other.getAstronaut(0) != nullptr, "self assignment is safe");
}

void testShips() {
    Spacecraft* rescue = SpacecraftFactory::createShip(0);
    Spacecraft* cargo = SpacecraftFactory::createShip(1);
    Spacecraft* explorer = SpacecraftFactory::createShip(2);
    check(rescue->getTypeName() == "Rescue" && cargo->getTypeName() == "Cargo" && explorer->getTypeName() == "Explorer", "factory types");
    check(rescue->getSeats() == 4 && cargo->getSeats() == 2 && explorer->getSeats() == 3, "seat counts");
    check(rescue->takeMoveDistance() == 4, "rescue speed");
    rescue->useSpecialAbility();
    check(rescue->takeMoveDistance() == 8 && rescue->takeMoveDistance() == 4, "emergency burn doubles one move");
    cargo->damageHull(60);
    int before = cargo->getHull();
    cargo->useSpecialAbility();
    check(cargo->getHull() > before, "field repair restores hull");
    explorer->useSpecialAbility();
    check(explorer->isScanCharged(), "deep scan charges");
    explorer->clearScan();
    check(!explorer->isScanCharged(), "scan cleared");
    int shipsBefore = Spacecraft::getShipsCreated();
    Spacecraft* extra = SpacecraftFactory::createShip(0);
    check(Spacecraft::getShipsCreated() == shipsBefore + 1, "static ship counter");
    rescue->useFuel(1000);
    check(rescue->getFuel() == 0, "fuel never negative");
    rescue->refuel(25);
    check(rescue->getFuel() == 25, "refuel(int) overload");
    rescue->refuel();
    check(rescue->getFuel() == 55, "refuel() overload");
    rescue->damageHull(1000);
    check(rescue->getHull() == 0, "hull never negative");
    rescue->repair();
    check(rescue->getHull() == REPAIR_AMOUNT, "repair() overload");
    Astronaut people[5];
    for (int i = 0; i < 5; i++) cargo->addAstronaut(&people[i]);
    check(cargo->getAstronautCount() == 2, "seat limit is respected");
    cargo->clearAstronauts();
    delete rescue;
    delete cargo;
    delete explorer;
    delete extra;
}

void testHazards() {
    int created = SpaceHazard::getHazardsCreated();
    SpaceHazard* hazards[4] = { new AsteroidField(), new SolarFlare(), new DebrisStorm(), new SystemMalfunction() };
    check(SpaceHazard::getHazardsCreated() == created + 4, "static hazard counter");
    for (int i = 0; i < 4; i++) {
        check(hazards[i]->getName() != "" && hazards[i]->getBraceText() != "" && hazards[i]->getDodgeText() != "", "hazard texts");
        check(hazards[i]->getSeverity() >= 1 && hazards[i]->getSeverity() <= 3, "hazard severity range");
        Spacecraft* ship = SpacecraftFactory::createShip(0);
        int hull = ship->getHull();
        int fuel = ship->getFuel();
        int oxygen = ship->getOxygen();
        hazards[i]->brace(ship);
        check(ship->getHull() < hull || ship->getOxygen() < oxygen, "brace costs something");
        ship->resetForMission();
        hazards[i]->dodge(ship);
        check(ship->getFuel() < fuel || ship->getHull() < hull, "dodge costs something");
        delete ship;
        delete hazards[i];
    }
    bool seen[4] = { false, false, false, false };
    for (int i = 0; i < 400; i++) {
        SpaceHazard* hazard = HazardFactory::createRandomHazard();
        std::string name = hazard->getName();
        if (name == "ASTEROID FIELD") seen[0] = true;
        if (name == "SOLAR FLARE") seen[1] = true;
        if (name == "DEBRIS STORM") seen[2] = true;
        if (name == "SYSTEM MALFUNCTION") seen[3] = true;
        delete hazard;
    }
    check(seen[0] && seen[1] && seen[2] && seen[3], "factory makes all four hazards");
}

void testObjective() {
    Objective o("Goal");
    check(o.getState() == OBJECTIVE_PENDING && o.getMarker() == "[ ]", "objective starts pending");
    o.complete();
    check(o.isDone() && o.getMarker() == "[x]", "objective completes");
    o.fail();
    check(o.isDone(), "a finished objective cannot fail");
    Objective p("Other");
    p.fail();
    check(p.isFailed() && p.getMarker() == "[!]", "objective fails");
    p.complete();
    check(p.isFailed(), "a failed objective cannot complete");
}

Mission* startMission(MissionControl& control, int missionIndex, int shipIndex, RouteChoice route) {
    control.startMission(missionIndex);
    control.assignShip(shipIndex);
    Mission* mission = control.getMission();
    mission->chooseRoute(route);
    return mission;
}

void testAbort() {
    std::remove("test_abort_log.txt");
    MissionControl control("test_abort_log.txt");
    Mission* mission = startMission(control, 0, 0, ROUTE_MAIN);
    check(mission->canAbort(), "can abort during the turn loop");
    mission->abortMission();
    check(mission->getStatus() == MISSION_FAILED && mission->getScore() == 0, "abort fails the mission with score 0");
    check(mission->getEndReason() == "You aborted the mission.", "abort reason");
    check(!mission->canAbort(), "cannot abort a finished mission");
    bool anyFailed = false;
    for (int i = 0; i < mission->getObjectiveCount(); i++) {
        check(!mission->getObjective(i)->isDone(), "no objective is done after an early abort");
        if (mission->getObjective(i)->isFailed()) anyFailed = true;
    }
    check(anyFailed, "objectives are marked failed after abort");
    control.saveRecord();
    check(control.getRecordCount() == 1, "aborted mission is logged");
    std::remove("test_abort_log.txt");
}

void testScan() {
    std::remove("test_scan_log.txt");
    MissionControl control("test_scan_log.txt");
    srand(11);
    int hazardsSeen = 0;
    int clearSeen = 0;
    for (int round = 0; round < 60; round++) {
        Mission* mission = startMission(control, 0, 2, ROUTE_SHORTCUT);
        check(!mission->hasScanResults(), "no scan results before the ability");
        check(mission->canUseAbility(), "explorer can scan");
        mission->useAbility();
        check(mission->hasScanResults(), "scan produces results");
        int slotsWithHazard = 0;
        for (int i = 0; i < SCAN_RANGE; i++) {
            if (mission->getScanSector(i) >= 0 && mission->getScanHazard(i) != nullptr) slotsWithHazard++;
        }
        check(mission->getLastMessage().find("Deep Scan") != std::string::npos, "scan report is shown");
        mission->moveShip();
        int arrival = mission->getPosition();
        if (mission->hasPendingHazard()) hazardsSeen++;
        else clearSeen++;
        check(!mission->hasScanResults(), "scan results are used up by the move");
        check(arrival > 0, "ship moved");
        check(slotsWithHazard >= 0, "scan slots counted");
    }
    check(hazardsSeen > 0 && clearSeen > 0, "scanned hazards sometimes appear and sometimes do not");
    std::remove("test_scan_log.txt");
}

void testScanMatchesMove() {
    std::remove("test_scan2_log.txt");
    MissionControl control("test_scan2_log.txt");
    srand(23);
    int agree = 0;
    int total = 0;
    for (int round = 0; round < 80; round++) {
        Mission* mission = startMission(control, 0, 2, ROUTE_SHORTCUT);
        mission->useAbility();
        int arrivalSector = mission->getPosition() + mission->getShip()->getSpeed();
        bool predicted = false;
        std::string predictedName = "";
        for (int i = 0; i < SCAN_RANGE; i++) {
            if (mission->getScanSector(i) == arrivalSector && mission->getScanHazard(i) != nullptr) {
                predicted = true;
                predictedName = mission->getScanHazard(i)->getName();
            }
        }
        mission->moveShip();
        bool happened = mission->hasPendingHazard();
        total++;
        if (predicted == happened && (!happened || mission->getPendingHazard()->getName() == predictedName)) agree++;
    }
    check(agree == total, "the hazard that the scan shows is the hazard that appears");
    std::remove("test_scan2_log.txt");
}

int playBot(MissionControl& control, int missionIndex, int shipIndex, RouteChoice route, bool smart) {
    Mission* mission = startMission(control, missionIndex, shipIndex, route);
    int guard = 0;
    while (!mission->isOver() && guard < 400) {
        guard++;
        const Spacecraft* ship = mission->getShip();
        if (mission->hasPendingHazard()) {
            int choice = smart ? 1 : rand() % 3;
            if (smart && ship->getFuel() < 30) choice = 0;
            if (choice == 2 && !mission->canReroute()) choice = 1;
            mission->resolveHazard(choice);
            continue;
        }
        if (mission->canDock()) {
            int picks[6];
            int count = 0;
            for (int pass = 0; pass < 3; pass++) {
                for (int i = 0; i < mission->getStation()->getAstronautCount(); i++) {
                    const Astronaut* a = mission->getStation()->getAstronaut(i);
                    Priority want = (pass == 0) ? PRIORITY_HIGH : ((pass == 1) ? PRIORITY_MEDIUM : PRIORITY_LOW);
                    if (a->isWaiting() && a->getPriority() == want && count < ship->getFreeSeats()) {
                        picks[count] = i;
                        count++;
                    }
                }
            }
            mission->dockAstronauts(picks, count);
            continue;
        }
        if (!smart && rand() % 40 == 0 && mission->canAbort()) {
            mission->abortMission();
            continue;
        }
        if (!smart) {
            int r = rand() % 8;
            if (r == 0 && mission->canRepair()) mission->repairShip();
            else if (r == 1 && mission->canRefuel()) mission->refuelShip();
            else if (r == 2 && mission->canUseAbility()) mission->useAbility();
            else if (mission->canMove()) mission->moveShip();
            else if (mission->canRefuel()) mission->refuelShip();
            else if (mission->canRepair()) mission->repairShip();
            else if (mission->canUseAbility()) mission->useAbility();
            else break;
            continue;
        }
        if (mission->canRefuel() && ship->getFuel() + REFUEL_AMOUNT <= ship->getMaxFuel() + 10) {
            mission->refuelShip();
        } else if (mission->canRepair() && ship->getHull() * 2 < ship->getMaxHull()) {
            mission->repairShip();
        } else if (mission->canUseAbility() && ship->getTypeName() == "Explorer" && rand() % 2 == 0) {
            mission->useAbility();
        } else if (mission->canMove()) {
            mission->moveShip();
        } else if (mission->canRepair()) {
            mission->repairShip();
        } else if (mission->canRefuel()) {
            mission->refuelShip();
        } else {
            break;
        }
    }
    check(mission->isOver(), "every game ends");
    const Spacecraft* ship = mission->getShip();
    check(ship->getFuel() >= 0 && ship->getFuel() <= ship->getMaxFuel(), "fuel stays in range");
    check(ship->getHull() >= 0 && ship->getHull() <= ship->getMaxHull(), "hull stays in range");
    check(ship->getOxygen() >= 0, "oxygen never negative");
    check(mission->getDepotSupplies() >= 0, "depot supplies never negative");
    check(mission->getSavedCount() <= ship->getSeats(), "never saves more than the seats");
    if (mission->getStatus() == MISSION_FAILED) {
        check(mission->getScore() == 0, "failed missions score 0");
        for (int i = 0; i < mission->getObjectiveCount(); i++) {
            check(mission->getObjective(i)->getState() != OBJECTIVE_PENDING || mission->getObjective(i)->isDone(), "no pending objective after failure");
        }
    } else {
        int points = 100 * mission->getSavedCount() + mission->getFuelLeft() + mission->getOxygenLeft()
                     + 5 * mission->getTurnsLeft() - 2 * mission->getHullDamage();
        if (points < 0) points = 0;
        check(mission->getScore() == (int)(points * mission->getMultiplier() + 0.5), "score follows the formula");
        check(mission->getObjective(OBJECTIVE_DOCK)->isDone() && mission->getObjective(OBJECTIVE_HIGH)->isDone()
              && mission->getObjective(OBJECTIVE_RETURN)->isDone(), "success completes dock, high priority and return objectives");
        if (mission->getStatus() == MISSION_FULL_SUCCESS) {
            check(mission->getObjective(OBJECTIVE_ALL)->isDone(), "full success completes every objective");
        } else {
            check(mission->getObjective(OBJECTIVE_ALL)->isFailed(), "partial success fails the bring-everyone objective");
        }
    }
    for (int i = 0; i < mission->getObjectiveCount(); i++) {
        check(mission->getObjective(i)->getState() != OBJECTIVE_PENDING, "no objective stays pending at the end");
    }
    control.saveRecord();
    return (int)mission->getStatus();
}

void testBots() {
    std::remove("test_bot_log.txt");
    srand(5);
    const char* shipNames[3] = { "Rescue  ", "Cargo   ", "Explorer" };
    for (int missionIndex = 0; missionIndex < 3; missionIndex++) {
        if (missionIndex == 1) {
            std::ofstream file("test_bot_log.txt", std::ios::app);
            file << "Station K-17|Rescue Ship|FULL SUCCESS|300" << std::endl;
        }
        if (missionIndex == 2) {
            std::ofstream file("test_bot_log.txt", std::ios::app);
            file << "Orbital Lab Theta|Rescue Ship|FULL SUCCESS|400" << std::endl;
        }
        MissionControl control("test_bot_log.txt");
        check(control.isMissionUnlocked(missionIndex), "mission unlocked through the log");
        for (int shipIndex = 0; shipIndex < 3; shipIndex++) {
            for (int routeIndex = 0; routeIndex < 2; routeIndex++) {
                int wins = 0;
                int games = 150;
                for (int k = 0; k < games; k++) {
                    int status = playBot(control, missionIndex, shipIndex, routeIndex == 0 ? ROUTE_MAIN : ROUTE_SHORTCUT, true);
                    if (status == MISSION_FULL_SUCCESS || status == MISSION_PARTIAL_SUCCESS) wins++;
                }
                std::cout << "  mission " << missionIndex + 1 << "  " << shipNames[shipIndex] << "  "
                          << (routeIndex == 0 ? "main    " : "shortcut") << "  smart bot wins " << 100 * wins / games << "%" << std::endl;
            }
        }
        for (int k = 0; k < 300; k++) {
            playBot(control, missionIndex, k % 3, (k / 3) % 2 == 0 ? ROUTE_MAIN : ROUTE_SHORTCUT, false);
        }
    }
    std::remove("test_bot_log.txt");
}

void testRecords() {
    std::remove("test_records_log.txt");
    {
        std::ofstream file("test_records_log.txt");
        file << "Station K-17|Rescue Ship|FULL SUCCESS|199" << std::endl;
        file << "Station K-17|Cargo Ship|FAILED|0" << std::endl;
        file << "broken line" << std::endl;
    }
    MissionControl first("test_records_log.txt");
    check(first.getRecordCount() == 2, "broken log line is skipped");
    check(!first.isMissionUnlocked(1), "199 points do not unlock mission 2");
    {
        std::ofstream file("test_records_log.txt", std::ios::app);
        file << "Station K-17|Rescue Ship|PARTIAL SUCCESS|200" << std::endl;
    }
    MissionControl second("test_records_log.txt");
    check(second.isMissionUnlocked(1) && !second.isMissionUnlocked(2), "200 points unlock mission 2 only");
    check(second.getBestScore("Station K-17") == 200 && second.getBestScore() == 200, "best score");
    {
        std::ofstream file("test_records_log.txt", std::ios::app);
        file << "Station K-17|Rescue Ship|FAILED|999" << std::endl;
    }
    MissionControl third("test_records_log.txt");
    check(third.getBestScore("Station K-17") == 200, "failed runs never count as best score");
    third.setPendingAction(ACTION_ABORT);
    check(third.getPendingAction() == ACTION_ABORT, "pending confirm action is stored");
    ScoreRecord a("A", "S", "FAILED", 5);
    ScoreRecord b("A", "S", "FAILED", 5);
    ScoreRecord c("B", "S", "FULL SUCCESS", 9);
    check(a == b && !(a == c) && a < c, "score record operators");
    ScoreRecord parsed;
    check(parsed.fromLine(c.toLine()) && parsed == c, "score record line round trip");
    std::remove("test_records_log.txt");
}

void testMissions() {
    check(MissionFactory::getMissionCount() == 3, "three missions");
    for (int i = 0; i < 3; i++) {
        Mission* mission = MissionFactory::createMission(i);
        check(mission != nullptr && mission->getStation()->getAstronautCount() >= 2
              && mission->getStation()->getAstronautCount() <= 5, "each mission has 2 to 5 astronauts");
        check(mission->getObjectiveCount() == OBJECTIVE_COUNT, "each mission has objectives");
        delete mission;
    }
    check(MissionFactory::createMission(7) == nullptr, "bad mission index gives nullptr");
}

int main() {
    srand(1);
    testAstronaut();
    testStation();
    testStationCopy();
    testShips();
    testHazards();
    testObjective();
    testMissions();
    testAbort();
    testScan();
    testScanMatchesMove();
    testRecords();
    testBots();
    std::cout << checks << " checks, " << failures << " failures" << std::endl;
    if (failures == 0) std::cout << "ALL TESTS PASSED" << std::endl;
    return failures == 0 ? 0 : 1;
}
