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

const HALT_TIMEOUT_MILLIS = 120000;

const RESOURCES = process.env.ALTOALAN_RESOURCES || path.join(__dirname, '..', '..', 'resources');
const PROMS_FOLDER = path.join(RESOURCES, 'restricted', 'contralto2', 'ROM', 'AltoII');
const PROMS = ['U55', 'U64', 'U65', 'U63', 'U53', 'U60', 'U61', 'U62', 'C0', 'C1', 'C2', 'C3'];
const XMSMALL = path.join(RESOURCES, 'restricted', 'contralto2', 'Disks', 'xmsmall.dsk');

const XMSMALL_SLOCATION_CYCLE = 9199543;
const NOT_EMULATED_YET = 'task-specific function not emulated yet';
const BLACK = '0,0,0,255';
const WHITE = '255,255,255,255';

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

async function openApp(browser, origin) {
  const context = await browser.newContext({ viewport: { width: 1000, height: 1000 } });
  const page = await context.newPage();
  const log = watch(page);
  await page.goto(origin + '/app/');
  await page.waitForFunction(() => window.altoAlanReady === true);
  return { context, page, log };
}

async function testAppWaitsForPROMs(browser, origin) {
  const { context, page, log } = await openApp(browser, origin);
  const size = await page.evaluate(() => { const c = document.getElementById('altoScreen'); return c.width + 'x' + c.height; });
  check('app: the canvas is the Alto screen, 606x808', size === '606x808', size);
  const status = await page.textContent('#altoStatus');
  check('app: asks for the PROMs and a disk', status.startsWith('Load the Alto II PROMs'), JSON.stringify(status));
  check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function resourcesPresent() {
  return PROMS.every(prom => fs.existsSync(path.join(PROMS_FOLDER, prom))) && fs.existsSync(XMSMALL);
}

async function pointAt(page, x, y) {
  return page.evaluate(([x, y]) => Array.from(document.getElementById('altoScreen').getContext('2d').getImageData(x, y, 1, 1).data).join(','), [x, y]);
}

async function testAppBootsXMSMALL(browser, origin) {
  if (!resourcesPresent()) {
    console.log('SKIP app: boots xmsmall.dsk (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin);
  await page.setInputFiles('#altoPROMs', PROMS.map(prom => path.join(PROMS_FOLDER, prom)));
  await page.setInputFiles('#altoDisk', XMSMALL);
  await page.click('#altoStart');
  const halted = await page.waitForFunction(() => window.altoAlanHalt !== undefined, null, { timeout: HALT_TIMEOUT_MILLIS }).then(() => true, () => false);
  const halt = await page.evaluate(() => window.altoAlanHalt);
  check('app: boots xmsmall.dsk until the first _SLOCATION, cycle ' + XMSMALL_SLOCATION_CYCLE, halted && halt.cycles === XMSMALL_SLOCATION_CYCLE, JSON.stringify(halt));
  check('app: halts at what is not emulated yet', halted && halt.reason === NOT_EMULATED_YET, JSON.stringify(halt));
  const status = await page.textContent('#altoStatus');
  check('app: says where it halted', status.includes(String(XMSMALL_SLOCATION_CYCLE)) && status.includes(NOT_EMULATED_YET), JSON.stringify(status));
  const cursorTip = await pointAt(page, 0, 0);
  const middle = await pointAt(page, 303, 404);
  check('app: shows the cursor arrow at 0,0', cursorTip === BLACK, cursorTip);
  check('app: shows the rest of the screen white', middle === WHITE, middle);
  await page.locator('#altoScreen').screenshot({ path: path.join(buildDir, 'xmsmall-screen.png') });
  check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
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
    await testAppWaitsForPROMs(browser, origin);
    await testAppBootsXMSMALL(browser, origin);
  }
  catch (error) {
    check('tests run to the end', false, error.message);
  }
  await browser.close();
  server.close();
  console.log(failures === 0 ? 'ALL PASSED' : failures + ' FAILED');
  process.exit(failures === 0 ? 0 : 1);
})();
