#include "../task_2/Pair.hpp"

#include <cassert>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

template <typename First, typename Second>
concept ValidPair = requires { typename Pair<First, Second>; };

struct NotComparable {};

std::ostream& operator<<(std::ostream& output, const NotComparable&) {
  return output;
}

struct NotPrintable {
  bool operator==(const NotPrintable&) const = default;
};

static_assert(ValidPair<std::string, int>);
static_assert(ValidPair<int, std::string>);
static_assert(!ValidPair<std::vector<int>, int>);
static_assert(!ValidPair<int, NotComparable>);
static_assert(!ValidPair<NotPrintable, int>);

int main() {
  Pair<std::string, int> left("Ivanov", 239);
  Pair<std::string, int> equal("Ivanov", 239);
  Pair<std::string, int> different("Petrov", 239);
  Pair<std::string, int> other_room("Ivanov", 113);
  assert(left == equal);
  assert(!(left == different));
  assert(!(left == other_room));

  auto flipped = left.Flipped();
  static_assert(std::is_same_v<decltype(flipped), Pair<int, std::string>>);
  assert(flipped.first == 239);
  assert(flipped.second == "Ivanov");
  assert(left.first == "Ivanov" && left.second == 239);
  assert(flipped.Flipped() == left);

  std::ostringstream output;
  output << left << ' ' << flipped;
  assert(output.str() == "(Ivanov, 239) (239, Ivanov)");
  return 0;
}
