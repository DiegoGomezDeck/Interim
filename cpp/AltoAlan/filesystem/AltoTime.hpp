#ifndef AltoTime_hpp
#define AltoTime_hpp

#include <string>


class AltoTime {
private:
  static const int FIRST_YEAR          = 1901;
  static const int SECONDS_PER_DAY     = 86400;
  static const int SECONDS_PER_HOUR    = 3600;
  static const int SECONDS_PER_MINUTE  = 60;
  static const int SECONDS_UNIT        = 128;
  static const int UNITS_PER_DAY       = SECONDS_PER_DAY / SECONDS_UNIT;
  static const int UNITS_PER_HIGH_WORD = 65536 / SECONDS_UNIT;
  static const int DAYS_OF_YEAR        = 365;
  static const int MONTHS              = 12;
  static const int FEBRUARY            = 2;

  const unsigned short _high;
  const unsigned short _low;

  int units() const;

  int days() const;

  int secondsOfDay() const;

  static bool isLeap(int year);

  static int daysOfYear(int year);

  static int daysOfMonth(int month, int year);

  static std::string twoDigits(int value);

  static std::string date(int days);

  static std::string timeOfDay(int seconds);

public:
  AltoTime(unsigned short high, unsigned short low);

  bool isSet() const;

  std::string iso8601() const;

};


#endif
