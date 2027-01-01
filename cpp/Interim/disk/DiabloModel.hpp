#ifndef DiabloModel_hpp
#define DiabloModel_hpp


class DiabloModel {
public:
  static const int         MODEL_44_WORD_TIMES = 359;
  static const DiabloModel MODEL_31;
  static const DiabloModel MODEL_44;

private:
  static const int       MODEL_31_WORD_TIMES                      = 347;
  static const int       MODEL_31_CYLINDERS                       = 203;
  static const int       MODEL_44_CYLINDERS                       = 406;
  static const long long MODEL_31_SECTOR_NANOSECONDS              = 3333333;
  static const long long MODEL_44_SECTOR_NANOSECONDS              = 2083333;
  static const long long MODEL_31_WORD_NANOSECONDS                = MODEL_31_SECTOR_NANOSECONDS / MODEL_31_WORD_TIMES;
  static const long long MODEL_44_WORD_NANOSECONDS                = 5800;
  static const long long MODEL_31_SEEK_SETTLING_NANOSECONDS       = 15000000;
  static const long long MODEL_44_SEEK_SETTLING_NANOSECONDS       = 8000000;
  static const long long MODEL_31_SEEK_NANOSECONDS_PER_ROOT_TRACK = 8600000;
  static const long long MODEL_44_SEEK_NANOSECONDS_PER_ROOT_TRACK = 3000000;

  const int       _cylinders;
  const long long _sectorNanoseconds;
  const long long _wordNanoseconds;
  const long long _seekSettlingNanoseconds;
  const long long _seekNanosecondsPerRootTrack;

  static long long squareRoot(long long number);

public:
  DiabloModel(int cylinders, long long sectorNanoseconds, long long wordNanoseconds, long long seekSettlingNanoseconds, long long seekNanosecondsPerRootTrack);

  int cylinders() const;

  long long sectorNanoseconds() const;

  long long wordNanoseconds() const;

  long long seekNanoseconds(int tracks) const;

};


#endif
