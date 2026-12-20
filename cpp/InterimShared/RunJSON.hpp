#ifndef RunJSON_hpp
#define RunJSON_hpp

#include "FlatJSONObject.hpp"
#include "Run.hpp"

#include <string>
#include <vector>


class RunJSON {
private:
  static const std::string ALTO_I;
  static const std::string ALTO_II_XM;
  static const std::string ONE_K;
  static const std::string THREE_K;
  static const std::string NONE;
  static const std::string NO_CABLE;
  static const std::string UDP_CABLE;
  static const std::string RUN_FILE_SUFFIX;
  static const std::string COMMANDS;
  static const std::string LABEL;
  static const std::string TEXT;
  static const std::string HOST_ADDRESS;
  static const std::string OCTAL_DIGITS;
  static const std::string FIRST_HOST;
  static const std::string LAST_HOST;
  static const int         DEFAULT_HOST_ADDRESS;
  static const int         ADDRESS_DIGITS;
  static const int         OCTAL;
  static const std::string TRIDENT;
  static const int         TRIDENT_DRIVES;

  static FlatJSONObject objectOf(const std::string& file, const std::string& json);

  static std::string choice(const std::string& file, const FlatJSONObject& run, const std::string& key, const std::string& first, const std::string& second,
                            const std::string& standard);

  static int hostAddress(const std::string& file, const FlatJSONObject& run);

  static bool isHostAddress(const std::string& text);

  static int octal(const std::string& digits);

  static bool flag(const std::string& file, const FlatJSONObject& run, const std::string& key);

  static std::vector<RunCommand> commands(const std::string& file, const FlatJSONObject& run);

  static std::vector<std::string> tridents(const std::string& file, const FlatJSONObject& run);

  static bool hasTridentDrive(const FlatJSONObject& run);

  static std::string trident(const std::string& file, const FlatJSONObject& run, const std::string& key);

  static RunCommand command(const std::string& file, const FlatJSONObject& command, int index);

  static bool isText(const FlatJSONObject& object, const std::string& key);

  static std::string saidOf(const FlatJSONObject& run, const std::string& key);

  static std::string quoted(const std::string& text);

  static std::string nameOf(const std::string& file);

public:
  static Run read(const std::string& file, const std::string& json);

};


#endif
