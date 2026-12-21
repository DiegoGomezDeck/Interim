#include "AltoRun.hpp"

#include "ConsoleSessionHost.hpp"
#include "HostAddress.hpp"
#include "RunJSON.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "network/BroadcastInterface.hpp"
#include "network/PacketTrace.hpp"
#include "network/UDPEncapsulation.hpp"
#include "session/ControlRAMSize.hpp"
#include "session/NoEthernetCable.hpp"
#include "session/SystemName.hpp"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <thread>


static const std::string USAGE            = "Usage: ./alto-run.sh <run.json> <seconds> [interface] [host address]\n";
static const std::string ROM_FOLDER       = "/contralto2/ROM";
static const std::string DIGITS           = "0123456789";
static const int         UDP_CABLE_PORT   = 42424;
static const int         FRAME_MILLIS     = 10;
static const int         MILLIS_IN_SECOND = 1000;

int AltoRun::run(const std::vector<std::string>& arguments, std::ostream& out, std::ostream& err) {
  if (arguments.size() < 3 || arguments.size() > 5) {
    err << USAGE;
    return FAILURE;
  }
  try {
    const Run run     = onHostAddress(runIn(arguments[1]), arguments);
    const int seconds = secondsOf(arguments[2]);
    if (run.isOnUDPCable()) {
      runCabled(run, arguments[0], seconds, arguments.size() >= 4 ? arguments[3] : "", out);
    }
    else {
      NoEthernetCable noCable;
      runFor(run, arguments[0], seconds, &noCable, out);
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
  if (arguments.size() < 5) {
    return Run(run);
  }
  if (!HostAddress::isHostAddress(arguments[4])) {
    throw std::invalid_argument("the host address " + HostAddress::complaintAbout("\"" + arguments[4] + "\""));
  }
  return run.onHostAddress(HostAddress::of(arguments[4]));
}

int AltoRun::secondsOf(const std::string& text) {
  if (text.empty() || text.find_first_not_of(DIGITS) != std::string::npos) {
    throw std::invalid_argument("\"" + text + "\" is not a whole number of seconds");
  }
  return std::stoi(text);
}

void AltoRun::runCabled(const Run& run, const std::string& restricted, int seconds, const std::string& interface, std::ostream& out) {
  const BroadcastInterface chosen = BroadcastInterface::onThisMachine(interface);
  UDPEncapsulation         udp(UDP_CABLE_PORT, chosen.address(), chosen.broadcast(), UDP_CABLE_PORT);
  PacketTrace              trace(&udp, out);
  out << "plugged into the UDP cable on " << chosen.name() << ", " << chosen.address() << ", broadcasting to " << chosen.broadcast() << " port " << UDP_CABLE_PORT
      << "\n" << std::flush;
  runFor(run, restricted, seconds, &trace, out);
}

void AltoRun::runFor(const Run& run, const std::string& restricted, int seconds, EthernetCable* cable, std::ostream& out) {
  const AltoSystem&                   system = SystemName::named(run.systemName());
  const ROMFolderPROMs                proms(restricted + ROM_FOLDER, system.promFolder());
  const std::unique_ptr<DiskPackFile> pack0(run.hasDrive0() ? new DiskPackFile(run.drive0In(restricted)) : NULL);
  const std::unique_ptr<DiskPackFile> pack1(run.hasDrive1() ? new DiskPackFile(run.drive1In(restricted)) : NULL);
  ConsoleSessionHost                  host(out);
  InterimSession                      session(&proms, &system, &ControlRAMSize::named(run.controlRAM()), run.hostAddress(), &host);
  if (pack0) {
    session.loadPack(DiskUnit::DP0, pack0.get());
  }
  if (pack1) {
    session.loadPack(DiskUnit::DP1, pack1.get());
  }
  session.plugIntoCable(cable);
  runUntil(session, host.nowMillis() + seconds * MILLIS_IN_SECOND, host);
  out << "ran " << session.cycles() << " cycles\n";
}

void AltoRun::runUntil(InterimSession& session, double endMillis, InterimSessionHost& host) {
  while (!session.isHalted() && host.nowMillis() < endMillis) {
    session.step();
    std::this_thread::sleep_for(std::chrono::milliseconds(FRAME_MILLIS));
  }
}
