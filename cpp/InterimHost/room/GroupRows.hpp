#ifndef GroupRows_hpp
#define GroupRows_hpp

#include "panels/PageRect.hpp"
#include "room/AltoGroup.hpp"
#include "room/AltoPage.hpp"
#include "room/GroupColumn.hpp"
#include "room/RowLanes.hpp"
#include "room/TitlePlace.hpp"

#include <vector>


class GroupRows {
private:
  static constexpr double ROUNDS = 1e-6;

  std::vector<std::vector<AltoGroup>> _rows;

  explicit GroupRows(const std::vector<std::vector<AltoGroup>>& rows);

  static GroupRows evenly(const std::vector<AltoGroup>& groups, int rows);

  static void addSplits(const std::vector<AltoGroup>& groups, size_t from, int rows, const std::vector<std::vector<AltoGroup>>& above, std::vector<GroupRows>* splits);

  static double widthOf(const std::vector<AltoGroup>& row);

  static const AltoGroup& tallestOf(const std::vector<AltoGroup>& row);

  std::vector<std::vector<AltoGroup>> rowsAsLongAs(const std::vector<AltoGroup>& row) const;

  static std::vector<GroupColumn> narrowestColumnsOf(const std::vector<std::vector<AltoGroup>>& rows, double zoom);

  static double spareOf(const std::vector<GroupColumn>& columns, double free);

  static std::vector<GroupColumn> columnsOf(const std::vector<std::vector<AltoGroup>>& rows, double free, double zoom);

  std::vector<GroupColumn> columnsFor(const std::vector<AltoGroup>& row, double free, double zoom) const;

public:
  static std::vector<GroupRows> of(const std::vector<AltoGroup>& groups);

  static std::vector<GroupRows> evenOf(const std::vector<AltoGroup>& groups);

  int rows() const;

  int longest() const;

  double widthAt(double zoom, const TitlePlace& titles, const RowLanes& lanes) const;

  double heightAt(double zoom, const TitlePlace& titles, const RowLanes& lanes) const;

  double zoomIn(const AltoPage& area, const TitlePlace& titles, const RowLanes& lanes) const;

  std::vector<PageRect> spreadIn(const AltoPage& area, double zoom, const TitlePlace& titles, const RowLanes& lanes) const;

};


#endif
