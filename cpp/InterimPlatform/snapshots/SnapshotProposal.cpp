#include "SnapshotProposal.hpp"

#include <filesystem>


static const char* const DATE_FORMAT = "-%Y-%m-%d %H.%M";

std::string SnapshotProposal::of(const std::string& demo, std::time_t at) {
  char    date[DATE_SIZE];
  std::tm local = {};
  localtime_r(&at, &local);
  const size_t length = std::strftime(date, DATE_SIZE, DATE_FORMAT, &local);
  return std::filesystem::path(demo).stem().string() + std::string(date, length);
}
