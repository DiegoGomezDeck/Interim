#ifndef ProgressRoom_hpp
#define ProgressRoom_hpp

#include "running/OperatedRoom.hpp"

#include <ostream>
#include <string>


class ProgressRoom : public OperatedRoom {
private:
  static const int REPORTS = 20;
  static const int PERCENT = 100;

  OperatedRoom* const _room;
  const long long     _cycles;
  std::ostream&       _out;
  long long           _ran;
  int                 _reports;

  long long nextReport() const;

  void report();

public:
  ProgressRoom(OperatedRoom* room, long long cycles, std::ostream& out);

  ProgressRoom(const ProgressRoom&) = delete;

  ProgressRoom& operator=(const ProgressRoom&) = delete;

  void runFor(long long cycles) override;

  void type(int station, const std::string& text) override;

  void savePack(int station, const std::string& path) override;

  void saveSnapshot(const std::string& path) override;

  void savePicture(int station, const std::string& path) override;

  bool shows(int station, const std::string& text) override;

  bool isInSwat(int station) override;

};


#endif
