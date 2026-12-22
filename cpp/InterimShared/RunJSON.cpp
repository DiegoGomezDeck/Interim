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
  const FlatJSONObject run = objectOf(file, json);
  if (!run.has("drive0")) {
    throw std::invalid_argument("the run " + file + " has no drive0: it names the pack of drive 0, or null");
  }
  return Run(file,
             run.textOr("name", JSONFileName::nameOf(file)),
             run.textOr("description", NONE),
             run.textOr("help", NONE),
             run.textOr("screenshot", NONE),
             choice(file, run, "system", ALTO_I, ALTO_II_XM, ALTO_II_XM),
             choice(file, run, "controlRAM", ONE_K, THREE_K, ONE_K),
             hostAddress(file, run),
             choice(file, run, "ethernet", NO_CABLE, UDP_CABLE, NO_CABLE),
             run.textOr("drive0", NONE),
             run.textOr("drive1", NONE),
             flag(file, run, "featured"),
             printsOnDover(file, run),
             RunCommandsJSON::read("the run " + file, NONE, run),
             tridents(file, run),
             BackgroundJSON::read("the run " + file, run));
}

FlatJSONObject RunJSON::objectOf(const std::string& file, const std::string& json) {
  try {
    return FlatJSONObject(json);
  }
  catch (const std::invalid_argument& notJSON) {
    throw std::invalid_argument("the run " + file + " is not JSON (" + notJSON.what() + ")");
  }
}

std::string RunJSON::choice(const std::string& file, const FlatJSONObject& run, const std::string& key, const std::string& first, const std::string& second,
                            const std::string& standard) {
  if (!run.has(key)) {
    return standard;
  }
  const std::string said = run.said(key);
  if (said != quoted(first) && said != quoted(second)) {
    throw std::invalid_argument("the run " + file + " says " + key + " " + said + ": it is " + quoted(first) + " or " + quoted(second));
  }
  return run.text(key);
}

int RunJSON::hostAddress(const std::string& file, const FlatJSONObject& run) {
  if (!run.has(HOST_ADDRESS)) {
    return DEFAULT_HOST_ADDRESS;
  }
  if (!run.hasText(HOST_ADDRESS) || !HostAddress::isHostAddress(run.text(HOST_ADDRESS))) {
    throw std::invalid_argument("the run " + file + " says " + HOST_ADDRESS + " " + HostAddress::complaintAbout(run.said(HOST_ADDRESS)));
  }
  return HostAddress::of(run.text(HOST_ADDRESS));
}

bool RunJSON::flag(const std::string& file, const FlatJSONObject& run, const std::string& key) {
  if (!run.has(key)) {
    return false;
  }
  if (!run.isBoolean(key)) {
    throw std::invalid_argument("the run " + file + " says " + key + " " + run.said(key) + ": it is true or false");
  }
  return run.flag(key);
}

bool RunJSON::printsOnDover(const std::string& file, const FlatJSONObject& run) {
  if (!run.has(PRINTER) || run.isNull(PRINTER)) {
    return false;
  }
  if (run.said(PRINTER) != quoted(DOVER)) {
    throw std::invalid_argument("the run " + file + " says " + PRINTER + " " + run.said(PRINTER) + ": it is " + quoted(DOVER) + " or null");
  }
  return true;
}

std::vector<std::string> RunJSON::tridents(const std::string& file, const FlatJSONObject& run) {
  std::vector<std::string> tridents;
  if (!hasTridentDrive(run)) {
    return tridents;
  }
  for (int drive = 0; drive < TRIDENT_DRIVES; drive++) {
    tridents.push_back(trident(file, run, TRIDENT + std::to_string(drive)));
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

std::string RunJSON::trident(const std::string& file, const FlatJSONObject& run, const std::string& key) {
  if (run.isBoolean(key) || run.isList(key)) {
    throw std::invalid_argument("the run " + file + " says " + key + " " + run.said(key) + ": it names a Trident pack, or null");
  }
  return run.textOr(key, NONE);
}

std::string RunJSON::quoted(const std::string& text) {
  return "\"" + text + "\"";
}
