#ifndef PiRun_hpp
#define PiRun_hpp

#include "acceptance/MicrocodeRun.hpp"

#include <string>


class PiRun : public MicrocodeRun {
private:
  char characterAt(int decimal) const;

public:
  static const int DECIMALS = 2035;

  explicit PiRun(const PROMImages* proms);

  PiRun(const PiRun&) = delete;

  PiRun& operator=(const PiRun&) = delete;

  bool isSummed() const;

  bool isPictureInItsPlace() const;

  std::string decimals() const;

  std::string screen() const;

  static std::string referenceDecimals();

};


#endif
