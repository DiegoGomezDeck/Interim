#ifndef Trackpad_hpp
#define Trackpad_hpp

#include "input/TrackpadListener.hpp"
#include "panels/PagePoint.hpp"

#include <map>


class Trackpad {
public:
  static constexpr double TAP_MILLIS = 300;
  static constexpr double TAP_REACH  = 16;

private:
  TrackpadListener* const  _listener;
  std::map<int, PagePoint> _places;
  int                      _fingers;
  PagePoint                _place;
  double                   _beganMillis;
  bool                     _mayBeTap;

  void beginGesture(double millis);

  bool isFollowed(int finger) const;

  bool isTapSoFar(int finger, const PagePoint& place, double millis) const;

  bool isSoon(double millis) const;

  bool isWithinReach(int finger, const PagePoint& place) const;

  void drag(const PagePoint& place);

public:
  explicit Trackpad(TrackpadListener* listener);

  void began(int finger, const PagePoint& place, double millis);

  void moved(int finger, const PagePoint& place, double millis);

  void ended(int finger, double millis);

  void cancelled(int finger);

};


#endif
