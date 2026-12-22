#ifndef ChildProcess_hpp
#define ChildProcess_hpp

#include <string>
#include <sys/types.h>
#include <utility>
#include <vector>


class ChildProcess {
public:
  using Command     = std::vector<std::string>;
  using Environment = std::vector<std::pair<std::string, std::string>>;

  struct Ended {
    int         status;
    std::string output;
  };

private:
  static const int NOT_STARTED         = -1;
  static const int STOP_TIMEOUT_MILLIS = 5000;

  pid_t       _pid;
  int         _output;
  std::string _read;

  static bool isSetIn(const Environment& more, const std::string& variable);

  bool hasEnded() const;

  void stop() const;

  static pid_t spawn(const Command& command, const Environment& more, int output, bool errorToo);

public:
  ChildProcess(const Command& command, const Environment& more);

  ChildProcess(const ChildProcess&) = delete;

  ChildProcess& operator=(const ChildProcess&) = delete;

  ~ChildProcess();

  std::string readLine();

  static Ended run(const Command& command);

  static bool runs(const Command& command);

};


#endif
