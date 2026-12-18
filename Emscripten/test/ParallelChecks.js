const { Report } = require('./Report');

class ParallelChecks {
  constructor(concurrency, write) {
    this.concurrency = concurrency;
    this.write       = write;
  }

  async run(checks, first = []) {
    const outputs = checks.map(() => ({ lines: [], ended: false }));
    const reports = outputs.map(output => new Report(line => output.lines.push(line)));
    const order   = startOrder(checks, first);
    let next      = 0;
    let written   = 0;
    const writeTheEnded = () => {
      for (; written < outputs.length && outputs[written].ended; written++) {
        outputs[written].lines.forEach(line => this.write(line));
      }
    };
    const runner = async () => {
      while (next < order.length) {
        const index = order[next++];
        await runToTheEnd(checks[index], reports[index]);
        outputs[index].ended = true;
        writeTheEnded();
      }
    };
    await Promise.all(Array.from({ length: Math.min(this.concurrency, checks.length) }, runner));
    return reports.reduce((failures, report) => failures + report.failures, 0);
  }
}

function startOrder(checks, first) {
  const indexes = checks.map((check, index) => index);
  const isFirst = index => first.includes(checks[index]);
  return indexes.filter(isFirst).concat(indexes.filter(index => !isFirst(index)));
}

async function runToTheEnd(check, report) {
  try {
    await check(report);
  }
  catch (error) {
    report.check('tests run to the end', false, error.message);
  }
}

module.exports = { ParallelChecks };
