#include "GroupRows.hpp"

#include "SharedConversions.hpp"

#include <algorithm>


GroupRows::GroupRows(const std::vector<std::vector<AltoGroup>>& rows) :
  _rows(rows)
{
}

std::vector<GroupRows> GroupRows::of(const std::vector<AltoGroup>& groups) {
  std::vector<GroupRows> arrangements;
  for (int rows = 1; rows <= SharedConversions::toInt(groups.size()); rows++) {
    arrangements.push_back(evenly(groups, rows));
    addSplits(groups, 0, rows, {}, &arrangements);
  }
  return arrangements;
}

std::vector<GroupRows> GroupRows::evenOf(const std::vector<AltoGroup>& groups) {
  std::vector<GroupRows> arrangements;
  for (int rows = 1; rows <= SharedConversions::toInt(groups.size()); rows++) {
    arrangements.push_back(evenly(groups, rows));
  }
  return arrangements;
}

GroupRows GroupRows::evenly(const std::vector<AltoGroup>& groups, int rows) {
  const int                           machines = SharedConversions::toInt(groups.size());
  std::vector<std::vector<AltoGroup>> split;
  size_t                              next = 0;
  for (int row = 0; row < rows; row++) {
    const int              inTheRow = machines / rows + (row < machines % rows ? 1 : 0);
    std::vector<AltoGroup> placed;
    for (int column = 0; column < inTheRow; column++) {
      placed.push_back(groups[next++]);
    }
    split.push_back(placed);
  }
  return GroupRows(split);
}

void GroupRows::addSplits(const std::vector<AltoGroup>& groups, size_t from, int rows, const std::vector<std::vector<AltoGroup>>& above, std::vector<GroupRows>* splits) {
  std::vector<AltoGroup> row;
  for (size_t next = from; next < groups.size(); next++) {
    row.push_back(groups[next]);
    const int                           left  = SharedConversions::toInt(groups.size() - next) - 1;
    std::vector<std::vector<AltoGroup>> split = above;
    split.push_back(row);
    if (rows == 1 && left == 0) {
      splits->push_back(GroupRows(split));
    }
    if (rows > 1 && left >= rows - 1) {
      addSplits(groups, next + 1, rows - 1, split, splits);
    }
  }
}

int GroupRows::rows() const {
  return SharedConversions::toInt(_rows.size());
}

int GroupRows::longest() const {
  int longest = 0;
  for (const std::vector<AltoGroup>& row : _rows) {
    longest = std::max(longest, SharedConversions::toInt(row.size()));
  }
  return longest;
}

double GroupRows::widthAt(double zoom, const TitlePlace& titles, const RowLanes& lanes) const {
  double width = 0;
  for (const std::vector<AltoGroup>& row : _rows) {
    width = std::max(width, widthOf(row) * zoom + SharedConversions::toInt(row.size()) * (titles.spaceBeside() + lanes.beside()));
  }
  return width;
}

double GroupRows::heightAt(double zoom, const TitlePlace& titles, const RowLanes& lanes) const {
  double height = 0;
  for (const std::vector<AltoGroup>& row : _rows) {
    height += lanes.above() + titles.spaceAbove() + tallestOf(row).heightAt(zoom) + lanes.below();
  }
  return height;
}

double GroupRows::widthOf(const std::vector<AltoGroup>& row) {
  double width = 0;
  for (const AltoGroup& group : row) {
    width += group.size().width();
  }
  return width;
}

const AltoGroup& GroupRows::tallestOf(const std::vector<AltoGroup>& row) {
  size_t tallest = 0;
  for (size_t index = 1; index < row.size(); index++) {
    if (row[index].size().height() > row[tallest].size().height()) {
      tallest = index;
    }
  }
  return row[tallest];
}

double GroupRows::zoomIn(const AltoPage& area, const TitlePlace& titles, const RowLanes& lanes) const {
  double height = 0;
  double free   = area.rect().height() - (rows() + 1) * titles.gapAbove() - rows() * lanes.height();
  for (const std::vector<AltoGroup>& row : _rows) {
    height += tallestOf(row).size().height();
    free -= tallestOf(row).foot();
  }
  double zoom = free / height;
  for (const std::vector<AltoGroup>& row : _rows) {
    const int groups = SharedConversions::toInt(row.size());
    zoom             = std::min(zoom, (area.rect().width() - (groups + 1) * titles.gapBeside() - groups * lanes.beside()) / widthOf(row));
  }
  return zoom;
}

std::vector<std::vector<AltoGroup>> GroupRows::rowsAsLongAs(const std::vector<AltoGroup>& row) const {
  std::vector<std::vector<AltoGroup>> rows;
  for (const std::vector<AltoGroup>& other : _rows) {
    if (other.size() == row.size()) {
      rows.push_back(other);
    }
  }
  return rows;
}

std::vector<GroupColumn> GroupRows::narrowestColumnsOf(const std::vector<std::vector<AltoGroup>>& rows, double zoom) {
  std::vector<GroupColumn> columns;
  for (size_t column = 0; column < rows.front().size(); column++) {
    std::vector<AltoGroup> groups;
    for (const std::vector<AltoGroup>& row : rows) {
      groups.push_back(row[column]);
    }
    columns.push_back(GroupColumn(groups, zoom));
  }
  return columns;
}

double GroupRows::spareOf(const std::vector<GroupColumn>& columns, double free) {
  double spare = free;
  for (const GroupColumn& column : columns) {
    spare -= column.width();
  }
  return spare;
}

std::vector<GroupColumn> GroupRows::columnsOf(const std::vector<std::vector<AltoGroup>>& rows, double free, double zoom) {
  std::vector<GroupColumn> columns = narrowestColumnsOf(rows, zoom);
  double                   spare   = std::max(0.0, spareOf(columns, free));
  for (GroupColumn& column : columns) {
    spare = column.widen(spare);
  }
  return columns;
}

std::vector<GroupColumn> GroupRows::columnsFor(const std::vector<AltoGroup>& row, double free, double zoom) const {
  const std::vector<std::vector<AltoGroup>> aligned = rowsAsLongAs(row);
  if (spareOf(narrowestColumnsOf(aligned, zoom), free) < -ROUNDS) {
    return columnsOf({ row }, free, zoom);
  }
  return columnsOf(aligned, free, zoom);
}

std::vector<PageRect> GroupRows::spreadIn(const AltoPage& area, double zoom, const TitlePlace& titles, const RowLanes& lanes) const {
  const double          above     = lanes.above() + titles.spaceAbove();
  const double          gapOfRows = (area.rect().height() - heightAt(zoom, titles, lanes)) / (rows() + 1);
  std::vector<PageRect> places;
  double                top = area.rect().minY() + gapOfRows;
  for (const std::vector<AltoGroup>& row : _rows) {
    const int                      groups  = SharedConversions::toInt(row.size());
    const std::vector<GroupColumn> columns = columnsFor(row, area.rect().width() - (groups + 1) * titles.gapBeside() - groups * lanes.beside(), zoom);
    double                         taken   = groups * (titles.spaceBeside() + lanes.beside());
    for (const GroupColumn& column : columns) {
      taken += column.width();
    }
    const double gap  = (area.rect().width() - taken) / (groups + 1);
    double       left = area.rect().minX() + gap;
    for (size_t index = 0; index < row.size(); index++) {
      places.push_back(columns[index].placeOf(row[index], left + titles.spaceBeside(), top + above));
      left += titles.spaceBeside() + columns[index].width() + lanes.beside() + gap;
    }
    top += above + tallestOf(row).heightAt(zoom) + lanes.below() + gapOfRows;
  }
  return places;
}
