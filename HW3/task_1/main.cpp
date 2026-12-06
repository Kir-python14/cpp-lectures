// Команда avg печатает средний балл с одним знаком после запятой.
// Для пустого журнала avg бросает StateError: journal is empty.

#include <exception>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class LabError : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

class ParseError : public LabError {
 public:
  using LabError::LabError;
};

class RangeError : public LabError {
 public:
  using LabError::LabError;
};

class StateError : public LabError {
 public:
  using LabError::LabError;
};

struct LabRecord {
  int id;
  int score;
};

template <typename... Args>
void ReadArguments(std::istringstream& input, Args&... arguments) {
  std::string extra;
  if (!(input >> ... >> arguments) || (input >> extra)) {
    throw ParseError("invalid arguments");
  }
}

void Add(std::vector<LabRecord>& journal, int id, int score) {
  const int cMaxScore = 10;
  if (score < 0 || score > cMaxScore) {
    throw RangeError("score out of range");
  }
  journal.push_back({id, score});
}

void Undo(std::vector<LabRecord>& journal) {
  if (journal.empty()) {
    throw StateError("nothing to undo");
  }
  journal.pop_back();
}

void Print(const std::vector<LabRecord>& journal) {
  if (journal.empty()) {
    std::cout << "(empty)\n";
    return;
  }
  bool first = true;
  for (const LabRecord& record : journal) {
    if (!first) {
      std::cout << ' ';
    }
    std::cout << record.id << ':' << record.score;
    first = false;
  }
  std::cout << '\n';
}

double Average(const std::vector<LabRecord>& journal) {
  if (journal.empty()) {
    throw StateError("journal is empty");
  }
  double sum = 0;
  for (const LabRecord& record : journal) {
    sum += record.score;
  }
  return sum / static_cast<double>(journal.size());
}

int main() {
  std::vector<LabRecord> journal;
  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      std::istringstream input(line);
      std::string command;
      if (!(input >> command)) {
        continue;
      }
      if (command == "stop") {
        ReadArguments(input);
        break;
      }
      if (command == "add") {
        int id = 0;
        int score = 0;
        ReadArguments(input, id, score);
        Add(journal, id, score);
      } else if (command == "undo") {
        ReadArguments(input);
        Undo(journal);
      } else if (command == "list") {
        ReadArguments(input);
        Print(journal);
      } else if (command == "avg") {
        ReadArguments(input);
        std::cout << std::fixed << std::setprecision(1) << Average(journal)
                  << '\n';
      } else {
        throw ParseError("unknown command");
      }
    } catch (const LabError& error) {
      std::cout << "error: " << error.what() << '\n';
    }
  }
  return 0;
}
