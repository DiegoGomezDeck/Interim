#ifndef InfoText_hpp
#define InfoText_hpp

#include "Room.hpp"
#include "Run.hpp"
#include "panels/InfoLine.hpp"
#include "session/Speed.hpp"

#include <string>
#include <vector>


class InfoText {
private:
  static std::vector<InfoLine> withHelp(const Run& run, const std::string& help);

  static InfoLine plain(InfoStyle style, const std::string& text);

  static void addMarked(std::vector<InfoLine>* lines, InfoStyle style, const std::string& text);

  static void addCredit(std::vector<InfoLine>* lines, const std::string& credit);

  static std::string drive(int unit, const std::string& pack);

public:
  static std::vector<InfoLine> of(const Run& run);

  static std::vector<InfoLine> of(const Room& room, int machine);

  static std::string running();

  static std::string runningAt(const Speed& speed);

  static std::string halted(const std::string& reason, long long cycles);

};


#endif
