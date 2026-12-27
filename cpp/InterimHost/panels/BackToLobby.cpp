#include "BackToLobby.hpp"


static const std::string QUESTION             = "Back to the Lobby?";
static const std::string ONE_SWITCHED_OFF     = "The Alto is switched off, and whatever it had in memory is lost.";
static const std::string SEVERAL_SWITCHED_OFF = "The Altos are switched off, and whatever they had in memory is lost.";
static const std::string CONFIRMATION         = "Back to the Lobby";

std::string BackToLobby::question() {
  return QUESTION;
}

std::string BackToLobby::warning(int altos) {
  return altos == 1 ? ONE_SWITCHED_OFF : SEVERAL_SWITCHED_OFF;
}

std::string BackToLobby::confirmation() {
  return CONFIRMATION;
}
