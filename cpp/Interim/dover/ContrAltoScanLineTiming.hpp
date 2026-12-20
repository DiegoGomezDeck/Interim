#ifndef ContrAltoScanLineTiming_hpp
#define ContrAltoScanLineTiming_hpp

#include "dover/ScanLineTiming.hpp"


class ContrAltoScanLineTiming : public ScanLineTiming {
private:
  static const long long SCAN_LINES_PER_SECOND = 3500;

public:
  long long scanLineNanoseconds() const;

};


#endif
