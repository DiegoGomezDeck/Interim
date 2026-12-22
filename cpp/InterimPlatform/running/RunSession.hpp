#ifndef RunSession_hpp
#define RunSession_hpp

#include "Run.hpp"
#include "cpu/PROMImages.hpp"
#include "running/RunPacks.hpp"
#include "session/InterimSession.hpp"
#include "session/InterimSessionHost.hpp"

#include <string>


class RunSession {
private:
  const RunPacks _packs;
  InterimSession _session;

public:
  RunSession(const Run& run, const PROMImages* proms, const std::string& restricted, InterimSessionHost* host);

  RunSession(const RunSession&) = delete;

  RunSession& operator=(const RunSession&) = delete;

  InterimSession* session();

  const InterimSession* session() const;

};


#endif
