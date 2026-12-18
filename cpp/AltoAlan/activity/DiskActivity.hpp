#ifndef DiskActivity_hpp
#define DiskActivity_hpp


class DiskActivity {
public:
  static const int UNKNOWN = -1;

private:
  int _wordsRead;
  int _wordsWritten;
  int _cylinderChanges;
  int _cylinder;
  int _head;
  int _sector;

  void moveTo(int cylinder, int head, int sector);

public:
  DiskActivity();

  int wordsRead() const;

  int wordsWritten() const;

  int cylinderChanges() const;

  int cylinder() const;

  int head() const;

  int sector() const;

  void readWord(int cylinder, int head, int sector);

  void wroteWord(int cylinder, int head, int sector);

  void clear();

};


#endif
