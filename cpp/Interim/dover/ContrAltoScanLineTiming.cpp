#include "ContrAltoScanLineTiming.hpp"

#include "timing/AltoTiming.hpp"


long long ContrAltoScanLineTiming::scanLineNanoseconds() const {
  return AltoTiming::NANOSECONDS_PER_SECOND / SCAN_LINES_PER_SECOND;
}
