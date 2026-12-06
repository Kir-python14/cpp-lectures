// PairValue требует копируемый тип, вывод в ostream и сравнение через ==.
// Например, Pair<std::vector<int>, int> не компилируется: нет вывода vector.
// Свой метод Flipped() возвращает пару с переставленными полями и типами.
// Команда flip room i / flip course i печатает такую пару, не меняя журнал.

#include <cstddef>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Pair.hpp"

template <typename... Args>
void ReadArguments(std::istringstream& input, Args&... arguments) {
  std::string extra;
  if (!(input >> ... >> arguments) || (input >> extra)) {
    throw std::invalid_argument("invalid arguments");
  }
}

template <typename T>
const T& At(const std::vector<T>& journal, int index) {
  if (index < 0 || static_cast<std::size_t>(index) >= journal.size()) {
    throw std::out_of_range("invalid index");
  }
  return journal[static_cast<std::size_t>(index)];
}

template <typename T>
void Print(const std::vector<T>& journal) {
  if (journal.empty()) {
    std::cout << "(empty)\n";
    return;
  }
  bool first = true;
  for (const T& pair : journal) {
    if (!first) {
      std::cout << ' ';
    }
    std::cout << pair;
    first = false;
  }
  std::cout << '\n';
}

template <typename T>
void Compare(const std::vector<T>& journal, int left, int right) {
  bool equal = At(journal, left) == At(journal, right);
  std::cout << (equal ? "equal\n" : "not equal\n");
}

void Find(const std::vector<Pair<std::string, int>>& rooms,
          const std::string& name) {
  for (const auto& pair : rooms) {
    if (pair.first == name) {
      std::cout << pair << '\n';
      return;
    }
  }
  throw std::out_of_range("name not found");
}

int main() {
  std::vector<Pair<std::string, int>> rooms;
  std::vector<Pair<int, std::string>> courses;
  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      std::istringstream input(line);
      std::string command;
      if (!(input >> command)) {
        continue;
      }
      if (command == "quit") {
        ReadArguments(input);
        break;
      }

      std::string journal;
      if (!(input >> journal) || (journal != "room" && journal != "course")) {
        throw std::invalid_argument("unknown journal");
      }
      if (command == "put") {
        if (journal == "room") {
          std::string name;
          int room = 0;
          ReadArguments(input, name, room);
          rooms.emplace_back(name, room);
        } else {
          int slot = 0;
          std::string title;
          ReadArguments(input, slot, title);
          courses.emplace_back(slot, title);
        }
      } else if (command == "print") {
        ReadArguments(input);
        if (journal == "room") {
          Print(rooms);
        } else {
          Print(courses);
        }
      } else if (command == "find" && journal == "room") {
        std::string name;
        ReadArguments(input, name);
        Find(rooms, name);
      } else if (command == "eq") {
        int left = 0;
        int right = 0;
        ReadArguments(input, left, right);
        if (journal == "room") {
          Compare(rooms, left, right);
        } else {
          Compare(courses, left, right);
        }
      } else if (command == "flip") {
        int index = 0;
        ReadArguments(input, index);
        if (journal == "room") {
          std::cout << At(rooms, index).Flipped() << '\n';
        } else {
          std::cout << At(courses, index).Flipped() << '\n';
        }
      } else {
        throw std::invalid_argument("unknown command");
      }
    } catch (const std::exception&) {
      std::cout << "error\n";
    }
  }
  return 0;
}
