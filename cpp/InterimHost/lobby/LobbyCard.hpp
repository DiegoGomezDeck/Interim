#ifndef LobbyCard_hpp
#define LobbyCard_hpp

#include "Background.hpp"
#include "ResourceFiles.hpp"
#include "Room.hpp"
#include "Run.hpp"
#include "room/LobbyIcon.hpp"

#include <string>
#include <vector>


class LobbyCard {
private:
  const Room                     _room;
  const int                      _altoCount;
  const std::vector<std::string> _details;
  const std::vector<LobbyIcon>   _icons;
  const std::vector<std::string> _missingPacks;
  const std::string              _screenshot;

  LobbyCard(const Room& room, int altoCount, const std::vector<std::string>& details, const std::string& folder, const std::string& restricted, const ResourceFiles* files);

public:
  static LobbyCard ofRoom(const Room& room, const std::string& folder, const std::string& restricted, const ResourceFiles* files);

  static LobbyCard ofRun(const Room& run, const std::string& folder, const std::string& restricted, const ResourceFiles* files);

  const std::string& name() const;

  const std::string& description() const;

  int altoCount() const;

  std::string altos() const;

  const std::vector<std::string>& details() const;

  const std::vector<LobbyIcon>& icons() const;

  const std::string& backportLabel() const;

  const std::string& entry() const;

  const Background& background() const;

  bool isAvailable() const;

  std::string note() const;

  std::string explanation() const;

  bool hasScreenshot() const;

  const std::string& screenshot() const;

};


#endif
