#ifndef Origins_hpp
#define Origins_hpp

#include "Origin.hpp"
#include "Room.hpp"
#include "Run.hpp"

#include <string>
#include <vector>


class Origins {
private:
  static const std::string ALTO_FILES;
  static const std::string BITSAVERS;
  static const std::string CHM;
  static const std::string CONTRALTO;
  static const std::string CONTRALTO_2;
  static const std::string PARC_ARCHIVE;

  static Origin pack(const std::string& path, const std::string& site, const std::string& account, const std::string& link);

  static Origin good(const std::string& name, const std::string& site, const std::string& account, const std::string& link);

  static Origin fromContrAlto2(const std::string& name);

  static Origin fromContrAlto(const std::string& name);

  static Origin fromAltoFiles(const std::string& name);

  static Origin repairedByAltoFiles(const std::string& name);

  static Origin fromBitsavers(const std::string& name, const std::string& file);

  static Origin convertedFromCHM(const std::string& name, const std::string& image);

  static Origin copiedFromCHM(const std::string& name, const std::string& image);

  static Origin assembledFrom(const std::string& name, const std::string& site, const std::string& files, const std::string& link);

  static std::vector<std::string> packsOf(const Run& run);

  static bool has(const std::vector<Origin>& origins, const std::string& path);

  static void addOnce(std::vector<Origin>* origins, const std::vector<Origin>& known, const std::string& path);

public:
  Origins() = delete;

  static std::string introduction();

  static std::vector<Origin> packs();

  static std::vector<Origin> proms();

  static std::vector<Origin> all();

  static std::vector<Origin> of(const Room& room);

};


#endif
