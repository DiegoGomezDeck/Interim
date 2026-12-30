#ifndef AltoRun_hpp
#define AltoRun_hpp

#include "Run.hpp"
#include "running/RunClock.hpp"
#include "session/EthernetCable.hpp"

#include <ostream>
#include <string>
#include <vector>


class AltoRun {
private:
  static const int SUCCESS = 0;
  static const int FAILURE = 1;

  static Run runIn(const std::string& path);

  static Run onHostAddress(const Run& run, const std::vector<std::string>& arguments);

  static int secondsOf(const std::string& text);

  static void runFor(const Run& run, const std::string& resources, const std::string& restricted, int seconds, EthernetCable* cable, RunClock* clock, std::ostream& out);

  static void runCabled(const Run& run, const std::string& resources, const std::string& restricted, int seconds, const std::string& interface, RunClock* clock, std::ostream& out);

public:
  static int run(const std::vector<std::string>& arguments, RunClock* clock, std::ostream& out, std::ostream& err);

};


#endif
