#ifndef TridentGeometry_hpp
#define TridentGeometry_hpp


class TridentGeometry {
public:
  static const TridentGeometry T80;
  static const TridentGeometry T300;

private:
  int _cylinders;
  int _heads;
  int _sectors;

public:
  TridentGeometry(int cylinders, int heads, int sectors);

  int cylinders() const;

  int heads() const;

  int sectors() const;

  int sectorIndex(int cylinder, int head, int sector) const;

  int sectorCount() const;

};


#endif
