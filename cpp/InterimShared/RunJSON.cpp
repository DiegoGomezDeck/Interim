#include "RunJSON.hpp"

#include "SharedConversions.hpp"

#include <stdexcept>


const std::string RunJSON::ALTO_I               = "Alto I";
const std::string RunJSON::ALTO_II_XM           = "Alto II XM";
const std::string RunJSON::ONE_K                = "1K";
const std::string RunJSON::THREE_K              = "3K";
const std::string RunJSON::NONE                 = "";
const std::string RunJSON::NO_CABLE             = "none";
const std::string RunJSON::UDP_CABLE            = "udp";
const std::string RunJSON::RUN_FILE_SUFFIX      = ".json";
const std::string RunJSON::COMMANDS             = "commands";
const std::string RunJSON::LABEL                = "label";
const std::string RunJSON::TEXT                 = "text";
const std::string RunJSON::HOST_ADDRESS         = "hostAddress";
const std::string RunJSON::OCTAL_DIGITS         = "01234567";
const std::string RunJSON::FIRST_HOST           = "1";
const std::string RunJSON::LAST_HOST            = "375";
const int         RunJSON::DEFAULT_HOST_ADDRESS = 042;
const int         RunJSON::ADDRESS_DIGITS       = 3;
const int         RunJSON::OCTAL                = 8;
const std::string RunJSON::TRIDENT              = "trident";
const int         RunJSON::TRIDENT_DRIVES       = 8;

Run RunJSON::read(const std::string& file, const std::string& json) {
  const FlatJSONObject run = objectOf(file, json);
  if (!run.has("drive0")) {
    throw std::invalid_argument("the run " + file + " has no drive0: it names the pack of drive 0, or null");
  }
  return Run(file,
             run.textOr("name", nameOf(file)),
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
             commands(file, run),
             tridents(file, run));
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
  const std::string said = saidOf(run, key);
  if (said != quoted(first) && said != quoted(second)) {
    throw std::invalid_argument("the run " + file + " says " + key + " " + said + ": it is " + quoted(first) + " or " + quoted(second));
  }
  return run.text(key);
}

int RunJSON::hostAddress(const std::string& file, const FlatJSONObject& run) {
  if (!run.has(HOST_ADDRESS)) {
    return DEFAULT_HOST_ADDRESS;
  }
  if (!isText(run, HOST_ADDRESS) || !isHostAddress(run.text(HOST_ADDRESS))) {
    throw std::invalid_argument("the run " + file + " says " + HOST_ADDRESS + " " + saidOf(run, HOST_ADDRESS) + ": it is the Alto's Ethernet host address in octal, " +
                                quoted(FIRST_HOST) + " to " + quoted(LAST_HOST));
  }
  return octal(run.text(HOST_ADDRESS));
}

bool RunJSON::isHostAddress(const std::string& text) {
  if (SharedConversions::toInt(text.size()) > ADDRESS_DIGITS || text.find_first_not_of(OCTAL_DIGITS) != std::string::npos) {
    return false;
  }
  const int address = octal(text);
  return address >= octal(FIRST_HOST) && address <= octal(LAST_HOST);
}

int RunJSON::octal(const std::string& digits) {
  return std::stoi(digits, NULL, OCTAL);
}

bool RunJSON::flag(const std::string& file, const FlatJSONObject& run, const std::string& key) {
  if (!run.has(key)) {
    return false;
  }
  if (!run.isBoolean(key)) {
    throw std::invalid_argument("the run " + file + " says " + key + " " + saidOf(run, key) + ": it is true or false");
  }
  return run.flag(key);
}

std::vector<RunCommand> RunJSON::commands(const std::string& file, const FlatJSONObject& run) {
  std::vector<RunCommand> commands;
  if (!run.has(COMMANDS)) {
    return commands;
  }
  if (!run.isList(COMMANDS)) {
    throw std::invalid_argument("the run " + file + " says " + COMMANDS + " " + saidOf(run, COMMANDS) + ": it is a list of commands, each with a label and a text");
  }
  const std::vector<FlatJSONObject>& listed = run.list(COMMANDS);
  for (int index = 0; index < SharedConversions::toInt(listed.size()); index++) {
    commands.push_back(command(file, listed[SharedConversions::toIndex(index)], index));
  }
  return commands;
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
    throw std::invalid_argument("the run " + file + " says " + key + " " + saidOf(run, key) + ": it names a Trident pack, or null");
  }
  return run.textOr(key, NONE);
}

RunCommand RunJSON::command(const std::string& file, const FlatJSONObject& command, int index) {
  if (!isText(command, LABEL) || !isText(command, TEXT)) {
    throw std::invalid_argument("the run " + file + " has command " + std::to_string(index + 1) + " without a label or a text: a command has both, as strings");
  }
  return RunCommand(command.text(LABEL), command.text(TEXT));
}

bool RunJSON::isText(const FlatJSONObject& object, const std::string& key) {
  return !object.textOr(key, NONE).empty();
}

std::string RunJSON::saidOf(const FlatJSONObject& run, const std::string& key) {
  if (run.isList(key)) {
    return "a list";
  }
  if (run.isNull(key)) {
    return "null";
  }
  if (run.isBoolean(key)) {
    return run.flag(key) ? "true" : "false";
  }
  return quoted(run.text(key));
}

std::string RunJSON::quoted(const std::string& text) {
  return "\"" + text + "\"";
}

std::string RunJSON::nameOf(const std::string& file) {
  const size_t suffix = file.rfind(RUN_FILE_SUFFIX);
  return suffix == std::string::npos ? file : file.substr(0, suffix);
}
