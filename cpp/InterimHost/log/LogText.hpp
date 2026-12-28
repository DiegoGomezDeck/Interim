#ifndef LogText_hpp
#define LogText_hpp

#include "Room.hpp"
#include "session/Speed.hpp"

#include <string>


class LogText {
private:
  static std::string starts(const Room& room, const std::string& start);

  static std::string quoted(const std::string& name);

  static std::string rounded(double number);

public:
  static std::string of(const std::string& event);

  static std::string version(const std::string& version);

  static std::string startsFromScratch(const Room& room);

  static std::string startsFromSnapshot(const Room& room, const std::string& snapshot);

  static std::string notStarted(const std::string& reason);

  static std::string ready(const std::string& alto, double millis);

  static std::string slow(const Speed& speed);

  static std::string backToRealTime(double slowMillis);

  static std::string halted(const std::string& alto, const std::string& reason, long long cycles);

  static std::string hostWaited(double millis);

  static std::string snapshotSaved(const std::string& snapshot);

  static std::string snapshotNotSaved(const std::string& reason);

  static std::string snapshotRefused(const std::string& snapshot, const std::string& reason);

  static std::string peerJoined(const std::string& address);

  static std::string peerLeft(const std::string& address);

  static std::string couldNotSendTo(const std::string& peer);

};


#endif
