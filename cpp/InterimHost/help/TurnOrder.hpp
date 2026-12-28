#ifndef TurnOrder_hpp
#define TurnOrder_hpp

#include <optional>
#include <vector>


class TurnOrder {
private:
  const std::vector<int> _machines;

  int size() const;

public:
  explicit TurnOrder(const std::vector<int>& machines);

  std::optional<int> turnOf(int machine, int current) const;

};


#endif
