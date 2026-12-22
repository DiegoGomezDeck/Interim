#ifndef HeadlessStation_hpp
#define HeadlessStation_hpp

#include "Run.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "running/SteadyRunClock.hpp"
#include "session/InterimSession.hpp"
#include "snapshots/MachineSnapshot.hpp"

#include <ostream>
#include <string>


class HeadlessStation {
private:
  const std::string    _restricted;
  SteadyRunClock       _clock;
  ConsoleSessionHost   _host;
  const ROMFolderPROMs _proms;
  RunSession           _session;

public:
  HeadlessStation(const Run& run, const std::string& restricted, std::ostream& out);

  HeadlessStation(const Run& run, const MachineSnapshot& snapshot, const std::string& restricted, std::ostream& out);

  HeadlessStation(const HeadlessStation&) = delete;

  HeadlessStation& operator=(const HeadlessStation&) = delete;

  InterimSession* session();

  void type(const std::string& text);

  void saveTridentPack(const std::string& path) const;

  MachineSnapshot snapshot() const;

};


#endif
