#include "../task_5/PrinterGuard.hpp"

#include <cassert>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>

static_assert(!std::is_copy_constructible_v<PrinterGuard>);
static_assert(!std::is_copy_assignable_v<PrinterGuard>);
static_assert(!std::is_move_constructible_v<PrinterGuard>);
static_assert(std::is_nothrow_destructible_v<PrinterGuard>);

int main() {
  std::ostringstream log;
  auto* previous = std::cout.rdbuf(log.rdbuf());
  bool busy = false;
  {
    PrinterGuard printer("test", busy);
    assert(busy);
    bool rejected = false;
    try {
      PrinterGuard second("test", busy);
    } catch (const std::logic_error&) {
      rejected = true;
    }
    assert(rejected && busy);

    printer.PrintPages(3);
    bool invalid_pages = false;
    try {
      printer.PrintPages(0);
    } catch (const std::invalid_argument&) {
      invalid_pages = true;
    }
    assert(invalid_pages && printer.PrintedPages() == 3);
  }
  assert(!busy);

  try {
    PrinterGuard printer("test", busy);
    throw std::runtime_error("failure");
  } catch (const std::runtime_error&) {
    assert(!busy);
    std::cout << "caught\n";
  }
  assert(!busy);
  std::cout.rdbuf(previous);
  const std::string expected =
      "acquired test\nprinted 3 pages on test\nreleased test\n"
      "acquired test\nreleased test\ncaught\n";
  assert(log.str() == expected);
  return 0;
}
