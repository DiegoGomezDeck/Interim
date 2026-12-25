#ifndef InfoText_hpp
#define InfoText_hpp

#include "Room.hpp"
#include "Run.hpp"
#include "credits/Origin.hpp"
#include "panels/InfoLine.hpp"
#include "session/Speed.hpp"

#include <string>
#include <vector>


class InfoText {
private:
  static InfoLine plain(InfoStyle style, const std::string& text);

  static void addMarked(std::vector<InfoLine>* lines, InfoStyle style, const std::string& text);

  static void addCredit(std::vector<InfoLine>* lines, const std::string& credit);

  static void addOrigins(std::vector<InfoLine>* lines, const std::vector<Origin>& origins);

  static std::string drive(int unit, const std::string& pack);

public:
  static std::vector<InfoLine> of(const Room& room);

  static std::vector<InfoLine> ofAlto(const Run& run);

  static std::string off();

  static std::string running();

  static std::string runningAt(const Speed& speed);

  static std::string halted(const std::string& reason, long long cycles);

};


#endif
