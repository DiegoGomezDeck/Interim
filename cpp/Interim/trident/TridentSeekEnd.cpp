#include "TridentSeekEnd.hpp"

#include "trident/TridentDrive.hpp"

#include <stddef.h>


TridentSeekEnd::TridentSeekEnd() :
  _drive(NULL)
{
}

void TridentSeekEnd::connect(TridentDrive* drive) {
  _drive = drive;
}

void TridentSeekEnd::fire(long long skew) {
  _drive->endSeek();
}
