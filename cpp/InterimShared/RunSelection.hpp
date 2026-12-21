#ifndef RunSelection_hpp
#define RunSelection_hpp

#include "Run.hpp"
#include "RunCatalogue.hpp"

#include <string>
#include <vector>


class RunSelection {
private:
  static const std::string SHOW_ALL;
  static const std::string SHOW_FEATURED;

  const RunCatalogue* _catalogue;
  std::vector<int>    _featured;
  std::vector<int>    _all;
  bool                _showsAll;

  RunSelection(const RunCatalogue* catalogue, bool keepsTheUDPCable);

  void select(bool keepsTheUDPCable);

  const std::vector<int>& rows() const;

public:
  explicit RunSelection(const RunCatalogue* catalogue);

  static RunSelection withoutTheUDPCable(const RunCatalogue* catalogue);

  bool showsAll() const;

  int size() const;

  const Run& run(int row) const;

  int catalogueIndex(int row) const;

  bool canToggle() const;

  std::string toggleTitle() const;

  void toggle();

};


#endif
