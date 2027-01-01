#ifndef SetupText_hpp
#define SetupText_hpp

#include "setup/RoomSetup.hpp"
#include "setup/SetupOrigin.hpp"

#include <string>


class SetupText {
private:
  static const std::string SNAPSHOT;
  static const std::string DEMO;

  const std::string _proposer;

  explicit SetupText(const std::string& proposer);

  static std::string capitalized(const std::string& word);

public:
  static SetupText ofASnapshot();

  static SetupText ofADemo();

  static std::string title();

  static std::string lookAndSound();

  static std::string nothingRuns();

  static std::string start();

  static std::string done();

  static std::string skip();

  static std::string aboutSkipping(bool choosesAStart);

  static std::string wordLabel(const std::string& word);

  std::string origin(SetupOrigin origin) const;

  std::string comesWith() const;

  std::string differences(int differences) const;

  std::string yoursAreKept() const;

  std::string take() const;

  static std::string takeYoursBack();

  std::string proposed(const RoomSetup& setup, const std::string& setting) const;

  std::string staysOff() const;

};


#endif
