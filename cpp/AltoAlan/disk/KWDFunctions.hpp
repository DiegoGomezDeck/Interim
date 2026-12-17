#ifndef KWDFunctions_hpp
#define KWDFunctions_hpp

#include "disk/DiskController.hpp"
#include "disk/DiskFunctions.hpp"


class KWDFunctions : public DiskFunctions {
private:
  static const int INIT_MODIFIER = 037;
  static const int NO_MODIFIER   = 0;

protected:
  int initModifier() const;

public:
  explicit KWDFunctions(DiskController* controller);

  void block();

  void switchedTo();

};


#endif
