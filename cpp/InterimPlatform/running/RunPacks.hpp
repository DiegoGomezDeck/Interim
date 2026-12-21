#ifndef RunPacks_hpp
#define RunPacks_hpp

#include "Run.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "session/InterimSession.hpp"

#include <memory>
#include <string>


class RunPacks {
private:
  const std::unique_ptr<DiskPackFile> _pack0;
  const std::unique_ptr<DiskPackFile> _pack1;

  static void load(InterimSession* session, DiskUnit unit, DiskPackFile* pack);

public:
  RunPacks(const Run& run, const std::string& restricted);

  RunPacks(const RunPacks&) = delete;

  RunPacks& operator=(const RunPacks&) = delete;

  void loadInto(InterimSession* session) const;

};


#endif
