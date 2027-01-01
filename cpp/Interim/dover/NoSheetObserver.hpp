#ifndef NoSheetObserver_hpp
#define NoSheetObserver_hpp

#include "dover/SheetObserver.hpp"


class NoSheetObserver : public SheetObserver {
public:
  void sheetFed(long long cycle) override;

};


#endif
