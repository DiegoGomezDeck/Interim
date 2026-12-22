#ifndef CabledStation_hpp
#define CabledStation_hpp

#include "Run.hpp"
#include "acceptance/QuietSessionHost.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "display/FrameBuffer.hpp"
#include "files/DiskPackFile.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "input/MouseButton.hpp"
#include "running/RunSession.hpp"
#include "session/InterimSession.hpp"
#include "snapshots/MachineSnapshot.hpp"

#include <string>


class CabledStation {
private:
  QuietSessionHost     _host;
  const ROMFolderPROMs _proms;
  RunSession           _session;

public:
  explicit CabledStation(const Run& run);

  CabledStation(const Run& run, const MachineSnapshot& snapshot);

  CabledStation(const CabledStation&) = delete;

  CabledStation& operator=(const CabledStation&) = delete;

  InterimSession* session();

  void type(const std::string& text);

  void moveMouseTo(const ScreenPoint& point);

  void press(MouseButton button);

  void release(MouseButton button);

  void click(MouseButton button);

  const DiskPackFile& pack() const;

  MachineSnapshot snapshot() const;

  const FrameBuffer& frameBuffer();

  std::string ink(const ScreenArea& area);

  std::string writeScreen(const std::string& file);

};


#endif
