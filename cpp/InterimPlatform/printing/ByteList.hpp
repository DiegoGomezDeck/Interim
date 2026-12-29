#ifndef ByteList_hpp
#define ByteList_hpp

#include "printing/ByteSink.hpp"

#include <vector>


class ByteList : public ByteSink {
private:
  std::vector<unsigned char> _bytes;

public:
  ByteList();

  void add(int value) override;

  const std::vector<unsigned char>& bytes() const;

};


#endif
