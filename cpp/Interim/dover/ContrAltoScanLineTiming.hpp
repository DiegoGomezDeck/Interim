#ifndef ContrAltoScanLineTiming_hpp
#define ContrAltoScanLineTiming_hpp

#include "dover/ScanLineTiming.hpp"


class ContrAltoScanLineTiming : public ScanLineTiming {
private:
  static const long long SCAN_LINE_NANOSECONDS = 285714;

public:
  long long scanLineNanoseconds() const;

};


#endif
