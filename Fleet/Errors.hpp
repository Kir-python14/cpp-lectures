#pragma once

#include <stdexcept>

class FleetError : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

class CommandError : public FleetError {
 public:
  using FleetError::FleetError;
};

class InspectionError : public FleetError {
 public:
  InspectionError() : FleetError("inspection rejected") {}
};
