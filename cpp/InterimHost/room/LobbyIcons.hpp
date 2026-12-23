#ifndef LobbyIcons_hpp
#define LobbyIcons_hpp

#include "LobbyIcon.hpp"
#include "NamedSnapshot.hpp"
#include "Room.hpp"

#include <vector>


class LobbyIcons {
private:
  static bool isAboutSmalltalk(const Run& run);

  static bool isAboutGames(const Run& run);

  static bool hasSound(const Run& run);

  static bool hasPrinter(const Run& run);

  static bool anyOf(const Room& room, bool (*has)(const Run& run));

public:
  static std::vector<LobbyIcon> of(const Room& room, const std::vector<NamedSnapshot>& ready);

};


#endif
