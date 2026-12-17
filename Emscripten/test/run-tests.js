const { chromium } = require('playwright-core');
const http = require('http');
const fs = require('fs');
const path = require('path');

const buildDir = process.argv[2];
if (!buildDir) {
  console.error('usage: node test/run-tests.js <build dir>');
  process.exit(2);
}

const CONTENT_TYPES = { '.html': 'text/html', '.js': 'text/javascript', '.wasm': 'application/wasm', '.css': 'text/css' };

const PROGRAM_TESTS = ['display-test', 'input-test'];

const PROGRAM_TIMEOUT_MILLIS = 10000;

let failures = 0;

function check(name, ok, got) {
  if (!ok) {
    failures++;
  }
  console.log((ok ? 'PASS ' : 'FAIL ') + name + ' (got ' + got + ')');
}

function programPage(name) {
  return '<!doctype html><html><head><meta charset="utf-8"></head><body><script src="' + name + '.js"></script></body></html>';
}

function fileFor(urlPath) {
  if (urlPath.startsWith('/app/')) {
    return path.join(buildDir, 'app', urlPath.endsWith('/') ? 'index.html' : urlPath.substring('/app/'.length));
  }
  return path.join(buildDir, 'test', path.basename(urlPath));
}

function serve(request, response) {
  const urlPath = decodeURIComponent(request.url.split('?')[0]);
  if (!urlPath.startsWith('/app/') && urlPath.endsWith('.html')) {
    response.writeHead(200, { 'Content-Type': CONTENT_TYPES['.html'] });
    response.end(programPage(path.basename(urlPath, '.html')));
    return;
  }
  const file = fileFor(urlPath);
  if (!fs.existsSync(file) || fs.statSync(file).isDirectory()) {
    response.writeHead(404);
    response.end();
    return;
  }
  response.writeHead(200, { 'Content-Type': CONTENT_TYPES[path.extname(file)] || 'application/octet-stream' });
  response.end(fs.readFileSync(file));
}

function startServer() {
  const server = http.createServer(serve);
  return new Promise(resolve => server.listen(0, '127.0.0.1', () => resolve(server)));
}

function watch(page) {
  const log = { errors: [], console: [] };
  page.on('pageerror', error => log.errors.push(error.message.split('\n')[0]));
  page.on('console', message => log.console.push({ type: message.type(), text: message.text() }));
  return log;
}

async function waitFor(condition, timeoutMillis) {
  const start = Date.now();
  while (!condition()) {
    if (Date.now() - start > timeoutMillis) {
      return false;
    }
    await new Promise(resolve => setTimeout(resolve, 100));
  }
  return true;
}

function reportProgramChecks(name, log) {
  for (const line of log.console) {
    if (line.text.startsWith('PASS ') || line.text.startsWith('FAIL ')) {
      check(name + ': ' + line.text.substring(5).replace(/ \(got .*\)$/s, ''), line.text.startsWith('PASS '),
            line.text.replace(/^.* \(got (.*)\)$/s, '$1'));
    }
  }
}

async function runProgramTest(browser, origin, name) {
  const context = await browser.newContext();
  const page = await context.newPage();
  const log = watch(page);
  await page.goto(origin + '/' + name + '.html');
  const isDone = () => log.console.some(line => line.text.startsWith('DONE '));
  const done = await waitFor(() => isDone() || log.errors.length > 0, PROGRAM_TIMEOUT_MILLIS);
  reportProgramChecks(name, log);
  check(name + ': reaches DONE', done && isDone(), done ? 'DONE' : 'timeout');
  check(name + ': no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function launchOptions() {
  return process.env.CHROMIUM_EXECUTABLE ? { executablePath: process.env.CHROMIUM_EXECUTABLE } : {};
}

(async () => {
  const server = await startServer();
  const origin = 'http://127.0.0.1:' + server.address().port;
  const browser = await chromium.launch(launchOptions());
  try {
    for (const name of PROGRAM_TESTS) {
      await runProgramTest(browser, origin, name);
    }
  }
  catch (error) {
    check('tests run to the end', false, error.message);
  }
  await browser.close();
  server.close();
  console.log(failures === 0 ? 'ALL PASSED' : failures + ' FAILED');
  process.exit(failures === 0 ? 0 : 1);
})();
