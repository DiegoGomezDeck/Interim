#ifndef AltoGroup_hpp
#define AltoGroup_hpp

#include "panels/PageSize.hpp"


class AltoGroup {
private:
  PageSize _size;
  double   _foot;
  double   _way;
  double   _gap;

  AltoGroup(const PageSize& size, double foot, double way, double gap);

public:
  static AltoGroup of(const PageSize& alto);

  static AltoGroup withFoot(const PageSize& size, double foot);

  static AltoGroup thatSpreads(const PageSize& size, double way, double gap);

  const PageSize& size() const;

  bool isLargerThan(const PageSize& alto) const;

  bool spreads() const;

  double heightAt(double zoom) const;

  double foot() const;

  double widthAt(double zoom, double spare) const;

  double widestAt(double zoom) const;

};


#endif
