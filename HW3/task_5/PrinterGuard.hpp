#ifndef HW3_TASK_5_PRINTER_GUARD_HPP_
#define HW3_TASK_5_PRINTER_GUARD_HPP_

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>

class PrinterGuard {
 public:
  PrinterGuard(std::string name, bool& busy)
      : name_(std::move(name)), busy_(busy) {
    if (busy_) {
      throw std::logic_error("printer is busy");
    }
    busy_ = true;
    try {
      std::cout << "acquired " << name_ << '\n';
    } catch (...) {
      busy_ = false;
      throw;
    }
  }

  ~PrinterGuard() noexcept {
    busy_ = false;
    try {
      std::cout << "released " << name_ << '\n';
    } catch (...) {
      // Ошибка лога не должна мешать освобождению ресурса и разгону стека.
    }
  }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;
  PrinterGuard(PrinterGuard&&) = delete;
  PrinterGuard& operator=(PrinterGuard&&) = delete;

  void use() const {
    if (!busy_) {
      throw std::logic_error("printer is not acquired");
    }
    std::cout << "using " << name_ << '\n';
  }

  void PrintPages(int pages) {
    if (!busy_) {
      throw std::logic_error("printer is not acquired");
    }
    if (pages <= 0 ||
        pages > std::numeric_limits<int>::max() - printed_pages_) {
      throw std::invalid_argument("invalid page count");
    }
    std::cout << "printed " << pages << " pages on " << name_ << '\n';
    printed_pages_ += pages;
  }

  int PrintedPages() const { return printed_pages_; }

 private:
  std::string name_;
  bool& busy_;
  int printed_pages_ = 0;
};

#endif  // HW3_TASK_5_PRINTER_GUARD_HPP_
