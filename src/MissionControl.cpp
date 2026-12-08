#include "MissionControl.h"
#include "SpacecraftFactory.h"
#include "MissionFactory.h"
#include <fstream>

// Author: Ayesha Ghazi, Hussain Tafazzul

MissionControl::MissionControl()
    : fleetSize(0), mission(nullptr), currentShip(nullptr), selectedMission(0),
      logFileName("mission_log.txt"), recordCount(0), pendingAction(ACTION_NONE) {
    for (int i = 0; i < MISSION_COUNT; i++) bestScores[i] = 0;
    for (int i = 0; i < SpacecraftFactory::getShipTypeCount(); i++) {
        fleet[fleetSize] = SpacecraftFactory::createShip(i);
        fleetSize++;
    }
    loadRecords();
}

MissionControl::MissionControl(const std::string& fileName)
    : fleetSize(0), mission(nullptr), currentShip(nullptr), selectedMission(0),
      logFileName(fileName), recordCount(0), pendingAction(ACTION_NONE) {
    for (int i = 0; i < MISSION_COUNT; i++) bestScores[i] = 0;
    for (int i = 0; i < SpacecraftFactory::getShipTypeCount(); i++) {
        fleet[fleetSize] = SpacecraftFactory::createShip(i);
        fleetSize++;
    }
    loadRecords();
}

MissionControl::~MissionControl() {
    deleteMission();
    for (int i = 0; i < fleetSize; i++) {
        delete fleet[i];
    }
}

void MissionControl::deleteMission() {

    if (currentShip != nullptr) currentShip->clearAstronauts();
    delete mission;
    mission = nullptr;
}

void MissionControl::loadRecords() {
    std::ifstream file(logFileName.c_str());
    if (!file) return;
    std::string line;
    while (std::getline(file, line)) {
        ScoreRecord record;
        if (record.fromLine(line)) {
            addRecord(record);
        }
    }
}

void MissionControl::addRecord(const ScoreRecord& record) {

    if (recordCount < MAX_RECORDS) {
        records[recordCount] = record;
        recordCount++;
    } else {
        for (int i = 1; i < MAX_RECORDS; i++) records[i - 1] = records[i];
        records[MAX_RECORDS - 1] = record;
    }

    if (record.isSuccess()) {
        for (int i = 0; i < MISSION_COUNT; i++) {
            if (record.getMissionTitle() == MissionFactory::getTitle(i) && bestScores[i] < record.getScore()) {
                bestScores[i] = record.getScore();
            }
        }
    }
}

int MissionControl::getFleetSize() const { return fleetSize; }

const Spacecraft* MissionControl::getShip(int index) const {
    if (index < 0 || index >= fleetSize) return nullptr;
    return fleet[index];
}

int MissionControl::getMissionCount() const {
    return MissionFactory::getMissionCount();
}

int MissionControl::getBestScore(const std::string& missionTitle) const {
    for (int i = 0; i < MISSION_COUNT; i++) {
        if (MissionFactory::getTitle(i) == missionTitle) return bestScores[i];
    }
    return 0;
}

int MissionControl::getBestScore() const {
    int best = 0;
    for (int i = 0; i < MISSION_COUNT; i++) {
        if (bestScores[i] > best) best = bestScores[i];
    }
    return best;
}

bool MissionControl::isMissionUnlocked(int index) const {
    if (index <= 0) return true;
    if (index >= getMissionCount()) return false;

    return getBestScore(MissionFactory::getTitle(index - 1)) >= MissionFactory::getUnlockScore(index);
}

bool MissionControl::hasNextMission() const {
    return isMissionUnlocked(selectedMission + 1);
}

void MissionControl::startMission(int index) {
    if (!isMissionUnlocked(index)) return;
    deleteMission();
    selectedMission = index;
    mission = MissionFactory::createMission(index);
}

bool MissionControl::assignShip(int shipIndex) {
    if (mission == nullptr || shipIndex < 0 || shipIndex >= fleetSize) return false;
    currentShip = fleet[shipIndex];
    mission->start(currentShip);
    return true;
}

int MissionControl::getSelectedMission() const { return selectedMission; }
Mission* MissionControl::getMission() { return mission; }
const Mission* MissionControl::getMission() const { return mission; }

bool MissionControl::saveRecord() {
    if (mission == nullptr || currentShip == nullptr) return false;
    ScoreRecord record(mission->getTitle(), currentShip->getName(), mission->getStatusName(), mission->getScore());

    addRecord(record);

    std::ofstream file(logFileName.c_str(), std::ios::app);
    if (!file) return false;
    file << record.toLine() << std::endl;
    return true;
}

int MissionControl::getRecordCount() const { return recordCount; }

const ScoreRecord* MissionControl::getRecord(int index) const {
    if (index < 0 || index >= recordCount) return nullptr;
    return &records[index];
}

void MissionControl::setPendingAction(ConfirmAction action) {
    pendingAction = action;
}

ConfirmAction MissionControl::getPendingAction() const {
    return pendingAction;
}
