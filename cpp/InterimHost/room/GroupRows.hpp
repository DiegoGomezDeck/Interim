#ifndef GroupRows_hpp
#define GroupRows_hpp

#include "panels/PageRect.hpp"
#include "room/AltoGroup.hpp"
#include "room/AltoPage.hpp"
#include "room/RowLanes.hpp"
#include "room/TitlePlace.hpp"

#include <vector>


class GroupRows {
private:
  std::vector<std::vector<AltoGroup>> _rows;

  explicit GroupRows(const std::vector<std::vector<AltoGroup>>& rows);

  static GroupRows evenly(const std::vector<AltoGroup>& groups, int rows);

  static void addSplits(const std::vector<AltoGroup>& groups, size_t from, int rows, const std::vector<std::vector<AltoGroup>>& above, std::vector<GroupRows>* splits);

  static double widthOf(const std::vector<AltoGroup>& row);

  static const AltoGroup& tallestOf(const std::vector<AltoGroup>& row);

  static std::vector<double> widthsOf(const std::vector<AltoGroup>& row, double free, double zoom);

public:
  static std::vector<GroupRows> of(const std::vector<AltoGroup>& groups);

  int rows() const;

  double zoomIn(const AltoPage& area, const TitlePlace& titles, const RowLanes& lanes) const;

  std::vector<PageRect> spreadIn(const AltoPage& area, double zoom, const TitlePlace& titles, const RowLanes& lanes) const;

};


#endif
