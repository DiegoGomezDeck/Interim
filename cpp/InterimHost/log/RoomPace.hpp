#ifndef RoomPace_hpp
#define RoomPace_hpp

#include "session/MillisClock.hpp"
#include "session/Speed.hpp"

#include <map>
#include <optional>
#include <set>


class RoomPace {
private:
  MillisClock* const    _clock;
  std::map<int, Speed>  _late;
  std::set<int>         _stopped;
  bool                  _isSlow;
  std::optional<double> _turningSinceMillis;
  double                _slowSinceMillis;
  double                _slowMillis;

  void measure(int machine, const Speed& speed);

  bool turns();

  void turn(double sinceMillis);

public:
  explicit RoomPace(MillisClock* clock);

  bool ran(int machine, const Speed& speed);

  void stopped(int machine);

  void started(int machine);

  bool isSlow() const;

  double slowMillis() const;

  const Speed& slowest() const;

};


#endif
