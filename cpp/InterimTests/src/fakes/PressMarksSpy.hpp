#ifndef PressMarksSpy_hpp
#define PressMarksSpy_hpp

#include "press/PressMarks.hpp"

#include <sstream>
#include <string>
#include <vector>


class PressMarksSpy : public PressMarks {
private:
  std::vector<std::string> _marks;

public:
  PressMarksSpy() :
  _marks()
  {
  }

  void showCharacter(int fontSet, int font, int character, double x, double y) override {
    std::ostringstream mark;
    mark << (char) character << " " << fontSet << "/" << font << " at " << x << "," << y;
    _marks.push_back(mark.str());
  }

  void showRectangle(double x, double y, double width, double height) override {
    std::ostringstream mark;
    mark << "rectangle " << width << "x" << height << " at " << x << "," << y;
    _marks.push_back(mark.str());
  }

  const std::vector<std::string>& marks() const {
    return _marks;
  }

};


#endif
