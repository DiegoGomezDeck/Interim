#include "SeekCurve.hpp"


SeekCurve::SeekCurve(long long settlingNanoseconds, long long nanosecondsPerRootTrack, long long nanosecondsPerTrack) :
  _settlingNanoseconds(settlingNanoseconds),
  _nanosecondsPerRootTrack(nanosecondsPerRootTrack),
  _nanosecondsPerTrack(nanosecondsPerTrack)
{
}

long long SeekCurve::nanoseconds(int tracks) const {
  return _settlingNanoseconds + squareRoot(_nanosecondsPerRootTrack * _nanosecondsPerRootTrack * tracks) + _nanosecondsPerTrack * tracks;
}

long long SeekCurve::squareRoot(long long number) {
  long long root = number;
  long long next = (root + 1) / 2;
  while (next < root) {
    root = next;
    next = (root + number / root) / 2;
  }
  return root;
}
