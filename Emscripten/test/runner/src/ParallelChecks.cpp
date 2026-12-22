#include "ParallelChecks.hpp"

#include "Interruption.hpp"

#include <algorithm>
#include <exception>
#include <thread>


ParallelChecks::ParallelChecks(int concurrency, const Write& write) :
  _concurrency(concurrency),
  _write(write)
{
}

int ParallelChecks::run(const std::vector<Check*>& checks, const std::vector<Check*>& first) {
  std::vector<Output>                  outputs(checks.size());
  std::vector<std::unique_ptr<Report>> reports;
  for (Output& output : outputs) {
    reports.push_back(std::make_unique<Report>([&output](const std::string& line) { output.lines.push_back(line); }));
  }
  const std::vector<size_t> order   = startOrder(checks, first);
  size_t                    next    = 0;
  size_t                    written = 0;
  std::mutex                mutex;
  const auto                runner  = [&]() {
    std::unique_lock<std::mutex> lock(mutex);
    while (next < order.size() && !Interruption::came()) {
      const size_t index = order[next++];
      lock.unlock();
      runToTheEnd(*checks[index], *reports[index]);
      lock.lock();
      outputs[index].ended = true;
      for (; written < outputs.size() && outputs[written].ended; written++) {
        for (const std::string& line : outputs[written].lines) {
          _write(line);
        }
      }
    }
  };
  std::vector<std::thread> runners;
  const size_t             runnerCount = std::min(static_cast<size_t>(_concurrency), checks.size());
  for (size_t each = 0; each < runnerCount; each++) {
    runners.emplace_back(runner);
  }
  for (std::thread& each : runners) {
    each.join();
  }
  int failures = 0;
  for (const auto& report : reports) {
    failures += report->failures();
  }
  return failures;
}

std::vector<size_t> ParallelChecks::startOrder(const std::vector<Check*>& checks, const std::vector<Check*>& first) {
  std::vector<size_t> firstOnes;
  std::vector<size_t> others;
  for (size_t index = 0; index < checks.size(); index++) {
    const bool isFirst = std::find(first.begin(), first.end(), checks[index]) != first.end();
    (isFirst ? firstOnes : others).push_back(index);
  }
  firstOnes.insert(firstOnes.end(), others.begin(), others.end());
  return firstOnes;
}

void ParallelChecks::runToTheEnd(Check& check, Report& report) {
  try {
    check.run(report);
  }
  catch (const std::exception& error) {
    report.check("tests run to the end", false, error.what());
  }
}
