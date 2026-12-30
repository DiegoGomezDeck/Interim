#ifndef AltoIIPROMFolderFake_hpp
#define AltoIIPROMFolderFake_hpp

#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/PROMImagesFake.hpp"

#include <filesystem>
#include <fstream>
#include <string>


class AltoIIPROMFolderFake {
private:
  static void write(const PROMImagesFake& proms, const std::string& prom, const std::filesystem::path& folder) {
    std::ofstream file(folder / prom, std::ios::binary);
    for (int address = 0; address < proms.size(prom); address++) {
      file.put((char) proms.read(prom, address));
    }
  }

  static void writeRunning(const std::filesystem::path& systemFolder, const std::filesystem::path& romFolder) {
    const PROMImagesFake proms = AltoIIPROMImagesFake::running();
    std::filesystem::create_directories(systemFolder);
    for (const char* prom : {"U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62", "C0", "C1", "C2", "C3"}) {
      write(proms, prom, systemFolder);
    }
    write(proms, "ACSOURCE.OLD", romFolder);
  }

public:
  static void writeRunning(const std::filesystem::path& romFolder) {
    writeRunning(romFolder / "AltoII", romFolder);
  }

  static void writeRunningFlat(const std::filesystem::path& folder) {
    writeRunning(folder, folder);
  }

};


#endif
