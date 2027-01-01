#ifndef TridentModel_hpp
#define TridentModel_hpp

#include "disk/PackGeometry.hpp"
#include "disk/SeekCurve.hpp"


class TridentModel {
public:
  static const TridentModel T80;
  static const TridentModel T300;

private:
  static const int       T80_HEADS                            = 5;
  static const long long T80_SEEK_SETTLING_NANOSECONDS        = 4859250;
  static const long long T300_SEEK_SETTLING_NANOSECONDS       = 4477906;
  static const long long T80_SEEK_NANOSECONDS_PER_ROOT_TRACK  = 1118350;
  static const long long T300_SEEK_NANOSECONDS_PER_ROOT_TRACK = 1513060;
  static const long long T80_SEEK_NANOSECONDS_PER_TRACK       = 22400;
  static const long long T300_SEEK_NANOSECONDS_PER_TRACK      = 9034;

  const SeekCurve _seekCurve;

public:
  explicit TridentModel(const SeekCurve& seekCurve);

  static const TridentModel* of(const PackGeometry& geometry);

  long long seekNanoseconds(int tracks) const;

};


#endif
