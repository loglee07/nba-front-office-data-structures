#include "Player.h"

#include <algorithm>
#include <iomanip>
#include <sstream>
#include <utility>

Player::Player(int id, std::string name, std::string position, int age,
               int overall, double salaryMillions, std::string teamName)
    : id_(id),
      name_(std::move(name)),
      position_(std::move(position)),
      age_(age),
      overall_(overall),
      salaryMillions_(salaryMillions),
      teamName_(std::move(teamName)) {}

bool Player::isValid() const {
    return id_ > 0 && !name_.empty() && !position_.empty() && age_ > 0 &&
           overall_ >= 0 && overall_ <= 99 && salaryMillions_ >= 0.0;
}

double Player::priorityScore() const {
    const double youthBonus = 0.5 * std::max(0, 30 - age_);
    const double salaryPenalty = 0.3 * salaryMillions_;
    return overall_ + youthBonus - salaryPenalty;
}

std::string Player::summary() const {
    std::ostringstream out;
    out << "#" << id_ << " " << std::left << std::setw(17) << name_
        << std::setw(3) << position_ << " age " << age_ << "  OVR " << overall_
        << "  $" << std::fixed << std::setprecision(1) << salaryMillions_
        << "M  " << (isFreeAgent() ? "Free Agent" : teamName_);
    return out.str();
}
