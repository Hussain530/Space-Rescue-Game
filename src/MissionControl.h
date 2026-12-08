#ifndef MISSIONCONTROL_H
#define MISSIONCONTROL_H

#include <string>
#include "Spacecraft.h"
#include "Mission.h"
#include "ScoreRecord.h"

const int MAX_RECORDS = 50;

enum ConfirmAction { ACTION_NONE, ACTION_REPAIR, ACTION_REFUEL, ACTION_ABORT };

// Author: Ayesha Ghazi, Hussain Tafazzul
class MissionControl {
private:
    Spacecraft* fleet[3];
    int fleetSize;
    Mission* mission;
    Spacecraft* currentShip;
    int selectedMission;
    std::string logFileName;
    ScoreRecord records[MAX_RECORDS];
    int recordCount;
    int bestScores[MISSION_COUNT];
    ConfirmAction pendingAction;

    void deleteMission();
    void loadRecords();
    void addRecord(const ScoreRecord& record);

public:
    MissionControl();
    MissionControl(const std::string& fileName);
    ~MissionControl();
    MissionControl(const MissionControl& other) = delete;
    MissionControl& operator=(const MissionControl& other) = delete;

    int getFleetSize() const;
    const Spacecraft* getShip(int index) const;

    int getMissionCount() const;
    bool isMissionUnlocked(int index) const;
    int getBestScore(const std::string& missionTitle) const;
    int getBestScore() const;
    bool hasNextMission() const;

    void startMission(int index);
    bool assignShip(int shipIndex);
    int getSelectedMission() const;
    Mission* getMission();
    const Mission* getMission() const;

    bool saveRecord();
    int getRecordCount() const;
    const ScoreRecord* getRecord(int index) const;
    void setPendingAction(ConfirmAction action);
    ConfirmAction getPendingAction() const;
};

#endif
