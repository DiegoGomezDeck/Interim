#ifndef RoomSetup_hpp
#define RoomSetup_hpp

#include "SetupValues.hpp"
#include "setup/KeptSetup.hpp"
#include "setup/SetupOrigin.hpp"

#include <string>


class RoomSetup {
private:
  const KeptSetup   _kept;
  const SetupValues _last;
  const SetupValues _proposal;

  SetupValues silencedValues() const;

public:
  RoomSetup(const KeptSetup& kept, const SetupValues& last, const SetupValues& proposal);

  SetupValues values() const;

  SetupValues taking(const SetupValues& chosen) const;

  SetupOrigin origin() const;

  bool asks() const;

  bool skips() const;

  const SetupValues& proposal() const;

  bool differs(const std::string& setting) const;

  int differences() const;

  bool staysOff(const std::string& setting) const;

  KeptSetup started(const SetupValues& values, bool skips) const;

};


#endif
