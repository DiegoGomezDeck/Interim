#ifndef AltoGroup_hpp
#define AltoGroup_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "room/SpreadingWidth.hpp"

#include <vector>


class AltoGroup {
private:
  SpreadingWidth _left;
  SpreadingWidth _right;
  double         _height;
  double         _foot;

  AltoGroup(const SpreadingWidth& left, const SpreadingWidth& right, double height, double foot);

public:
  static AltoGroup of(const PageSize& alto);

  static AltoGroup withFoot(const PageSize& size, double foot);

  static AltoGroup withLeft(const SpreadingWidth& left, const PageSize& alto);

  static AltoGroup thatSpreads(const PageSize& alto, double way, double gap);

  static std::vector<AltoGroup> equalTo(const AltoGroup& group, int groups);

  static std::vector<AltoGroup> withoutSpreading(const std::vector<AltoGroup>& groups);

  const SpreadingWidth& left() const;

  const SpreadingWidth& right() const;

  PageSize size() const;

  bool isLargerThan(const PageSize& alto) const;

  bool spreads() const;

  double heightAt(double zoom) const;

  double foot() const;

  double leftOfTheAltoIn(const PageRect& group, double zoom) const;

};


#endif
