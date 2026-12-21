#ifndef PackGeometry_hpp
#define PackGeometry_hpp


class PackGeometry {
public:
  static const PackGeometry T80;
  static const PackGeometry T300;

private:
  int _cylinders;
  int _heads;
  int _sectors;

public:
  PackGeometry(int cylinders, int heads, int sectors);

  int cylinders() const;

  int heads() const;

  int sectors() const;

  int sectorIndex(int cylinder, int head, int sector) const;

  int sectorCount() const;

};


#endif
