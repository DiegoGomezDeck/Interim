#ifndef BandLevels_hpp
#define BandLevels_hpp

#include <vector>


class BandLevels {
private:
  std::vector<double> _levels;

public:
  static const std::vector<double> EDGES;

  explicit BandLevels(const std::vector<double>& decibels);

  double level(int band) const;

};


#endif
