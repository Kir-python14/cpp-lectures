#ifndef HW3_TASK_3_DRAFT_HPP_
#define HW3_TASK_3_DRAFT_HPP_

#include <cstddef>
#include <cstring>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <utility>

class Draft {
 public:
  Draft() = default;

  ~Draft() { delete[] data_; }

  Draft(const Draft& other) {
    if (other.size_ != 0) {
      data_ = new char[other.size_ + 1];
      std::memcpy(data_, other.data_, other.size_ + 1);
      size_ = other.size_;
      capacity_ = other.size_;
    }
  }

  Draft& operator=(const Draft& other) {
    Draft temporary(other);
    Swap(temporary);
    return *this;
  }

  Draft(Draft&& other) noexcept { Swap(other); }

  Draft& operator=(Draft&& other) noexcept {
    if (this != &other) {
      Draft temporary(std::move(other));
      Swap(temporary);
    }
    return *this;
  }

  void Swap(Draft& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void append(const char* text) {
    if (text == nullptr || *text == '\0') {
      return;
    }
    std::size_t length = std::strlen(text);
    std::size_t max_capacity = std::numeric_limits<std::size_t>::max() - 1;
    if (length > max_capacity - size_) {
      throw std::length_error("draft is too long");
    }
    std::size_t new_size = size_ + length;
    if (new_size > capacity_) {
      std::size_t new_capacity = capacity_ == 0 ? 1 : capacity_;
      while (new_capacity < new_size) {
        if (new_capacity > max_capacity / 2) {
          new_capacity = new_size;
          break;
        }
        new_capacity *= 2;
      }
      char* new_data = new char[new_capacity + 1];
      if (size_ != 0) {
        std::memcpy(new_data, data_, size_);
      }
      std::memcpy(new_data + size_, text, length + 1);
      delete[] data_;
      data_ = new_data;
      capacity_ = new_capacity;
    } else {
      std::memmove(data_ + size_, text, length + 1);
    }
    size_ = new_size;
  }

  void clear() noexcept {
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
  }

  friend std::ostream& operator<<(std::ostream& output, const Draft& draft) {
    return output << (draft.size_ == 0 ? "(empty)" : draft.data_);
  }

 private:
  char* data_ = nullptr;
  std::size_t size_ = 0;
  std::size_t capacity_ = 0;
};

#endif  // HW3_TASK_3_DRAFT_HPP_
