#include "RunJSON.hpp"

#include <stdexcept>


static const std::string ALTO_I          = "Alto I";
static const std::string ALTO_II_XM      = "Alto II XM";
static const std::string ONE_K           = "1K";
static const std::string THREE_K         = "3K";
static const std::string NONE            = "";
static const std::string RUN_FILE_SUFFIX = ".json";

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
             run.textOr("drive0", NONE),
             run.textOr("drive1", NONE),
             flag(file, run, "featured"));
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

bool RunJSON::flag(const std::string& file, const FlatJSONObject& run, const std::string& key) {
  if (!run.has(key)) {
    return false;
  }
  if (!run.isBoolean(key)) {
    throw std::invalid_argument("the run " + file + " says " + key + " " + saidOf(run, key) + ": it is true or false");
  }
  return run.boolean(key);
}

std::string RunJSON::saidOf(const FlatJSONObject& run, const std::string& key) {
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
