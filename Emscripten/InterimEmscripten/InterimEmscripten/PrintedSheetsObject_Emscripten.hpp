#ifndef PrintedSheetsObject_Emscripten_hpp
#define PrintedSheetsObject_Emscripten_hpp

#include "room/PrintedSheets.hpp"

#include <emscripten/val.h>

#include <vector>


class PrintedSheetsObject_Emscripten {
private:
  static emscripten::val of(const PrintedSheets& sheets);

public:
  static emscripten::val of(const std::vector<PrintedSheets>& places);

};


#endif
