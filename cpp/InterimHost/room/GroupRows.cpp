#include "GroupRows.hpp"

#include "SharedConversions.hpp"

#include <algorithm>
#include <limits>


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
  double zoom   = std::numeric_limits<double>::max();
  double height = 0;
  double free   = area.rect().height() - (rows() + 1) * titles.gapAbove() - rows() * lanes.height();
  for (const std::vector<AltoGroup>& row : _rows) {
    const int groups = SharedConversions::toInt(row.size());
    zoom = std::min(zoom, (area.rect().width() - (groups + 1) * titles.gapBeside() - groups * lanes.beside()) / widthOf(row));
    height += tallestOf(row).size().height();
    free -= tallestOf(row).foot();
  }
  return std::min(zoom, free / height);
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

std::vector<double> GroupRows::narrowestColumnsOf(const std::vector<std::vector<AltoGroup>>& rows, double zoom) {
  std::vector<double> columns(rows.front().size(), 0);
  for (const std::vector<AltoGroup>& row : rows) {
    for (size_t column = 0; column < row.size(); column++) {
      columns[column] = std::max(columns[column], row[column].size().width() * zoom);
    }
  }
  return columns;
}

double GroupRows::widestOf(const std::vector<std::vector<AltoGroup>>& rows, size_t column, double zoom) {
  double widest = 0;
  for (const std::vector<AltoGroup>& row : rows) {
    widest = std::max(widest, row[column].widestAt(zoom));
  }
  return widest;
}

double GroupRows::spareOf(const std::vector<double>& columns, double free) {
  double spare = free;
  for (double column : columns) {
    spare -= column;
  }
  return spare;
}

std::vector<double> GroupRows::columnsOf(const std::vector<std::vector<AltoGroup>>& rows, double free, double zoom) {
  std::vector<double> columns = narrowestColumnsOf(rows, zoom);
  double              spare   = std::max(0.0, spareOf(columns, free));
  for (size_t column = 0; column < columns.size(); column++) {
    const double more = std::max(0.0, std::min(spare, widestOf(rows, column, zoom) - columns[column]));
    columns[column] += more;
    spare -= more;
  }
  return columns;
}

std::vector<double> GroupRows::columnsFor(const std::vector<AltoGroup>& row, double free, double zoom) const {
  const std::vector<std::vector<AltoGroup>> aligned = rowsAsLongAs(row);
  if (spareOf(narrowestColumnsOf(aligned, zoom), free) < -ROUNDS) {
    return columnsOf({ row }, free, zoom);
  }
  return columnsOf(aligned, free, zoom);
}

std::vector<PageRect> GroupRows::spreadIn(const AltoPage& area, double zoom, const TitlePlace& titles, const RowLanes& lanes) const {
  const double above     = lanes.above() + titles.spaceAbove();
  double       rowsAlone = 0;
  for (const std::vector<AltoGroup>& row : _rows) {
    rowsAlone += above + tallestOf(row).heightAt(zoom) + lanes.below();
  }
  const double          gapOfRows = (area.rect().height() - rowsAlone) / (rows() + 1);
  std::vector<PageRect> places;
  double                top = area.rect().minY() + gapOfRows;
  for (const std::vector<AltoGroup>& row : _rows) {
    const int                 groups  = SharedConversions::toInt(row.size());
    const std::vector<double> columns = columnsFor(row, area.rect().width() - (groups + 1) * titles.gapBeside() - groups * lanes.beside(), zoom);
    double                    taken   = groups * (titles.spaceBeside() + lanes.beside());
    for (double column : columns) {
      taken += column;
    }
    const double gap  = (area.rect().width() - taken) / (groups + 1);
    double       left = area.rect().minX() + gap;
    for (size_t index = 0; index < row.size(); index++) {
      const double width = row[index].widthAt(zoom, columns[index] - row[index].size().width() * zoom);
      places.push_back(PageRect(left + titles.spaceBeside(), top + above, width, row[index].heightAt(zoom)));
      left += titles.spaceBeside() + columns[index] + lanes.beside() + gap;
    }
    top += above + tallestOf(row).heightAt(zoom) + lanes.below() + gapOfRows;
  }
  return places;
}
