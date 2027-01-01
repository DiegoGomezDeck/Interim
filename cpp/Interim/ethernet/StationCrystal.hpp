#ifndef StationCrystal_hpp
#define StationCrystal_hpp


class StationCrystal {
private:
  static const int CYCLES_IN_A_MILLION      = 1000000;
  static const int TOLERANCE_PER_MILLION    = 200;
  static const int NEXT_STATION_PER_MILLION = 61;
  static const int NEVER                    = 0x7FFFFFFF;

  const int _gainedPerMillion;

public:
  explicit StationCrystal(int station);

  int cyclesToNextGain(long long cycles) const;

};


#endif
