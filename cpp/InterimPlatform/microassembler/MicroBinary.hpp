#ifndef MicroBinary_hpp
#define MicroBinary_hpp

#include <string>


class MicroBinary {
private:
  std::string _bytes;

  void write(int word);

  void write(const std::string& name);

  void writeAddress(int memory, int lines);

public:
  static constexpr int CONSTANTS         = 1;
  static constexpr int MICROINSTRUCTIONS = 2;
  static constexpr int REGISTERS         = 3;

  MicroBinary();

  void defineMemory(int memory, int bits, const std::string& name);

  void writeConstant(int address, unsigned short constant);

  void writeMicroInstruction(int address, unsigned int word);

  void name(int memory, int place, const std::string& name);

  std::string bytes() const;

};


#endif
