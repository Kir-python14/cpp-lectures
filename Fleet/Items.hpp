#pragma once

#include <cctype>
#include <cmath>
#include <string>

#include "Inventory.hpp"

inline constexpr int cMaxScore = 10;
inline constexpr int cDefaultNoviceScore = 6;

inline void CheckScore(int score) {
  if (score < 1 || score > cMaxScore) {
    throw CommandError("score must be between 1 and 10");
  }
}

inline void CheckEnergy(double energy) {
  if (!std::isfinite(energy) || energy < 0.0) {
    throw CommandError("energy must be a finite non-negative number");
  }
}

class Transport : public NamedItem {
 public:
  bool IsForNovice(int min_score) const override {
    return score_ >= min_score;
  }

  void Inspect() const {
    std::string lower_name = Name();
    for (char& letter : lower_name) {
      auto symbol = static_cast<unsigned char>(letter);
      letter = static_cast<char>(std::tolower(symbol));
    }
    if (lower_name.find("broken") != std::string::npos) {
      throw InspectionError();
    }
  }

 protected:
  Transport(const std::string& id, const std::string& name, int score)
      : NamedItem(id, name), score_(score) {
    CheckScore(score);
  }

 private:
  int score_;
};

class Scooter : public Transport, public EnergyConsumer {
 public:
  Scooter(const std::string& id, const std::string& name, double energy,
          int score)
      : Transport(id, name, score), energy_(energy) {
    CheckEnergy(energy);
  }

  double DailyEnergy() const override {
    return energy_;
  }

 private:
  double energy_;
};

class Bike : public Transport {
 public:
  Bike(const std::string& id, const std::string& name, int score)
      : Transport(id, name, score) {}
};

class ElectricBike : public Bike, public EnergyConsumer {
 public:
  ElectricBike(const std::string& id, const std::string& name, double energy,
               int score)
      : Bike(id, name, score), energy_(energy) {
    CheckEnergy(energy);
  }

  double DailyEnergy() const override {
    return energy_;
  }

 private:
  double energy_;
};

class Helmet : public NamedItem {
 public:
  Helmet(const std::string& id, const std::string& name)
      : NamedItem(id, name) {}
};

class Dock : public NamedItem, public EnergyConsumer {
 public:
  Dock(const std::string& id, const std::string& name, double energy)
      : NamedItem(id, name), energy_(energy) {
    CheckEnergy(energy);
  }

  double DailyEnergy() const override {
    return energy_;
  }

 private:
  double energy_;
};

class Lock : public NamedItem {
 public:
  Lock(const std::string& id, const std::string& name) : NamedItem(id, name) {}
};
