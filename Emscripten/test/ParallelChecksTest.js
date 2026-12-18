const test = require('node:test');
const assert = require('node:assert');
const { ParallelChecks } = require('./ParallelChecks');

function settled() {
  let settle;
  const promise = new Promise(resolve => settle = resolve);
  return { promise, settle };
}

function checkPassingAfter(name, promise) {
  return async report => {
    await promise;
    report.check(name, true, 'it');
  };
}

test('writes the lines of each check in the order of the checks, though a later one ends first', async () => {
  const lines = [];
  const first = settled();
  const run   = new ParallelChecks(2, line => lines.push(line)).run([
    checkPassingAfter('first', first.promise),
    async report => {
      report.log('INFO second');
      report.check('second', true, 'it');
      first.settle();
    }
  ]);
  await run;
  assert.deepStrictEqual(lines, ['PASS first (got it)', 'INFO second', 'PASS second (got it)']);
});

test('runs as many checks at a time as its concurrency, and no more', async () => {
  let running = 0;
  let most    = 0;
  const check = async () => {
    running++;
    most = Math.max(most, running);
    await new Promise(resolve => setTimeout(resolve, 10));
    running--;
  };
  await new ParallelChecks(3, () => {}).run(Array(7).fill(check));
  assert.strictEqual(most, 3);
});

test('writes the lines of the checks that have ended, and of every one before them, while later ones still run', async () => {
  const lines  = [];
  const second = settled();
  const run    = new ParallelChecks(1, line => lines.push(line)).run([
    async report => report.check('first', true, 'it'),
    checkPassingAfter('second', second.promise)
  ]);
  await new Promise(resolve => setImmediate(resolve));
  assert.deepStrictEqual(lines, ['PASS first (got it)']);
  second.settle();
  await run;
  assert.deepStrictEqual(lines, ['PASS first (got it)', 'PASS second (got it)']);
});

test('answers how many checks failed in all its checks', async () => {
  const failures = await new ParallelChecks(2, () => {}).run([
    async report => report.check('one', false, 'it'),
    async report => report.check('two', true, 'it'),
    async report => {
      report.check('three', false, 'it');
      report.check('four', false, 'it');
    }
  ]);
  assert.strictEqual(failures, 3);
});

test('fails a check that throws as a test that did not run to the end, and runs the others', async () => {
  const lines    = [];
  const failures = await new ParallelChecks(1, line => lines.push(line)).run([
    async report => {
      report.check('before', true, 'it');
      throw new Error('page closed');
    },
    async report => report.check('after', true, 'it')
  ]);
  assert.deepStrictEqual(lines, ['PASS before (got it)', 'FAIL tests run to the end (got page closed)', 'PASS after (got it)']);
  assert.strictEqual(failures, 1);
});

test('starts the checks it is told to start first before the others, and still writes the lines in the order of the checks', async () => {
  const started = [];
  const lines   = [];
  const check   = name => async report => {
    started.push(name);
    report.check(name, true, 'it');
  };
  const long    = check('long');
  await new ParallelChecks(1, line => lines.push(line)).run([check('short'), long, check('other')], [long]);
  assert.deepStrictEqual(started, ['long', 'short', 'other']);
  assert.deepStrictEqual(lines, ['PASS short (got it)', 'PASS long (got it)', 'PASS other (got it)']);
});
