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
  static const std::string HOST_ADDRESS;
  static const int         DEFAULT_HOST_ADDRESS;
  static const std::string POWER;
  static const std::string PRINTER;
  static const std::string DOVER;
  static const std::string UTILITY_PORT;
  static const std::string TRIDENT;
  static const int         TRIDENT_DRIVES;
  static const std::string ROMS;
  static const std::string ROMS_FOLDER;
  static const std::string ROM_FOLDER_LETTERS;

  static FlatJSONObject objectOf(const std::string& file, const std::string& json);

  static std::string choice(const std::string& owner, const FlatJSONObject& run, const std::string& key, const std::string& first, const std::string& second,
                            const std::string& standard);

  static int hostAddress(const std::string& owner, const FlatJSONObject& run);

  static std::string power(const std::string& owner, const FlatJSONObject& run);

  static bool isPower(const std::string& text);

  static bool printsOnDover(const std::string& owner, const FlatJSONObject& run);

  static std::string utilityPort(const std::string& owner, const FlatJSONObject& run);

  static bool isFitted(const std::string& owner, const FlatJSONObject& run, const std::string& key, const std::string& device);

  static std::vector<std::string> tridents(const std::string& owner, const FlatJSONObject& run);

  static bool hasTridentDrive(const FlatJSONObject& run);

  static std::string roms(const std::string& owner, const FlatJSONObject& run);

  static bool isROMFolder(const std::string& text);

  static bool isROMFolderName(const std::string& name);

  static std::string pack(const std::string& owner, const FlatJSONObject& run, const std::string& key, const std::string& named);

  static std::string quoted(const std::string& text);

public:
  static Run read(const std::string& file, const std::string& json);

  static std::string nameOf(const std::string& file);

  static Run runOf(const std::string& owner, const std::string& file, const FlatJSONObject& run);

};


#endif
