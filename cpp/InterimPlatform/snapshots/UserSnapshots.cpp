#include "UserSnapshots.hpp"

#include <algorithm>
#include <filesystem>
#include <stdexcept>
#include <system_error>


const std::string UserSnapshots::EXTENSION = ".snapshot";
const std::string UserSnapshots::UNNAMED   = "Snapshot";

UserSnapshots::UserSnapshots(const std::string& folder, const std::string& demo) :
  _folder((std::filesystem::path(folder) / demo).replace_extension().string())
{
}

const std::string& UserSnapshots::folder() const {
  return _folder;
}

std::vector<NamedSnapshot> UserSnapshots::all() const {
  std::vector<std::string> labels;
  std::error_code          missing;
  for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(_folder, missing)) {
    if (entry.path().extension() == EXTENSION) {
      labels.push_back(entry.path().stem().string());
    }
  }
  std::sort(labels.begin(), labels.end());
  std::vector<NamedSnapshot> snapshots;
  for (const std::string& label : labels) {
    snapshots.push_back(NamedSnapshot(label, label, label + EXTENSION, ""));
  }
  return snapshots;
}

void UserSnapshots::save(const std::string& label, const RoomSnapshot& snapshot) const {
  std::error_code refused;
  std::filesystem::create_directories(_folder, refused);
  snapshot.writeTo(newFileFor(asFileName(label)));
}

std::string UserSnapshots::asFileName(const std::string& label) {
  std::string name = trimmed(label);
  std::replace(name.begin(), name.end(), '/', '-');
  std::replace(name.begin(), name.end(), ':', '-');
  if (name.empty()) {
    return UNNAMED;
  }
  if (name.front() == '.') {
    name.front() = '-';
  }
  return name;
}

std::string UserSnapshots::trimmed(const std::string& text) {
  const size_t first = text.find_first_not_of(' ');
  if (first == std::string::npos) {
    return "";
  }
  return text.substr(first, text.find_last_not_of(' ') - first + 1);
}

std::string UserSnapshots::newFileFor(const std::string& name) const {
  const std::filesystem::path folder(_folder);
  std::filesystem::path       file = folder / (name + EXTENSION);
  for (int number = 2; std::filesystem::exists(file); number++) {
    file = folder / (name + " " + std::to_string(number) + EXTENSION);
  }
  return file.string();
}

void UserSnapshots::remove(const NamedSnapshot& snapshot) const {
  std::error_code refused;
  if (!std::filesystem::remove(snapshot.fileIn(_folder), refused)) {
    throw std::runtime_error("there is no snapshot " + snapshot.label());
  }
}
