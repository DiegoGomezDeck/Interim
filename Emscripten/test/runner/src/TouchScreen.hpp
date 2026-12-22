#ifndef TouchScreen_hpp
#define TouchScreen_hpp

#include "JSON.hpp"
#include "Page.hpp"

#include <vector>


class TouchScreen {
public:
  struct Finger {
    double x;
    double y;
    int    id = 0;
  };

private:
  const Page& _page;

  static JSON touchPoints(const std::vector<Finger>& fingers);

public:
  explicit TouchScreen(const Page& page);

  static Finger middleOf(const JSON& box, int id = 0);

  void start(const std::vector<Finger>& fingers) const;

  void move(const std::vector<Finger>& fingers) const;

  void end() const;

  void tap(const Finger& finger) const;

  void drag(const Finger& from, int stepPixels, int steps) const;

};


#endif
