#include "doctest.h"

#include "panels/BackToLobby.hpp"


TEST_CASE("BackToLobby asks whether to go back to the lobby and says what goes on") {
  CHECK(BackToLobby::question() == "Back to the Lobby?");
  CHECK(BackToLobby::confirmation() == "Back to the Lobby");
}

TEST_CASE("BackToLobby warns that the only Alto of a run is switched off") {
  CHECK(BackToLobby::warning(1) == "The Alto is switched off, and whatever it had in memory is lost.");
}

TEST_CASE("BackToLobby warns that every Alto of a room is switched off") {
  CHECK(BackToLobby::warning(2) == "The Altos are switched off, and whatever they had in memory is lost.");
}
