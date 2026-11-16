#pragma once

#include <ostream>
#include <string>

#include "Errors.hpp"

class InventoryItem {
 public:
  virtual ~InventoryItem() = default;
  virtual const std::string& InventoryId() const = 0;
  virtual const std::string& Name() const = 0;
  virtual void Describe(std::ostream& output) const = 0;

  virtual bool IsForNovice(int) const {
    return false;
  }
};

class EnergyConsumer {
 public:
  virtual ~EnergyConsumer() = default;
  virtual double DailyEnergy() const = 0;
};

inline std::ostream& operator<<(std::ostream& output,
                                const InventoryItem& item) {
  item.Describe(output);
  return output;
}

inline bool operator<(const InventoryItem& lhs, const InventoryItem& rhs) {
  return lhs.InventoryId() < rhs.InventoryId();
}

inline bool operator==(const InventoryItem& lhs, const InventoryItem& rhs) {
  return lhs.InventoryId() == rhs.InventoryId();
}

class NamedItem : public InventoryItem {
 public:
  const std::string& InventoryId() const override {
    return id_;
  }

  const std::string& Name() const override {
    return name_;
  }

  void Describe(std::ostream& output) const override {
    output << InventoryId() << ' ' << Name();
  }

 protected:
  NamedItem(const std::string& id, const std::string& name)
      : id_(id), name_(name) {
    if (id.empty() || name.empty()) {
      throw CommandError("empty id or name");
    }
  }

 private:
  std::string id_;
  std::string name_;
};
