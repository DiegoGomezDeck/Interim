#include "RunJSON.hpp"

#include "BackgroundJSON.hpp"
#include "HostAddress.hpp"
#include "JSONFileName.hpp"
#include "RunCommandsJSON.hpp"

#include <stdexcept>


const std::string RunJSON::ALTO_I               = "Alto I";
const std::string RunJSON::ALTO_II_XM           = "Alto II XM";
const std::string RunJSON::ONE_K                = "1K";
const std::string RunJSON::THREE_K              = "3K";
const std::string RunJSON::NONE                 = "";
const std::string RunJSON::NO_CABLE             = "none";
const std::string RunJSON::UDP_CABLE            = "udp";
const std::string RunJSON::HOST_ADDRESS         = "hostAddress";
const int         RunJSON::DEFAULT_HOST_ADDRESS = 042;
const std::string RunJSON::PRINTER              = "printer";
const std::string RunJSON::DOVER                = "dover";
const std::string RunJSON::TRIDENT              = "trident";
const int         RunJSON::TRIDENT_DRIVES       = 8;

Run RunJSON::read(const std::string& file, const std::string& json) {
  return runOf(nameOf(file), file, objectOf(file, json));
}

std::string RunJSON::nameOf(const std::string& file) {
  return "the run " + file;
}

Run RunJSON::runOf(const std::string& owner, const std::string& file, const FlatJSONObject& run) {
  if (!run.has("drive0")) {
    throw std::invalid_argument(owner + " has no drive0: it names the pack of drive 0, or null");
  }
  return Run(file,
             run.textOr("name", JSONFileName::nameOf(file)),
             run.textOr("description", NONE),
             run.textOr("help", NONE),
             run.textOr("screenshot", NONE),
             choice(owner, run, "system", ALTO_I, ALTO_II_XM, ALTO_II_XM),
             choice(owner, run, "controlRAM", ONE_K, THREE_K, ONE_K),
             hostAddress(owner, run),
             choice(owner, run, "ethernet", NO_CABLE, UDP_CABLE, NO_CABLE),
             pack(owner, run, "drive0", "the pack of drive 0"),
             pack(owner, run, "drive1", "the pack of drive 1"),
             flag(owner, run, "featured"),
             printsOnDover(owner, run),
             RunCommandsJSON::read(owner, run),
             tridents(owner, run),
             BackgroundJSON::read(owner, run));
}

FlatJSONObject RunJSON::objectOf(const std::string& file, const std::string& json) {
  try {
    return FlatJSONObject(json);
  }
  catch (const std::invalid_argument& notJSON) {
    throw std::invalid_argument(nameOf(file) + " is not JSON (" + notJSON.what() + ")");
  }
}

std::string RunJSON::choice(const std::string& owner, const FlatJSONObject& run, const std::string& key, const std::string& first, const std::string& second,
                            const std::string& standard) {
  if (!run.has(key)) {
    return standard;
  }
  const std::string said = run.said(key);
  if (said != quoted(first) && said != quoted(second)) {
    throw std::invalid_argument(owner + " says " + key + " " + said + ": it is " + quoted(first) + " or " + quoted(second));
  }
  return run.text(key);
}

int RunJSON::hostAddress(const std::string& owner, const FlatJSONObject& run) {
  if (!run.has(HOST_ADDRESS)) {
    return DEFAULT_HOST_ADDRESS;
  }
  if (!run.hasText(HOST_ADDRESS) || !HostAddress::isHostAddress(run.text(HOST_ADDRESS))) {
    throw std::invalid_argument(owner + " says " + HOST_ADDRESS + " " + HostAddress::complaintAbout(run.said(HOST_ADDRESS)));
  }
  return HostAddress::of(run.text(HOST_ADDRESS));
}

bool RunJSON::flag(const std::string& owner, const FlatJSONObject& run, const std::string& key) {
  if (!run.has(key)) {
    return false;
  }
  if (!run.isBoolean(key)) {
    throw std::invalid_argument(owner + " says " + key + " " + run.said(key) + ": it is true or false");
  }
  return run.flag(key);
}

bool RunJSON::printsOnDover(const std::string& owner, const FlatJSONObject& run) {
  if (!run.has(PRINTER) || run.isNull(PRINTER)) {
    return false;
  }
  if (run.said(PRINTER) != quoted(DOVER)) {
    throw std::invalid_argument(owner + " says " + PRINTER + " " + run.said(PRINTER) + ": it is " + quoted(DOVER) + " or null");
  }
  return true;
}

std::vector<std::string> RunJSON::tridents(const std::string& owner, const FlatJSONObject& run) {
  std::vector<std::string> tridents;
  if (!hasTridentDrive(run)) {
    return tridents;
  }
  for (int drive = 0; drive < TRIDENT_DRIVES; drive++) {
    tridents.push_back(pack(owner, run, TRIDENT + std::to_string(drive), "a Trident pack"));
  }
  return tridents;
}

bool RunJSON::hasTridentDrive(const FlatJSONObject& run) {
  for (int drive = 0; drive < TRIDENT_DRIVES; drive++) {
    if (run.has(TRIDENT + std::to_string(drive))) {
      return true;
    }
  }
  return false;
}

std::string RunJSON::pack(const std::string& owner, const FlatJSONObject& run, const std::string& key, const std::string& named) {
  if (run.isBoolean(key) || run.isList(key)) {
    throw std::invalid_argument(owner + " says " + key + " " + run.said(key) + ": it names " + named + ", or null");
  }
  return run.textOr(key, NONE);
}

std::string RunJSON::quoted(const std::string& text) {
  return "\"" + text + "\"";
}
