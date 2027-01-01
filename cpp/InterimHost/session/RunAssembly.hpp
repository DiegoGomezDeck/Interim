#ifndef RunAssembly_hpp
#define RunAssembly_hpp

#include "Run.hpp"
#include "cpu/PROMImages.hpp"
#include "session/InterimSession.hpp"
#include "session/InterimSessionHost.hpp"
#include "session/PackOpener.hpp"
#include "system/AltoBoards.hpp"

#include <string>


class RunAssembly {
private:
  static DiskPack* tridentPackOf(const std::string& source, PackOpener* packs);

public:
  static AltoBoards boardsOf(const Run& run);

  static InterimSession sessionOf(const Run& run, const PROMImages* proms, InterimSessionHost* host);

  static void loadPacksOf(const Run& run, const std::string& restricted, PackOpener* packs, InterimSession* session);

  static void plugDevicesOf(const Run& run, InterimSession* session);

  static void holdBootKeysOf(const Run& run, InterimSession* session);

  static void startFromScratch(const Run& run, InterimSession* session);

};


#endif
