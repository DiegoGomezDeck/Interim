#include "NamedSnapshotsJSON.hpp"

#include "SharedConversions.hpp"

#include <stdexcept>


const std::string NamedSnapshotsJSON::NONE      = "";
const std::string NamedSnapshotsJSON::SNAPSHOTS = "snapshots";
const std::string NamedSnapshotsJSON::LABEL     = "label";
const std::string NamedSnapshotsJSON::NAME      = "name";
const std::string NamedSnapshotsJSON::FILE_PATH = "file";
const std::string NamedSnapshotsJSON::HELP      = "help";

std::vector<NamedSnapshot> NamedSnapshotsJSON::read(const std::string& owner, const FlatJSONObject& object) {
  std::vector<NamedSnapshot> snapshots;
  if (!object.has(SNAPSHOTS)) {
    return snapshots;
  }
  if (!object.isList(SNAPSHOTS)) {
    throw std::invalid_argument(owner + " says " + SNAPSHOTS + " " + object.said(SNAPSHOTS) + ": it is a list of snapshots, each with a label and a file");
  }
  const std::vector<FlatJSONObject>& listed = object.list(SNAPSHOTS);
  for (int index = 0; index < SharedConversions::toInt(listed.size()); index++) {
    snapshots.push_back(snapshot(owner, listed[SharedConversions::toIndex(index)], index));
  }
  return snapshots;
}

NamedSnapshot NamedSnapshotsJSON::snapshot(const std::string& owner, const FlatJSONObject& snapshot, int index) {
  if (!snapshot.hasText(LABEL) || !snapshot.hasText(FILE_PATH)) {
    throw std::invalid_argument(owner + " has snapshot " + std::to_string(index + 1) + " without a label or a file: a snapshot has both, as strings");
  }
  return NamedSnapshot(snapshot.text(LABEL), snapshot.textOr(NAME, snapshot.text(LABEL)), snapshot.text(FILE_PATH), snapshot.textOr(HELP, NONE));
}
