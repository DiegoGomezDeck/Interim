#ifndef InfoText_hpp
#define InfoText_hpp

#include "Room.hpp"
#include "Run.hpp"
#include "credits/Origin.hpp"
#include "panels/InfoLine.hpp"

#include <string>
#include <vector>


class InfoText {
private:
  static InfoLine plain(InfoStyle style, const std::string& text);

  static void addMarked(std::vector<InfoLine>* lines, InfoStyle style, const std::string& text);

  static void addCredit(std::vector<InfoLine>* lines, const std::string& credit);

  static void addOrigins(std::vector<InfoLine>* lines, const std::vector<Origin>& origins);

  static void addMachine(std::vector<InfoLine>* lines, const Run& run);

  static void addTridents(std::vector<InfoLine>* devices, const std::vector<std::string>& tridents);

  static std::string present(bool hasOne, const std::string& one, bool hasOther, const std::string& other);

  static std::string packIn(const std::string& drive);

  static InfoLine field(const std::string& name, const std::string& value);

public:
  static std::vector<InfoLine> of(const Room& room);

  static std::vector<InfoLine> ofTheOnlyAlto(const Run& run);

  static std::vector<InfoLine> ofAltoOfARoom(const Run& run);

  static std::vector<InfoLine> ofAltoOfARoomFromASnapshot(const Run& run);

  static std::vector<InfoLine> devices(const Run& run);

  static std::string model(const Run& run);

  static std::string off();

  static std::string running();

  static std::string halted();

  static std::string halted(const std::string& reason, long long cycles);

};


#endif
