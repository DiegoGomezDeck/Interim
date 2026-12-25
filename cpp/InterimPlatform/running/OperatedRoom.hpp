#ifndef OperatedRoom_hpp
#define OperatedRoom_hpp

#include <string>


class OperatedRoom {
public:
  virtual ~OperatedRoom() {
  }

  virtual void runFor(long long cycles) = 0;

  virtual void type(int station, const std::string& text) = 0;

  virtual void savePack(int station, const std::string& path) = 0;

  virtual void saveSnapshot(const std::string& path) = 0;

  virtual void savePicture(int station, const std::string& path) = 0;

  virtual bool shows(int station, const std::string& text) = 0;

  virtual bool isInSwat(int station) = 0;

};


#endif
