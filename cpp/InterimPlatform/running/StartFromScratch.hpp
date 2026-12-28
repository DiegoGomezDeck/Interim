#ifndef StartFromScratch_hpp
#define StartFromScratch_hpp

#include "running/RoomStart.hpp"

#include <string>


class StartFromScratch : public RoomStart {
private:
  const std::string _restricted;

public:
  explicit StartFromScratch(const std::string& restricted);

  RunSession sessionOf(const Room& room, int machine, const PROMImages* proms, InterimSessionHost* host) const override;

  bool isFromScratch() const override;

};


#endif
