#pragma once

#include <algorithm>
#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Errors.hpp"

template <typename T>
class Registry {
 public:
  void Add(std::shared_ptr<T> item) {
    for (const auto& existing : items_) {
      if (*existing == *item) {
        throw CommandError("duplicate id");
      }
    }
    items_.push_back(std::move(item));
  }

  std::weak_ptr<T> Find(const std::string& id) const {
    auto it = FindById(id);
    if (it == items_.end()) {
      throw CommandError("unknown id");
    }
    return *it;
  }

  void Remove(const std::string& id) {
    auto it = FindById(id);
    if (it == items_.end()) {
      throw CommandError("unknown id");
    }
    items_.erase(it);
  }

  std::size_t Size() const {
    return items_.size();
  }

  const std::vector<std::shared_ptr<T>>& Items() const {
    return items_;
  }

 private:
  auto FindById(const std::string& id) const {
    return std::find_if(items_.begin(), items_.end(), [&id](const auto& item) {
      return item->InventoryId() == id;
    });
  }

  std::vector<std::shared_ptr<T>> items_;
};
