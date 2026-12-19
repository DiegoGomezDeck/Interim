#ifndef KSECFunctions_hpp
#define KSECFunctions_hpp

#include "disk/DiskController.hpp"
#include "disk/DiskFunctions.hpp"


class KSECFunctions : public DiskFunctions {
private:
  static const int NO_MODIFIER = 0;

protected:
  int initModifier() const;

public:
  explicit KSECFunctions(DiskController* controller);

  void block();

  void switchedTo();

};


#endif
