#include "ScoreRecord.h"
#include <cstdlib>

// Author: Ayesha Ghazi

ScoreRecord::ScoreRecord() : missionTitle(""), shipName(""), result("FAILED"), score(0) {
}

ScoreRecord::ScoreRecord(const std::string& title, const std::string& ship,
                         const std::string& resultText, int points)
    : missionTitle(title), shipName(ship), result(resultText), score(points) {
}

std::string ScoreRecord::getMissionTitle() const { return missionTitle; }
std::string ScoreRecord::getShipName() const { return shipName; }
std::string ScoreRecord::getResult() const { return result; }
int ScoreRecord::getScore() const { return score; }

bool ScoreRecord::isSuccess() const {
    return result != "FAILED";
}

std::string ScoreRecord::toLine() const {
    return missionTitle + "|" + shipName + "|" + result + "|" + std::to_string(score);
}

bool ScoreRecord::fromLine(const std::string& line) {

    std::string parts[4];
    int partCount = 0;
    std::string current = "";
    for (int i = 0; i < (int)line.size(); i++) {
        if (line[i] == '|' && partCount < 3) {
            parts[partCount] = current;
            partCount++;
            current = "";
        } else {
            current = current + line[i];
        }
    }
    parts[partCount] = current;
    if (partCount != 3 || parts[3] == "") return false;

    missionTitle = parts[0];
    shipName = parts[1];
    result = parts[2];
    score = atoi(parts[3].c_str());
    return true;
}

bool ScoreRecord::operator<(const ScoreRecord& other) const {
    return score < other.score;
}

bool ScoreRecord::operator==(const ScoreRecord& other) const {
    return missionTitle == other.missionTitle && shipName == other.shipName
           && result == other.result && score == other.score;
}
