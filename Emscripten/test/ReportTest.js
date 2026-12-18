const test = require('node:test');
const assert = require('node:assert');
const { Report } = require('./Report');

function recordingReport() {
  const lines  = [];
  const report = new Report(line => lines.push(line));
  return { lines, report };
}

test('a passing check writes a PASS line with what it got and counts no failure', () => {
  const { lines, report } = recordingReport();
  report.check('app: says it is running', true, '"Running"');
  assert.deepStrictEqual(lines, ['PASS app: says it is running (got "Running")']);
  assert.strictEqual(report.failures, 0);
});

test('a failing check writes a FAIL line with what it got and counts a failure', () => {
  const { lines, report } = recordingReport();
  report.check('app: no page errors', false, '["boom"]');
  report.check('app: no page errors', false, '["bang"]');
  assert.deepStrictEqual(lines, ['FAIL app: no page errors (got ["boom"])', 'FAIL app: no page errors (got ["bang"])']);
  assert.strictEqual(report.failures, 2);
});

test('a logged line is written as it is and counts no failure', () => {
  const { lines, report } = recordingReport();
  report.log('SKIP webkit: boots xmsmall.dsk');
  assert.deepStrictEqual(lines, ['SKIP webkit: boots xmsmall.dsk']);
  assert.strictEqual(report.failures, 0);
});
