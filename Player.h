#ifndef PLAYER_H
#define PLAYER_H

#include <string>

// One NBA player record. An empty teamName means the player is a free agent.
class Player {
public:
    Player(int id, std::string name, std::string position, int age,
           int overall, double salaryMillions, std::string teamName = "");

    int id() const { return id_; }
    const std::string& name() const { return name_; }
    const std::string& position() const { return position_; }
    int age() const { return age_; }
    int overall() const { return overall_; }
    double salary() const { return salaryMillions_; }
    const std::string& teamName() const { return teamName_; }

    void setTeamName(const std::string& teamName) { teamName_ = teamName; }
    bool isFreeAgent() const { return teamName_.empty(); }

    // True when every field holds a sensible value (positive ID, rating 0-99...).
    bool isValid() const;

    // Score used by FreeAgentHeap. Higher means a more attractive target:
    //   overall + 0.5 for each year under 30 - 0.3 for each $1M of salary
    double priorityScore() const;

    // One formatted line for console output.
    std::string summary() const;

private:
    int id_;
    std::string name_;
    std::string position_;
    int age_;
    int overall_;
    double salaryMillions_;
    std::string teamName_;
};

#endif
