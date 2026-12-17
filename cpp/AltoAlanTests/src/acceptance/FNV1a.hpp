#ifndef FNV1a_hpp
#define FNV1a_hpp


class FNV1a {
private:
  unsigned int _hash;

public:
  FNV1a();

  void add(unsigned int word, int bytes);

  void addWord16(unsigned short word);

  unsigned int hash() const;

};


#endif
