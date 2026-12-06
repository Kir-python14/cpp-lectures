// Copy-assign: временная копия и Swap (copy-and-swap) в Draft.hpp.
// Move-assign: временный объект из std::move и Swap (move-and-swap).
// При move a a содержимое a сохраняется. Обычный move опустошает источник.
// Команда clear name вызывает clear() у уже существующего черновика.

#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

#include "Draft.hpp"

template <typename... Args>
void ReadArguments(std::istringstream& input, Args&... arguments) {
  std::string extra;
  if (!(input >> ... >> arguments) || (input >> extra)) {
    throw std::invalid_argument("invalid arguments");
  }
}

Draft& Find(std::map<std::string, Draft>& drafts, const std::string& name) {
  auto iterator = drafts.find(name);
  if (iterator == drafts.end()) {
    throw std::out_of_range("unknown draft");
  }
  return iterator->second;
}

int main() {
  std::map<std::string, Draft> drafts;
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
      if (command == "new") {
        std::string name;
        ReadArguments(input, name);
        drafts[name].clear();
      } else if (command == "append") {
        std::string name;
        std::string text;
        ReadArguments(input, name, text);
        Find(drafts, name).append(text.c_str());
      } else if (command == "copy" || command == "move") {
        std::string destination;
        std::string source;
        ReadArguments(input, destination, source);
        Draft& destination_draft = Find(drafts, destination);
        Draft& source_draft = Find(drafts, source);
        if (command == "copy") {
          destination_draft = source_draft;
        } else {
          destination_draft = std::move(source_draft);
        }
      } else if (command == "show") {
        std::string name;
        ReadArguments(input, name);
        std::cout << Find(drafts, name) << '\n';
      } else if (command == "clear") {
        std::string name;
        ReadArguments(input, name);
        Find(drafts, name).clear();
      } else {
        throw std::invalid_argument("unknown command");
      }
    } catch (const std::exception&) {
      std::cout << "error\n";
    }
  }
  return 0;
}
