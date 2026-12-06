#ifndef HW3_TASK_2_PAIR_HPP_
#define HW3_TASK_2_PAIR_HPP_

#include <concepts>
#include <ostream>
#include <utility>

template <typename T>
concept PairValue =
    std::copy_constructible<T> &&
    requires(std::ostream& output, const T& left, const T& right) {
      { output << left } -> std::same_as<std::ostream&>;
      { left == right } -> std::convertible_to<bool>;
    };

template <PairValue First, PairValue Second>
class Pair {
 public:
  First first;
  Second second;

  Pair(First first_value, Second second_value)
      : first(std::move(first_value)), second(std::move(second_value)) {}

  bool operator==(const Pair& other) const {
    return first == other.first && second == other.second;
  }

  friend std::ostream& operator<<(std::ostream& output, const Pair& pair) {
    return output << '(' << pair.first << ", " << pair.second << ')';
  }

  Pair<Second, First> Flipped() const { return {second, first}; }
};

#endif  // HW3_TASK_2_PAIR_HPP_
