#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

#include "Fleet.hpp"

void CheckEnd(std::istream& input) {
  std::string extra;
  if (input >> extra) {
    throw CommandError("too many arguments");
  }
}

template <typename T>
T ReadNumber(std::istream& input, const char* error) {
  std::string token;
  if (!(input >> token)) {
    throw CommandError(error);
  }

  std::istringstream number(token);
  T value{};
  if (!(number >> value) || !number.eof()) {
    throw CommandError(error);
  }
  return value;
}

std::string ReadId(std::istream& input) {
  std::string id;
  if (!(input >> id)) {
    throw CommandError("expected id");
  }
  return id;
}

std::unique_ptr<InventoryItem> ReadItem(std::istream& input) {
  std::string type;
  std::string id;
  std::string name;
  if (!(input >> type >> id >> name)) {
    throw CommandError("expected type, id and name");
  }

  if (type == "scooter" || type == "ebike") {
    double energy = ReadNumber<double>(input, "expected energy");
    int score = ReadNumber<int>(input, "expected score");
    CheckEnd(input);
    if (type == "scooter") {
      return std::make_unique<Scooter>(id, name, energy, score);
    }
    return std::make_unique<ElectricBike>(id, name, energy, score);
  }
  if (type == "bike") {
    int score = ReadNumber<int>(input, "expected score");
    CheckEnd(input);
    return std::make_unique<Bike>(id, name, score);
  }
  if (type == "dock") {
    double energy = ReadNumber<double>(input, "expected energy");
    CheckEnd(input);
    return std::make_unique<Dock>(id, name, energy);
  }
  if (type == "helmet") {
    CheckEnd(input);
    return std::make_unique<Helmet>(id, name);
  }
  if (type == "lock") {
    CheckEnd(input);
    return std::make_unique<Lock>(id, name);
  }
  throw CommandError("unknown item type");
}

int ReadNoviceScore(std::istream& input) {
  input >> std::ws;
  if (input.eof()) {
    return cDefaultNoviceScore;
  }
  int score = ReadNumber<int>(input, "expected score");
  CheckEnd(input);
  CheckScore(score);
  return score;
}

bool RunCommand(const std::string& line, Fleet& fleet) {
  std::istringstream input(line);
  std::string command;
  if (!(input >> command)) {
    return true;
  }

  if (command == "add") {
    fleet.Add(ReadItem(input));
  } else if (command == "list") {
    CheckEnd(input);
    fleet.List(std::cout);
  } else if (command == "energy" || command == "report") {
    CheckEnd(input);
    if (command == "report") {
      std::cout << fleet.Size() << ' ';
    }
    std::cout << fleet.TotalEnergy() << '\n';
  } else if (command == "novice") {
    fleet.ListNovice(std::cout, ReadNoviceScore(input));
  } else if (command == "count_novice") {
    std::cout << fleet.CountNovice(ReadNoviceScore(input)) << '\n';
  } else if (command == "focus" || command == "remove") {
    std::string id = ReadId(input);
    CheckEnd(input);
    if (command == "focus") {
      fleet.Focus(id);
    } else {
      fleet.Remove(id);
    }
  } else if (command == "show_focus") {
    CheckEnd(input);
    fleet.ShowFocus(std::cout);
  } else if (command == "quit") {
    CheckEnd(input);
    return false;
  } else {
    throw CommandError("unknown command");
  }
  return true;
}

int main() {
  Fleet fleet;
  std::cout << std::fixed << std::setprecision(1);

  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      if (!RunCommand(line, fleet)) {
        break;
      }
    } catch (const FleetError& error) {
      std::cout << "error: " << error.what() << '\n';
    }
  }
}
