#ifndef HeadlessStation_hpp
#define HeadlessStation_hpp

#include "Run.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "running/SteadyRunClock.hpp"
#include "screen/ALFont.hpp"
#include "session/InterimSession.hpp"
#include "snapshots/MachineSnapshot.hpp"

#include <ostream>
#include <string>
#include <vector>


class HeadlessStation {
private:
  const std::string    _restricted;
  SteadyRunClock       _clock;
  ConsoleSessionHost   _host;
  const ROMFolderPROMs _proms;
  RunSession           _session;

  std::vector<unsigned char> packBytes() const;

  ALFont sysFont() const;

public:
  HeadlessStation(const Run& run, const std::string& resources, const std::string& restricted, std::ostream& out);

  HeadlessStation(const Run& run, const MachineSnapshot& snapshot, const std::string& resources, const std::string& restricted, std::ostream& out);

  HeadlessStation(const HeadlessStation&) = delete;

  HeadlessStation& operator=(const HeadlessStation&) = delete;

  RunSession* runSession();

  InterimSession* session();

  void type(const std::string& text);

  void savePack(const std::string& path) const;

  void savePicture(const std::string& path);

  bool shows(const std::string& text);

  bool isInSwat();

};


#endif
