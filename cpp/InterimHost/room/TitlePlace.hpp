#ifndef TitlePlace_hpp
#define TitlePlace_hpp

#include "panels/PageRect.hpp"


class TitlePlace {
protected:
  static constexpr double SPACE = 22;
  static constexpr double BAR   = 20;
  static constexpr double GAP   = 8;

  static double lengthOn(const PageRect& screen);

public:
  static const TitlePlace& above();

  static const TitlePlace& turned();

  virtual ~TitlePlace() {
  }

  virtual bool isTurned() const = 0;

  virtual double gapBeside() const = 0;

  virtual double gapAbove() const = 0;

  virtual PageRect titleOf(const PageRect& screen) const = 0;

  bool fitsBeside(const PageRect& screen, const PageRect& page) const;

};


#endif
