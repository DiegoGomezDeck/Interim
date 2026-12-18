#include "AltoTime.hpp"


AltoTime::AltoTime(unsigned short high, unsigned short low) :
  _high(high),
  _low(low)
{
}

bool AltoTime::isSet() const {
  return _high != 0 || _low != 0;
}

int AltoTime::units() const {
  return _high * UNITS_PER_HIGH_WORD + _low / SECONDS_UNIT;
}

int AltoTime::days() const {
  return units() / UNITS_PER_DAY;
}

int AltoTime::secondsOfDay() const {
  return units() % UNITS_PER_DAY * SECONDS_UNIT + _low % SECONDS_UNIT;
}

bool AltoTime::isLeap(int year) {
  return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int AltoTime::daysOfYear(int year) {
  return isLeap(year) ? DAYS_OF_YEAR + 1 : DAYS_OF_YEAR;
}

int AltoTime::daysOfMonth(int month, int year) {
  const int monthDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  if (month == FEBRUARY && isLeap(year)) {
    return monthDays[month - 1] + 1;
  }
  return monthDays[month - 1];
}

std::string AltoTime::twoDigits(int value) {
  if (value < 10) {
    return "0" + std::to_string(value);
  }
  return std::to_string(value);
}

std::string AltoTime::date(int days) {
  int year      = FIRST_YEAR;
  int dayOfYear = days;
  while (dayOfYear >= daysOfYear(year)) {
    dayOfYear -= daysOfYear(year);
    year++;
  }
  int month = 1;
  while (month < MONTHS && dayOfYear >= daysOfMonth(month, year)) {
    dayOfYear -= daysOfMonth(month, year);
    month++;
  }
  return std::to_string(year) + "-" + twoDigits(month) + "-" + twoDigits(dayOfYear + 1);
}

std::string AltoTime::timeOfDay(int seconds) {
  const int hours   = seconds / SECONDS_PER_HOUR;
  const int minutes = seconds % SECONDS_PER_HOUR / SECONDS_PER_MINUTE;
  return twoDigits(hours) + ":" + twoDigits(minutes) + ":" + twoDigits(seconds % SECONDS_PER_MINUTE);
}

std::string AltoTime::iso8601() const {
  return date(days()) + "T" + timeOfDay(secondsOfDay()) + "Z";
}
