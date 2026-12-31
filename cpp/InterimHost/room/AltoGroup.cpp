#include "AltoGroup.hpp"


AltoGroup::AltoGroup(const SpreadingWidth& left, const SpreadingWidth& right, double height, double foot) :
  _left(left),
  _right(right),
  _height(height),
  _foot(foot)
{
}

AltoGroup AltoGroup::of(const PageSize& alto) {
  return withFoot(alto, 0);
}

AltoGroup AltoGroup::withFoot(const PageSize& size, double foot) {
  return AltoGroup(SpreadingWidth::none(), SpreadingWidth::fixed(size.width()), size.height(), foot);
}

AltoGroup AltoGroup::withLeft(const SpreadingWidth& left, const PageSize& alto) {
  return AltoGroup(left, SpreadingWidth::fixed(alto.width()), alto.height(), 0);
}

AltoGroup AltoGroup::thatSpreads(const PageSize& alto, double way, double gap) {
  return AltoGroup(SpreadingWidth::none(), SpreadingWidth::from(alto.width(), way, gap), alto.height(), 0);
}

std::vector<AltoGroup> AltoGroup::equalTo(const AltoGroup& group, int groups) {
  std::vector<AltoGroup> equal;
  for (int index = 0; index < groups; index++) {
    equal.push_back(group);
  }
  return equal;
}

std::vector<AltoGroup> AltoGroup::withoutSpreading(const std::vector<AltoGroup>& groups) {
  std::vector<AltoGroup> still;
  for (const AltoGroup& group : groups) {
    still.push_back(AltoGroup(SpreadingWidth::fixed(group._left.least()), SpreadingWidth::fixed(group._right.least()), group._height, group._foot));
  }
  return still;
}

const SpreadingWidth& AltoGroup::left() const {
  return _left;
}

const SpreadingWidth& AltoGroup::right() const {
  return _right;
}

PageSize AltoGroup::size() const {
  return PageSize(_left.least() + _right.least(), _height);
}

bool AltoGroup::isLargerThan(const PageSize& alto) const {
  return size().width() > alto.width() || _height > alto.height();
}

bool AltoGroup::spreads() const {
  return _left.spreads() || _right.spreads();
}

double AltoGroup::heightAt(double zoom) const {
  return _height * zoom + _foot;
}

double AltoGroup::foot() const {
  return _foot;
}

double AltoGroup::leftOfTheAltoIn(const PageRect& group, double zoom) const {
  return _left.isNone() ? group.minX() : group.maxX() - _right.leastAt(zoom);
}
