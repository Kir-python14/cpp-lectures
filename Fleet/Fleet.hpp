#pragma once

#include <algorithm>
#include <cstddef>
#include <memory>
#include <ostream>
#include <string>
#include <utility>
#include <vector>

#include "Items.hpp"
#include "Registry.hpp"

class Fleet {
 public:
  void Add(std::unique_ptr<InventoryItem> item) {
    const auto* transport = dynamic_cast<const Transport*>(item.get());
    if (transport != nullptr) {
      transport->Inspect();
    }
    registry_.Add(std::shared_ptr<InventoryItem>(std::move(item)));
  }

  void Remove(const std::string& id) {
    registry_.Remove(id);
  }

  void Focus(const std::string& id) {
    focus_ = registry_.Find(id);
  }

  void ShowFocus(std::ostream& output) const {
    auto item = focus_.lock();
    if (item) {
      output << *item << '\n';
    } else {
      output << "expired\n";
    }
  }

  std::size_t Size() const {
    return registry_.Size();
  }

  double TotalEnergy() const {
    double total = 0.0;
    for (const auto& item : registry_.Items()) {
      const auto* consumer = dynamic_cast<const EnergyConsumer*>(item.get());
      if (consumer != nullptr) {
        total += consumer->DailyEnergy();
      }
    }
    return total;
  }

  void List(std::ostream& output) const {
    for (const auto* item : SortedItems()) {
      output << *item << '\n';
    }
  }

  void ListNovice(std::ostream& output, int min_score) const {
    for (const auto* item : SortedItems()) {
      if (item->IsForNovice(min_score)) {
        output << *item << '\n';
      }
    }
  }

  std::size_t CountNovice(int min_score) const {
    std::size_t count = 0;
    for (const auto& item : registry_.Items()) {
      if (item->IsForNovice(min_score)) {
        ++count;
      }
    }
    return count;
  }

 private:
  std::vector<const InventoryItem*> SortedItems() const {
    std::vector<const InventoryItem*> sorted;
    sorted.reserve(registry_.Size());
    for (const auto& item : registry_.Items()) {
      sorted.push_back(item.get());
    }
    std::sort(sorted.begin(), sorted.end(),
              [](const InventoryItem* lhs, const InventoryItem* rhs) {
                return *lhs < *rhs;
              });
    return sorted;
  }

  Registry<InventoryItem> registry_;
  std::weak_ptr<InventoryItem> focus_;
};
