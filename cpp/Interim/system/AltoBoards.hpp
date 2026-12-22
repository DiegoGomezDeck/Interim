#ifndef AltoBoards_hpp
#define AltoBoards_hpp


class AltoBoards {
private:
  const bool _trident;
  const bool _orbit;

public:
  static AltoBoards none();

  static AltoBoards withTrident();

  static AltoBoards withOrbit();

  static AltoBoards withTridentAndOrbit();

  AltoBoards(bool trident, bool orbit);

  bool hasTrident() const;

  bool hasOrbit() const;

};


#endif
