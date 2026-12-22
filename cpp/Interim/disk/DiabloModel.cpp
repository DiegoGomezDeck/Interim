#include "DiabloModel.hpp"


const DiabloModel DiabloModel::MODEL_31 = DiabloModel(MODEL_31_CYLINDERS, MODEL_31_SECTOR_NANOSECONDS, MODEL_31_WORD_NANOSECONDS);
const DiabloModel DiabloModel::MODEL_44 = DiabloModel(MODEL_44_CYLINDERS, MODEL_44_SECTOR_NANOSECONDS, MODEL_44_WORD_NANOSECONDS);

DiabloModel::DiabloModel(int cylinders, long long sectorNanoseconds, long long wordNanoseconds) :
  _cylinders(cylinders),
  _sectorNanoseconds(sectorNanoseconds),
  _wordNanoseconds(wordNanoseconds)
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
