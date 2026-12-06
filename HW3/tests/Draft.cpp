#include "../task_3/Draft.hpp"

#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <new>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>

bool fail_next_array = false;
int active_arrays = 0;

void* operator new[](std::size_t size) {
  if (fail_next_array) {
    fail_next_array = false;
    throw std::bad_alloc();
  }
  void* data = std::malloc(size == 0 ? 1 : size);
  if (data == nullptr) {
    throw std::bad_alloc();
  }
  ++active_arrays;
  return data;
}

void operator delete[](void* data) noexcept {
  if (data != nullptr) {
    --active_arrays;
  }
  std::free(data);
}

void operator delete[](void* data, std::size_t) noexcept {
  ::operator delete[](data);
}

std::string Text(const Draft& draft) {
  std::ostringstream output;
  output << draft;
  return output.str();
}

static_assert(std::is_nothrow_move_constructible_v<Draft>);
static_assert(std::is_nothrow_move_assignable_v<Draft>);

int main() {
  int initial_arrays = active_arrays;
  {
    Draft original;
    assert(Text(original) == "(empty)");
    original.append(nullptr);
    original.append("");
    original.append("Hello");
    original.append("World");
    assert(Text(original) == "HelloWorld");

    Draft copied(original);
    original.append("!");
    assert(Text(copied) == "HelloWorld");
    assert(Text(original) == "HelloWorld!");

    Draft& self = original;
    original = self;
    assert(Text(original) == "HelloWorld!");
    original = std::move(self);
    assert(Text(original) == "HelloWorld!");
    original.append("More");
    assert(Text(original) == "HelloWorld!More");

    Draft moved(std::move(copied));
    assert(Text(moved) == "HelloWorld");
    assert(Text(copied) == "(empty)");
    copied.append("New");
    assert(Text(copied) == "New");

    copied = std::move(moved);
    assert(Text(copied) == "HelloWorld");
    assert(Text(moved) == "(empty)");
    moved.clear();
    moved.append("Again");
    assert(Text(moved) == "Again");

    copied = moved;
    moved.append("!");
    assert(Text(copied) == "Again");
    assert(Text(moved) == "Again!");

    fail_next_array = true;
    bool copy_failed = false;
    try {
      copied = original;
    } catch (const std::bad_alloc&) {
      copy_failed = true;
    }
    assert(copy_failed && Text(copied) == "Again");

    fail_next_array = true;
    bool append_failed = false;
    try {
      copied.append("ThisTextForcesAllocation");
    } catch (const std::bad_alloc&) {
      append_failed = true;
    }
    assert(append_failed && Text(copied) == "Again");

    Draft empty;
    copied = empty;
    assert(Text(copied) == "(empty)");
    copied.append("Recovered");
    copied.clear();
    copied.clear();
    assert(Text(copied) == "(empty)");

    for (int i = 0; i < 10000; ++i) {
      copied.append("x");
    }
    assert(Text(copied) == std::string(10000, 'x'));
  }
  assert(active_arrays == initial_arrays);
  return 0;
}
