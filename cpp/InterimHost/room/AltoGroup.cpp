#include "AltoGroup.hpp"

#include <algorithm>


AltoGroup::AltoGroup(const PageSize& size, double foot, double way, double gap) :
  _size(size),
  _foot(foot),
  _way(way),
  _gap(gap)
{
}

AltoGroup AltoGroup::of(const PageSize& alto) {
  return AltoGroup(alto, 0, 0, 0);
}

AltoGroup AltoGroup::withFoot(const PageSize& size, double foot) {
  return AltoGroup(size, foot, 0, 0);
}

AltoGroup AltoGroup::thatSpreads(const PageSize& size, double way, double gap) {
  return AltoGroup(size, 0, way, gap);
}

const PageSize& AltoGroup::size() const {
  return _size;
}

bool AltoGroup::isLargerThan(const PageSize& alto) const {
  return _size.width() > alto.width() || _size.height() > alto.height();
}

bool AltoGroup::spreads() const {
  return _way > 0;
}

double AltoGroup::heightAt(double zoom) const {
  return _size.height() * zoom + _foot;
}

double AltoGroup::foot() const {
  return _foot;
}

double AltoGroup::widthAt(double zoom, double spare) const {
  return _size.width() * zoom + std::max(0.0, std::min(spare, widestAt(zoom) - _size.width() * zoom));
}

double AltoGroup::widestAt(double zoom) const {
  return _size.width() * zoom + _way * zoom + _gap;
}
