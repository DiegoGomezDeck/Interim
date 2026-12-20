#include "RunJSON.hpp"

#include "system/AltoHardware.hpp"
#include "words/Octal.hpp"

#include <stdexcept>


static const std::string ALTO_I          = "Alto I";
static const std::string ALTO_II_XM      = "Alto II XM";
static const std::string ONE_K           = "1K";
static const std::string THREE_K         = "3K";
static const std::string NONE            = "";
static const std::string NO_CABLE        = "none";
static const std::string UDP_CABLE       = "udp";
static const std::string RUN_FILE_SUFFIX = ".json";
static const std::string COMMANDS        = "commands";
static const std::string LABEL           = "label";
static const std::string TEXT            = "text";
static const std::string HOST_ADDRESS    = "hostAddress";
static const std::string OCTAL_DIGITS    = "01234567";
static const size_t      ADDRESS_DIGITS  = 3;
static const int         OCTAL           = 8;
static const int         FIRST_HOST      = 01;
static const int         LAST_HOST       = 0375;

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
             commands(file, run));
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
    return AltoHardware::DEFAULT_HOST_ADDRESS;
  }
  if (!isText(run, HOST_ADDRESS) || !isHostAddress(run.text(HOST_ADDRESS))) {
    throw std::invalid_argument("the run " + file + " says " + HOST_ADDRESS + " " + saidOf(run, HOST_ADDRESS) + ": it is the Alto's Ethernet host address in octal, " +
                                quoted(Octal::text(FIRST_HOST)) + " to " + quoted(Octal::text(LAST_HOST)));
  }
  return octal(run.text(HOST_ADDRESS));
}

bool RunJSON::isHostAddress(const std::string& text) {
  if (text.size() > ADDRESS_DIGITS || text.find_first_not_of(OCTAL_DIGITS) != std::string::npos) {
    return false;
  }
  const int address = octal(text);
  return address >= FIRST_HOST && address <= LAST_HOST;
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
  return run.boolean(key);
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
  for (size_t index = 0; index < listed.size(); index++) {
    commands.push_back(command(file, listed[index], index));
  }
  return commands;
}

RunCommand RunJSON::command(const std::string& file, const FlatJSONObject& command, size_t index) {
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
    return run.boolean(key) ? "true" : "false";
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
