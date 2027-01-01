#include "DiabloModel.hpp"


const DiabloModel DiabloModel::MODEL_31 = DiabloModel(MODEL_31_CYLINDERS, MODEL_31_SECTOR_NANOSECONDS, MODEL_31_WORD_NANOSECONDS,
                                                         SeekCurve(MODEL_31_SEEK_SETTLING_NANOSECONDS, MODEL_31_SEEK_NANOSECONDS_PER_ROOT_TRACK, SEEK_NANOSECONDS_PER_TRACK));
const DiabloModel DiabloModel::MODEL_44 = DiabloModel(MODEL_44_CYLINDERS, MODEL_44_SECTOR_NANOSECONDS, MODEL_44_WORD_NANOSECONDS,
                                                         SeekCurve(MODEL_44_SEEK_SETTLING_NANOSECONDS, MODEL_44_SEEK_NANOSECONDS_PER_ROOT_TRACK, SEEK_NANOSECONDS_PER_TRACK));

DiabloModel::DiabloModel(int cylinders, long long sectorNanoseconds, long long wordNanoseconds, const SeekCurve& seekCurve) :
  _cylinders(cylinders),
  _sectorNanoseconds(sectorNanoseconds),
  _wordNanoseconds(wordNanoseconds),
  _seekCurve(seekCurve)
{
}

int DiabloModel::cylinders() const {
  return _cylinders;
}

long long DiabloModel::sectorNanoseconds() const {
  return _sectorNanoseconds;
}

long long DiabloModel::wordNanoseconds() const {
  return _wordNanoseconds;
}

long long DiabloModel::seekNanoseconds(int tracks) const {
  return _seekCurve.nanoseconds(tracks);
}
