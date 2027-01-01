#include "RunJSON.hpp"

#include "BackgroundJSON.hpp"
#include "BootKeysJSON.hpp"
#include "FlagJSON.hpp"
#include "HostAddress.hpp"
#include "JSONFileName.hpp"
#include "RunCommandsJSON.hpp"
#include "TopicsJSON.hpp"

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
const std::string RunJSON::POWER                = "power";
const std::string RunJSON::PRINTER              = "printer";
const std::string RunJSON::DOVER                = "dover";
const std::string RunJSON::UTILITY_PORT         = "utilityPort";
const std::string RunJSON::TRIDENT              = "trident";
const int         RunJSON::TRIDENT_DRIVES       = 8;
const std::string RunJSON::ROMS                 = "roms";
const std::string RunJSON::ROMS_FOLDER          = "roms/";
const std::string RunJSON::ROM_FOLDER_LETTERS   = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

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
             FlagJSON::read(owner, run, "featured"),
             printsOnDover(owner, run),
             utilityPort(owner, run),
             FlagJSON::read(owner, run, "playsAudioDAC"),
             TopicsJSON::read(owner, run),
             RunCommandsJSON::read(owner, run),
             tridents(owner, run),
             BackgroundJSON::read(owner, run),
             power(owner, run),
             roms(owner, run)).withBootKeys(BootKeysJSON::read(owner, run));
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

std::string RunJSON::power(const std::string& owner, const FlatJSONObject& run) {
  if (!run.has(POWER)) {
    return Run::AUTO_AND_BUTTON;
  }
  if (!run.hasText(POWER) || !isPower(run.text(POWER))) {
    throw std::invalid_argument(owner + " says " + POWER + " " + run.said(POWER) + ": it is " + quoted(Run::AUTO_AND_BUTTON) + ", " + quoted(Run::AUTO) + " or " + quoted(Run::BUTTON));
  }
  return run.text(POWER);
}

bool RunJSON::isPower(const std::string& text) {
  return text == Run::AUTO_AND_BUTTON || text == Run::AUTO || text == Run::BUTTON;
}

bool RunJSON::printsOnDover(const std::string& owner, const FlatJSONObject& run) {
  return isFitted(owner, run, PRINTER, DOVER);
}

std::string RunJSON::utilityPort(const std::string& owner, const FlatJSONObject& run) {
  if (!run.has(UTILITY_PORT) || run.isNull(UTILITY_PORT)) {
    return NONE;
  }
  const std::string said = run.said(UTILITY_PORT);
  if (said != quoted(Run::LOUDSPEAKER) && said != quoted(Run::HYTYPE)) {
    throw std::invalid_argument(owner + " says " + UTILITY_PORT + " " + said + ": it is " + quoted(Run::LOUDSPEAKER) + ", " + quoted(Run::HYTYPE) + " or null");
  }
  return run.text(UTILITY_PORT);
}

bool RunJSON::isFitted(const std::string& owner, const FlatJSONObject& run, const std::string& key, const std::string& device) {
  if (!run.has(key) || run.isNull(key)) {
    return false;
  }
  if (run.said(key) != quoted(device)) {
    throw std::invalid_argument(owner + " says " + key + " " + run.said(key) + ": it is " + quoted(device) + " or null");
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

std::string RunJSON::roms(const std::string& owner, const FlatJSONObject& run) {
  if (!run.has(ROMS) || run.isNull(ROMS)) {
    return NONE;
  }
  if (!run.hasText(ROMS) || !isROMFolder(run.text(ROMS))) {
    throw std::invalid_argument(owner + " says " + ROMS + " " + run.said(ROMS) + ": it is " + quoted(ROMS_FOLDER) + " and the name of a folder there, of letters, digits, - and _, or null");
  }
  return run.text(ROMS);
}

bool RunJSON::isROMFolder(const std::string& text) {
  return text.size() > ROMS_FOLDER.size() && text.substr(0, ROMS_FOLDER.size()) == ROMS_FOLDER && isROMFolderName(text.substr(ROMS_FOLDER.size()));
}

bool RunJSON::isROMFolderName(const std::string& name) {
  return name.find_first_not_of(ROM_FOLDER_LETTERS) == std::string::npos;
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
