#ifndef LobbyIcons_hpp
#define LobbyIcons_hpp

#include "LobbyIcon.hpp"
#include "NamedSnapshot.hpp"
#include "Room.hpp"

#include <vector>


class LobbyIcons {
private:
  static bool hasPrinter(const Room& room);

public:
  static std::vector<LobbyIcon> of(const Room& room, const std::vector<NamedSnapshot>& ready);

};


#endif
