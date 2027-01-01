#include "TridentModel.hpp"


const TridentModel TridentModel::T80  = TridentModel(SeekCurve(T80_SEEK_SETTLING_NANOSECONDS, T80_SEEK_NANOSECONDS_PER_ROOT_TRACK, T80_SEEK_NANOSECONDS_PER_TRACK));
const TridentModel TridentModel::T300 = TridentModel(SeekCurve(T300_SEEK_SETTLING_NANOSECONDS, T300_SEEK_NANOSECONDS_PER_ROOT_TRACK, T300_SEEK_NANOSECONDS_PER_TRACK));

TridentModel::TridentModel(const SeekCurve& seekCurve) :
  _seekCurve(seekCurve)
{
}

const TridentModel* TridentModel::of(const PackGeometry& geometry) {
  return geometry.heads() > T80_HEADS ? &T300 : &T80;
}

long long TridentModel::seekNanoseconds(int tracks) const {
  return _seekCurve.nanoseconds(tracks);
}
