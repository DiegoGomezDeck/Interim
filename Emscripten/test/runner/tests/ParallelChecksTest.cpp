#include "doctest.h"

#include "FunctionCheck.hpp"
#include "ParallelChecks.hpp"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <future>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>


namespace {
  class WrittenLines {
  private:
    std::mutex               _mutex;
    std::vector<std::string> _lines;

  public:
    ParallelChecks::Write write() {
      return [this](const std::string& line) {
        std::lock_guard<std::mutex> lock(_mutex);
        _lines.push_back(line);
      };
    }

    std::vector<std::string> lines() {
      std::lock_guard<std::mutex> lock(_mutex);
      return _lines;
    }

  };

  class CheckList {
  private:
    std::vector<std::unique_ptr<Check>> _checks;

  public:
    Check* add(FunctionCheck::Run run) {
      _checks.push_back(std::make_unique<FunctionCheck>(run));
      return _checks.back().get();
    }

    std::vector<Check*> all() const {
      std::vector<Check*> checks;
      for (const auto& check : _checks) {
        checks.push_back(check.get());
      }
      return checks;
    }

  };

  void passing(Report& report, const std::string& name) {
    report.check(name, true, "it");
  }
}

TEST_CASE("ParallelChecks writes the lines of each check in the order of the checks, though a later one ends first") {
  WrittenLines       written;
  CheckList          checks;
  std::promise<void> secondEnded;
  std::future<void>  secondHasEnded = secondEnded.get_future();
  checks.add([&secondHasEnded](Report& report) {
    secondHasEnded.wait();
    passing(report, "first");
  });
  checks.add([&secondEnded](Report& report) {
    report.log("INFO second");
    passing(report, "second");
    secondEnded.set_value();
  });
  ParallelChecks(2, written.write()).run(checks.all());
  CHECK(written.lines() == std::vector<std::string>{ "PASS first (got it)", "INFO second", "PASS second (got it)" });
}

TEST_CASE("ParallelChecks runs as many checks at a time as its concurrency, and no more") {
  std::atomic<int> running(0);
  std::atomic<int> most(0);
  CheckList        checks;
  for (int check = 0; check < 7; check++) {
    checks.add([&running, &most](Report&) {
      const int now = ++running;
      int       seen = most.load();
      while (now > seen && !most.compare_exchange_weak(seen, now)) {
      }
      std::this_thread::sleep_for(std::chrono::milliseconds(10));
      running--;
    });
  }
  ParallelChecks(3, [](const std::string&) {}).run(checks.all());
  CHECK(most.load() == 3);
}

TEST_CASE("ParallelChecks writes the lines of the checks that have ended, and of every one before them, while later ones still run") {
  WrittenLines       written;
  CheckList          checks;
  std::promise<void> secondMayEnd;
  std::future<void>  secondCanEnd = secondMayEnd.get_future();
  checks.add([](Report& report) { passing(report, "first"); });
  checks.add([&secondCanEnd](Report& report) {
    secondCanEnd.wait();
    passing(report, "second");
  });
  std::thread run([&written, &checks]() { ParallelChecks(1, written.write()).run(checks.all()); });
  while (written.lines().empty()) {
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
  }
  CHECK(written.lines() == std::vector<std::string>{ "PASS first (got it)" });
  secondMayEnd.set_value();
  run.join();
  CHECK(written.lines() == std::vector<std::string>{ "PASS first (got it)", "PASS second (got it)" });
}

TEST_CASE("ParallelChecks answers how many checks failed in all its checks") {
  CheckList checks;
  checks.add([](Report& report) { report.check("one", false, "it"); });
  checks.add([](Report& report) { report.check("two", true, "it"); });
  checks.add([](Report& report) {
    report.check("three", false, "it");
    report.check("four", false, "it");
  });
  CHECK(ParallelChecks(2, [](const std::string&) {}).run(checks.all()) == 3);
}

TEST_CASE("ParallelChecks fails a check that throws as a test that did not run to the end, and runs the others") {
  WrittenLines written;
  CheckList    checks;
  checks.add([](Report& report) {
    passing(report, "before");
    throw std::runtime_error("page closed");
  });
  checks.add([](Report& report) { passing(report, "after"); });
  const int failures = ParallelChecks(1, written.write()).run(checks.all());
  CHECK(written.lines() == std::vector<std::string>{ "PASS before (got it)", "FAIL tests run to the end (got page closed)", "PASS after (got it)" });
  CHECK(failures == 1);
}

TEST_CASE("ParallelChecks starts the checks it is told to start first before the others, and still writes the lines in the order of the checks") {
  std::vector<std::string> started;
  WrittenLines             written;
  CheckList                checks;
  const auto               named = [&started](const std::string& name) {
    return [&started, name](Report& report) {
      started.push_back(name);
      passing(report, name);
    };
  };
  checks.add(named("short"));
  Check* const longCheck = checks.add(named("long"));
  checks.add(named("other"));
  ParallelChecks(1, written.write()).run(checks.all(), { longCheck });
  CHECK(started == std::vector<std::string>{ "long", "short", "other" });
  CHECK(written.lines() == std::vector<std::string>{ "PASS short (got it)", "PASS long (got it)", "PASS other (got it)" });
}
