#ifndef SCORERECORD_H
#define SCORERECORD_H

#include <string>

// Author: Ayesha Ghazi
class ScoreRecord {
private:
    std::string missionTitle;
    std::string shipName;
    std::string result;
    int score;

public:
    ScoreRecord();
    ScoreRecord(const std::string& title, const std::string& ship, const std::string& resultText, int points);

    std::string getMissionTitle() const;
    std::string getShipName() const;
    std::string getResult() const;
    int getScore() const;
    bool isSuccess() const;

    std::string toLine() const;
    bool fromLine(const std::string& line);

    bool operator<(const ScoreRecord& other) const;
    bool operator==(const ScoreRecord& other) const;
};

#endif
