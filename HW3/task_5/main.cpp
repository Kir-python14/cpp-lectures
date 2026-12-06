// PrinterGuard моделирует захват общего принтера через внешний флаг busy.
// Расширение PrintPages печатает задание и учитывает число напечатанных
// страниц. При исключении released выводится до error, затем флаг показывает
// free.

#include <iostream>
#include <stdexcept>

#include "PrinterGuard.hpp"

void PrintState(bool busy) { std::cout << (busy ? "busy:1\n" : "free\n"); }

int main() {
  bool busy = false;
  {
    PrinterGuard printer("lab-printer", busy);
    printer.use();
  }
  PrintState(busy);

  try {
    PrinterGuard printer("lab-printer", busy);
    throw std::runtime_error("simulated failure");
  } catch (const std::exception& error) {
    std::cout << "error: " << error.what() << '\n';
  }
  PrintState(busy);

  {
    PrinterGuard printer("lab-printer", busy);
    printer.PrintPages(3);
    std::cout << "pages: " << printer.PrintedPages() << '\n';
  }
  PrintState(busy);
  return 0;
}
