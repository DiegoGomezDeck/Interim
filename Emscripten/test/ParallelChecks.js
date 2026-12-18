const { Report } = require('./Report');

class ParallelChecks {
  constructor(concurrency, write) {
    this.concurrency = concurrency;
    this.write       = write;
  }

  async run(checks) {
    const outputs = checks.map(() => ({ lines: [], ended: false }));
    const reports = outputs.map(output => new Report(line => output.lines.push(line)));
    let next      = 0;
    let written   = 0;
    const writeTheEnded = () => {
      for (; written < outputs.length && outputs[written].ended; written++) {
        outputs[written].lines.forEach(line => this.write(line));
      }
    };
    const runner = async () => {
      while (next < checks.length) {
        const index = next++;
        await runToTheEnd(checks[index], reports[index]);
        outputs[index].ended = true;
        writeTheEnded();
      }
    };
    await Promise.all(Array.from({ length: Math.min(this.concurrency, checks.length) }, runner));
    return reports.reduce((failures, report) => failures + report.failures, 0);
  }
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
