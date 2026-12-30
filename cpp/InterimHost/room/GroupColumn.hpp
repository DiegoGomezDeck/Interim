#ifndef GroupColumn_hpp
#define GroupColumn_hpp

#include "panels/PageRect.hpp"
#include "room/AltoGroup.hpp"

#include <vector>


class GroupColumn {
private:
  std::vector<AltoGroup> _groups;
  double                 _zoom;
  double                 _left;
  double                 _right;

  static double moreFor(double width, double widest, double spare);

public:
  GroupColumn(const std::vector<AltoGroup>& groups, double zoom);

  double widen(double spare);

  double width() const;

  PageRect placeOf(const AltoGroup& group, double left, double top) const;

};


#endif
