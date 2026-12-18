package com.consultar.altoalan.filesystem;

public class AltoTime {

   private static final int FIRST_YEAR          = 1901;
   private static final int SECONDS_PER_DAY     = 86400;
   private static final int SECONDS_PER_HOUR    = 3600;
   private static final int SECONDS_PER_MINUTE  = 60;
   private static final int SECONDS_UNIT        = 128;
   private static final int UNITS_PER_DAY       = AltoTime.SECONDS_PER_DAY / AltoTime.SECONDS_UNIT;
   private static final int UNITS_PER_HIGH_WORD = 65536 / AltoTime.SECONDS_UNIT;
   private static final int DAYS_OF_YEAR        = 365;
   private static final int MONTHS              = 12;
   private static final int FEBRUARY            = 2;

   private final short _high;
   private final short _low;

   private int units() {
      return (_high & 0xFFFF) * AltoTime.UNITS_PER_HIGH_WORD + (_low & 0xFFFF) / AltoTime.SECONDS_UNIT;
   }

   private int days() {
      return units() / AltoTime.UNITS_PER_DAY;
   }

   private int secondsOfDay() {
      return units() % AltoTime.UNITS_PER_DAY * AltoTime.SECONDS_UNIT + (_low & 0xFFFF) % AltoTime.SECONDS_UNIT;
   }

   private static boolean isLeap(int year) {
      return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
   }

   private static int daysOfYear(int year) {
      return AltoTime.isLeap(year) ? AltoTime.DAYS_OF_YEAR + 1 : AltoTime.DAYS_OF_YEAR;
   }

   private static int daysOfMonth(int month, int year) {
      int[] monthDays = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
      if (month == AltoTime.FEBRUARY && AltoTime.isLeap(year)) {
         return monthDays[month - 1] + 1;
      }
      return monthDays[month - 1];
   }

   private static String twoDigits(int value) {
      if (value < 10) {
         return "0" + String.valueOf(value);
      }
      return String.valueOf(value);
   }

   private static String date(int days) {
      int year      = AltoTime.FIRST_YEAR;
      int dayOfYear = days;
      while (dayOfYear >= AltoTime.daysOfYear(year)) {
         dayOfYear -= AltoTime.daysOfYear(year);
         year++;
      }
      int month = 1;
      while (month < AltoTime.MONTHS && dayOfYear >= AltoTime.daysOfMonth(month, year)) {
         dayOfYear -= AltoTime.daysOfMonth(month, year);
         month++;
      }
      return String.valueOf(year) + "-" + AltoTime.twoDigits(month) + "-" + AltoTime.twoDigits(dayOfYear + 1);
   }

   private static String timeOfDay(int seconds) {
      final int hours   = seconds / AltoTime.SECONDS_PER_HOUR;
      final int minutes = seconds % AltoTime.SECONDS_PER_HOUR / AltoTime.SECONDS_PER_MINUTE;
      return AltoTime.twoDigits(hours) + ":" + AltoTime.twoDigits(minutes) + ":" + AltoTime.twoDigits(seconds % AltoTime.SECONDS_PER_MINUTE);
   }

   public AltoTime(short high, short low) {
      _high = high;
      _low  = low;
   }

   public final boolean isSet() {
      return (_high & 0xFFFF) != 0 || (_low & 0xFFFF) != 0;
   }

   public final String iso8601() {
      return AltoTime.date(days()) + "T" + AltoTime.timeOfDay(secondsOfDay()) + "Z";
   }

   public void dispose() {
   }

}
