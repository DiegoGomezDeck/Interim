#include "AltoRun.hpp"

#include "ConsoleRun.hpp"
#include "HostAddress.hpp"
#include "RunJSON.hpp"
#include "network/BroadcastInterface.hpp"
#include "network/PacketTrace.hpp"
#include "network/UDPEncapsulation.hpp"
#include "session/NoEthernetCable.hpp"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>


static const std::string USAGE          = "Usage: ./alto-run.sh <run.json> <seconds> [interface] [host address]\n";
static const std::string DIGITS         = "0123456789";
static const int         UDP_CABLE_PORT = 42424;

int AltoRun::run(const std::vector<std::string>& arguments, RunClock* clock, std::ostream& out, std::ostream& err) {
  if (arguments.size() < 4 || arguments.size() > 6) {
    err << USAGE;
    return FAILURE;
  }
  try {
    const Run run     = onHostAddress(runIn(arguments[2]), arguments);
    const int seconds = secondsOf(arguments[3]);
    if (run.isOnUDPCable()) {
      runCabled(run, arguments[0], arguments[1], seconds, arguments.size() >= 5 ? arguments[4] : "", clock, out);
    }
    else {
      NoEthernetCable noCable;
      runFor(run, arguments[0], arguments[1], seconds, &noCable, clock, out);
    }
    return SUCCESS;
  }
  catch (const std::exception& exception) {
    err << "alto-run: " << exception.what() << "\n";
    return FAILURE;
  }
}

Run AltoRun::runIn(const std::string& path) {
  std::ifstream file(path);
  if (!file) {
    throw std::runtime_error("cannot read the run " + path);
  }
  const std::string json((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
  return RunJSON::read(std::filesystem::path(path).filename().string(), json);
}

Run AltoRun::onHostAddress(const Run& run, const std::vector<std::string>& arguments) {
  if (arguments.size() < 6) {
    return Run(run);
  }
  if (!HostAddress::isHostAddress(arguments[5])) {
    throw std::invalid_argument("the host address " + HostAddress::complaintAbout("\"" + arguments[5] + "\""));
  }
  return run.onHostAddress(HostAddress::of(arguments[5]));
}

int AltoRun::secondsOf(const std::string& text) {
  if (text.empty() || text.find_first_not_of(DIGITS) != std::string::npos) {
    throw std::invalid_argument("\"" + text + "\" is not a whole number of seconds");
  }
  return std::stoi(text);
}

void AltoRun::runCabled(const Run& run, const std::string& resources, const std::string& restricted, int seconds, const std::string& interface, RunClock* clock, std::ostream& out) {
  const BroadcastInterface chosen = BroadcastInterface::onThisMachine(interface);
  UDPEncapsulation         udp(UDP_CABLE_PORT, chosen.address(), chosen.broadcast(), UDP_CABLE_PORT);
  PacketTrace              trace(&udp, out);
  out << "plugged into the UDP cable on " << chosen.name() << ", " << chosen.address() << ", broadcasting to " << chosen.broadcast() << " port " << UDP_CABLE_PORT
      << "\n" << std::flush;
  runFor(run, resources, restricted, seconds, &trace, clock, out);
}

void AltoRun::runFor(const Run& run, const std::string& resources, const std::string& restricted, int seconds, EthernetCable* cable, RunClock* clock, std::ostream& out) {
  ConsoleRun(run, resources, restricted, cable, clock, out).runFor(seconds);
}
