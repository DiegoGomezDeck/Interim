#ifndef RunJSON_hpp
#define RunJSON_hpp

#include "FlatJSONObject.hpp"
#include "Run.hpp"

#include <string>
#include <vector>


class RunJSON {
private:
  static FlatJSONObject objectOf(const std::string& file, const std::string& json);

  static std::string choice(const std::string& file, const FlatJSONObject& run, const std::string& key, const std::string& first, const std::string& second,
                            const std::string& standard);

  static int hostAddress(const std::string& file, const FlatJSONObject& run);

  static bool isHostAddress(const std::string& text);

  static int octal(const std::string& digits);

  static bool flag(const std::string& file, const FlatJSONObject& run, const std::string& key);

  static std::vector<RunCommand> commands(const std::string& file, const FlatJSONObject& run);

  static RunCommand command(const std::string& file, const FlatJSONObject& command, size_t index);

  static bool isText(const FlatJSONObject& object, const std::string& key);

  static std::string saidOf(const FlatJSONObject& run, const std::string& key);

  static std::string quoted(const std::string& text);

  static std::string nameOf(const std::string& file);

public:
  static Run read(const std::string& file, const std::string& json);

};


#endif
