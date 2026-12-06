// Своя команда filter_priority k оставляет заявки с priority >= k.
// Она использует лямбду с захватом k, передаваемую через std::function.
// IsCourse — именованный функтор; сортировка использует другую лямбду.

#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct Request {
  int id;
  int course;
  int priority;
};

class IsCourse {
 public:
  explicit IsCourse(int course) : course_(course) {}

  bool operator()(const Request& request) const {
    return request.course == course_;
  }

 private:
  int course_;
};

template <typename... Args>
void ReadArguments(std::istringstream& input, Args&... arguments) {
  std::string extra;
  if (!(input >> ... >> arguments) || (input >> extra)) {
    throw std::invalid_argument("invalid arguments");
  }
}

void ApplyFilter(std::vector<Request>& requests,
                 const std::function<bool(const Request&)>& predicate) {
  auto removed = std::remove_if(
      requests.begin(), requests.end(),
      [&predicate](const Request& request) { return !predicate(request); });
  requests.erase(removed, requests.end());
}

void SortPriority(std::vector<Request>& requests) {
  std::stable_sort(requests.begin(), requests.end(),
                   [](const Request& left, const Request& right) {
                     return left.priority > right.priority;
                   });
}

void Print(const std::vector<Request>& requests) {
  if (requests.empty()) {
    std::cout << "(empty)\n";
    return;
  }
  bool first = true;
  for (const Request& request : requests) {
    if (!first) {
      std::cout << ' ';
    }
    std::cout << request.id << ':' << request.course << ':' << request.priority;
    first = false;
  }
  std::cout << '\n';
}

int main() {
  std::vector<Request> requests;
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
      if (command == "add") {
        Request request{};
        ReadArguments(input, request.id, request.course, request.priority);
        requests.push_back(request);
      } else if (command == "print") {
        ReadArguments(input);
        Print(requests);
      } else if (command == "filter_course") {
        int course = 0;
        ReadArguments(input, course);
        ApplyFilter(requests, IsCourse(course));
      } else if (command == "sort_priority") {
        ReadArguments(input);
        SortPriority(requests);
      } else if (command == "filter_priority") {
        int minimum_priority = 0;
        ReadArguments(input, minimum_priority);
        ApplyFilter(requests, [minimum_priority](const Request& request) {
          return request.priority >= minimum_priority;
        });
      } else {
        throw std::invalid_argument("unknown command");
      }
    } catch (const std::exception&) {
      std::cout << "error\n";
    }
  }
  return 0;
}
