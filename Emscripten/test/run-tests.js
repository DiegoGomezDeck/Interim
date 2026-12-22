const { chromium } = require('playwright-core');
const http = require('http');
const fs = require('fs');
const os = require('os');
const path = require('path');
const { spawnSync } = require('child_process');
const zlib = require('zlib');
const { WebKitDriver } = require('./WebKitDriver');
const { ParallelChecks } = require('./ParallelChecks');

const buildDir = process.argv[2];
if (!buildDir) {
  console.error('usage: node test/run-tests.js <build dir>');
  process.exit(2);
}

const CONTENT_TYPES = { '.html': 'text/html', '.js': 'text/javascript', '.wasm': 'application/wasm', '.css': 'text/css' };

const PROGRAM_TESTS = ['display-test', 'input-test', 'audio-test', 'alto-test', 'printer-test'];

const PROGRAM_TIMEOUT_MILLIS = 10000;

const UNIT_TESTS = 'InterimEmscriptenUnitTests';

const UNIT_TESTS_TIMEOUT_MILLIS = 600000;

const RESOURCES_PATH = '/resources/';

const PAGE_RESOURCES_PATH = '/app/restricted/';

const APP_PAGE = '/app/alto.html';

const XMSMALL_RUN = '?run=runs/xmsmall.json';

const WEBKIT_PAGE = '/app/webkit.html';

const DOCTEST_SUMMARY = /^\[doctest\] (test cases|assertions):/;

const EXECUTIVE_TIMEOUT_MILLIS = 180000;

const KEY_HOLD_MILLIS = 100;

const ANSWER_MILLIS = 2000;

const PASTE_TIMEOUT_MILLIS = 30000;

const PASTED_TEXT = 'Hello, Alto! (A+B)=4 "Q" {~|} <$%&>\n';

const PASTED_TEXT_KEYS = [
  ['KeyH', true], ['KeyE', false], ['KeyL', false], ['KeyL', false], ['KeyO', false], ['Comma', false], ['Space', false],
  ['KeyA', true], ['KeyL', false], ['KeyT', false], ['KeyO', false], ['Digit1', true], ['Space', false], ['Digit9', true],
  ['KeyA', true], ['Equal', true], ['KeyB', true], ['Digit0', true], ['Equal', false], ['Digit4', false], ['Space', false],
  ['Quote', true], ['KeyQ', true], ['Quote', true], ['Space', false], ['BracketLeft', true], ['Digit6', true],
  ['Backslash', true], ['BracketRight', true], ['Space', false], ['Comma', true], ['Digit4', true], ['Digit5', true],
  ['Digit7', true], ['Period', true], ['Enter', false]
];

const SPEED_TIMEOUT_MILLIS = 3000;

const STATUS_TIMEOUT_MILLIS = 5000;

const AUDIO_MILLIS = 500;

const REAL_CYCLES_PER_SECOND = 29.4e6 / 5;

const REAL_TIME_WARM_UP_MILLIS = 1000;

const REAL_TIME_MEASURE_MILLIS = 2000;

const DEBUG_BUILD = path.basename(path.resolve(buildDir)) === 'debug';

const REAL_TIME_RATIOS = DEBUG_BUILD ? { lowest: 0, highest: 1.05, pace: 'no faster than real time (a debug build cannot keep up)' }
                                     : { lowest: 0.85, highest: 1.05, pace: 'at real time' };

const DISPLAY_REFRESH_RATES = [30, 60, 144, 240];

const BROWSER_REFRESH_RATE = 60;

const SPEED_TEXT = /^\d+\.\d Mcycles\/s · \d+\.\d\d× real time · \d+\.\d ms\/frame$/;

const SHOWN_RATIO = /(\d+\.\d\d)× real time/;

const LIGHT_RED = 'rgb(255, 102, 102)';

const ACTIVITY_SAMPLE_MILLIS = 20;

const SLOW_DISPLAY_HERTZ = 10;

const SLOW_SPEED_TIMEOUT_MILLIS = 5000;

const JSC = process.env.JSC_EXECUTABLE || 'jsc';

const CONCURRENT_CHECKS = Number(process.env.INTERIM_CONCURRENT_CHECKS) || 4;

const RESOURCES = process.env.INTERIM_RESOURCES || path.join(__dirname, '..', '..', 'resources');
const ROM_FOLDER = path.join(RESOURCES, 'restricted', 'contralto2', 'ROM');
const PROMS_FOLDER = path.join(ROM_FOLDER, 'AltoII');
const PROMS = ['U55', 'U64', 'U65', 'U63', 'U53', 'U60', 'U61', 'U62', 'C0', 'C1', 'C2', 'C3'];
const DISPATCH_PROMS = ['ACSOURCE.NEW', 'ACSOURCE.OLD'];
const ALTO_I_PROMS_FOLDER = path.join(ROM_FOLDER, 'AltoI');
const ALTO_I_PROMS = Array.from({ length: 32 }, (_, prom) => prom.toString(8).padStart(2, '0') + '_23.BIN').concat(['C0_23.BIN', 'C1_23.BIN', 'C2_23.BIN', 'C3_23.BIN']);
const MUSIC = path.join(RESOURCES, 'restricted', 'contralto2', 'Disks', 'music.dsk');
const ALTO_I_DATE_PROMPT_CYCLE = 30000000;
const ALTO_I_DATE_PROMPT_ROWS = { top: 0, bottom: 808 };
const XMSMALL = path.join(RESOURCES, 'restricted', 'contralto2', 'Disks', 'xmsmall.dsk');
const GAMES = path.join(RESOURCES, 'restricted', 'contralto2', 'Disks', 'games.dsk');
const MASTSTLK = path.join(RESOURCES, 'restricted', 'disks', 'diablo', 'good', 'maststlk.dsk');
const SPRUCE_SERVER = path.join(RESOURCES, 'restricted', 'disks', 'diablo', 'good', 'spruce-server.dsk');
const SPRUCE_SERVER_T300 = path.join(RESOURCES, 'restricted', 'disks', 'trident', 'spruce-server.dsk300');
const T80_IMAGE_BYTES = 76063950;
const SPRUCE_TYPED_CYCLE = 300000000;
const SPRUCE_GONE_CYCLE = 340000000;
const SPRUCE_BANNER_ROWS = { top: 25, bottom: 35 };
const SPRUCE_BANNER_POINTS = 212;
const EXECUTIVE_HEADER_ROWS = { top: 80, bottom: 105 };
const SPRUCE_TIMEOUT_MILLIS = 180000;

const EXECUTIVE_CYCLE = 60000000;
const RESET_CYCLE = 5000000;
const BANNER = { top: 75, bottom: 110 };
const ABOVE_PROMPT = { top: 160, bottom: 280 };
const CURSOR_TOP = 0;
const LAST_PROMPT_TOP = 296;
const COMMAND_AND_ANSWER_LINES = 24;
const PASTED_LINES = { top: LAST_PROMPT_TOP - COMMAND_AND_ANSWER_LINES, bottom: LAST_PROMPT_TOP };
const TYPED_LINES = { top: LAST_PROMPT_TOP - 2 * COMMAND_AND_ANSWER_LINES, bottom: LAST_PROMPT_TOP - COMMAND_AND_ANSWER_LINES };
const BANNER_MARK = '[XEROX]';
const BANNER_WAIT_MILLIS = 2000;
const MONOSPACE = 'font-family: monospace; white-space: pre';
const BLACK = '0,0,0,255';
const WHITE = '255,255,255,255';

function programPage(name) {
  return '<!doctype html><html><head><meta charset="utf-8"></head><body><script src="' + name + '.js"></script></body></html>';
}

function fileFor(urlPath) {
  if (urlPath.startsWith(PAGE_RESOURCES_PATH)) {
    return path.join(RESOURCES, 'restricted', urlPath.substring(PAGE_RESOURCES_PATH.length));
  }
  if (urlPath.startsWith(RESOURCES_PATH)) {
    return path.join(RESOURCES, urlPath.substring(RESOURCES_PATH.length));
  }
  if (urlPath.startsWith('/app/')) {
    return path.join(buildDir, 'app', urlPath.endsWith('/') ? 'index.html' : urlPath.substring('/app/'.length));
  }
  return path.join(buildDir, 'test', path.basename(urlPath));
}

function serve(request, response) {
  const urlPath = decodeURIComponent(request.url.split('?')[0]);
  if (urlPath === WEBKIT_PAGE) {
    response.writeHead(200, { 'Content-Type': CONTENT_TYPES['.html'] });
    response.end(webKitPage());
    return;
  }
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

function recordWhatThePageThrowsAndCompiles() {
  window.interimErrors   = [];
  window.interimCompiled = [];
  window.addEventListener('error', event => window.interimErrors.push(event.message + ' at ' + event.filename + ':' + event.lineno + ':' + event.colno));
  window.addEventListener('unhandledrejection', event => window.interimErrors.push(String(event.reason)));
  const compiled = (how, source) => window.interimCompiled.push(how + ': ' + String(source).substring(0, 200));
  const NativeFunction = Function;
  window.Function = function(...parameterAndBody) {
    compiled('new Function', parameterAndBody.join(', '));
    return NativeFunction(...parameterAndBody);
  };
  window.Function.prototype = NativeFunction.prototype;
  const nativeEval = window.eval;
  window.eval = source => {
    compiled('eval', source);
    return nativeEval(source);
  };
  for (const timer of ['setTimeout', 'setInterval']) {
    const nativeTimer = window[timer];
    window[timer] = (handler, ...rest) => {
      if (typeof handler === 'string') {
        compiled(timer, handler);
      }
      return nativeTimer(handler, ...rest);
    };
  }
}

function webKitPage() {
  const page = fs.readFileSync(path.join(buildDir, 'app', 'alto.html'), 'utf8');
  return page.replace('<head>', '<head>\n    <script>(' + recordWhatThePageThrowsAndCompiles + ')();</script>');
}

function startServer() {
  const server = http.createServer(serve);
  return new Promise(resolve => server.listen(0, '127.0.0.1', () => resolve(server)));
}

function watch(page) {
  const log = { errors: [], console: [], requests: [] };
  page.on('pageerror', error => log.errors.push(error.message.split('\n')[0]));
  page.on('request', request => log.requests.push(new URL(request.url()).pathname));
  page.on('console', message => log.console.push({ type: message.type(), text: message.text(), args: message.args() }));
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

function reportProgramChecks(report, name, log) {
  for (const line of log.console) {
    if (line.text.startsWith('PASS ') || line.text.startsWith('FAIL ')) {
      report.check(name + ': ' + line.text.substring(5).replace(/ \(got .*\)$/s, ''), line.text.startsWith('PASS '),
            line.text.replace(/^.* \(got (.*)\)$/s, '$1'));
    }
  }
}

async function runProgramTest(report, browser, origin, name) {
  const context = await browser.newContext();
  const page = await context.newPage();
  const log = watch(page);
  await page.goto(origin + '/' + name + '.html');
  const isDone = () => log.console.some(line => line.text.startsWith('DONE '));
  const done = await waitFor(() => isDone() || log.errors.length > 0, PROGRAM_TIMEOUT_MILLIS);
  reportProgramChecks(report, name, log);
  report.check(name + ': reaches DONE', done && isDone(), done ? 'DONE' : 'timeout');
  report.check(name + ': no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function promFiles() {
  return PROMS.map(prom => path.join(PROMS_FOLDER, prom)).concat(DISPATCH_PROMS.map(prom => path.join(ROM_FOLDER, prom)));
}

function unitTestResources() {
  return resourcesPresent() ? promFiles().concat([XMSMALL]).map(file => path.relative(RESOURCES, file)) : [];
}

function runDoctestUncoloredWithTheResources([resourcesPath, resources]) {
  const preloadResources = () => {
    Module.ENV.INTERIM_RESOURCES = resourcesPath;
    for (const resource of resources) {
      const file   = resourcesPath + resource;
      const folder = file.substring(0, file.lastIndexOf('/'));
      Module.FS.mkdirTree(folder);
      Module.FS.createPreloadedFile(folder, file.substring(folder.length + 1), file, true, true);
    }
  };
  window.Module = { arguments: ['--no-colors'], preRun: [preloadResources], onExit: status => console.log('EXIT ' + status) };
}

async function testUnitTests(report, browser, origin) {
  const built = fs.existsSync(path.join(buildDir, 'test', UNIT_TESTS + '.js'));
  report.check('unit tests: the host\'s doctest suite is built for the browser (make tests)', built, built ? UNIT_TESTS + '.js' : 'none');
  if (!built) {
    return;
  }
  const context = await browser.newContext();
  const page = await context.newPage();
  const log = watch(page);
  await page.addInitScript(runDoctestUncoloredWithTheResources, [RESOURCES_PATH, unitTestResources()]);
  await page.goto(origin + '/' + UNIT_TESTS + '.html');
  const exitLine = () => log.console.find(line => line.text.startsWith('EXIT '));
  await waitFor(() => exitLine() !== undefined || log.errors.length > 0, UNIT_TESTS_TIMEOUT_MILLIS);
  const status = exitLine() === undefined ? null : Number(exitLine().text.substring('EXIT '.length));
  const summary = log.console.filter(line => DOCTEST_SUMMARY.test(line.text)).map(line => line.text.replace(/\s+/g, ' '));
  if (status !== 0) {
    log.console.forEach(line => report.log('   ' + line.text));
  }
  report.check('unit tests: the host\'s doctest suite passes in Chrome', status === 0, JSON.stringify({ status, summary }));
  checkNoUnitTestSkipped(report, summary);
  report.check('unit tests: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function checkNoUnitTestSkipped(report, summary) {
  if (!resourcesPresent()) {
    report.log('SKIP unit tests: those that boot xmsmall.dsk run (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const skipped = summary.map(line => line.match(/(\d+) skipped/)).filter(match => match !== null).map(match => Number(match[1]));
  report.check('unit tests: every test case runs, those that boot xmsmall.dsk too, its PROMs and disk fetched into the MEMFS', skipped.length === 1 && skipped[0] === 0, JSON.stringify(summary));
}

function recordCompiledFunctions() {
  window.interimCompiledFunctions = [];
  const NativeFunction = Function;
  window.Function = function(...parameterAndBody) {
    window.interimCompiledFunctions.push({ parameters: parameterAndBody.slice(0, -1).join(','), body: parameterAndBody[parameterAndBody.length - 1] });
    return NativeFunction(...parameterAndBody);
  };
  window.Function.prototype = NativeFunction.prototype;
}

function recordPointerLockRequests() {
  window.interimPointerLockRequests = [];
  HTMLCanvasElement.prototype.requestPointerLock = function() {
    window.interimPointerLockRequests.push(this.id);
  };
}

function recordAudioContexts() {
  window.interimAudioContexts = [];
  const NativeAudioContext = window.AudioContext;
  window.AudioContext = class extends NativeAudioContext {
    constructor(...options) {
      super(...options);
      window.interimAudioContexts.push(this);
    }
  };
}

function recordActivityPanel(sampleMillis) {
  window.interimActivity = { samples: 0, emulator: 0, tasks: {}, pcs: [], pcMoving: false, lights: {}, places: {}, states: [], dac: [], widths: {} };
  const text = id => { const element = document.getElementById(id); return element === null ? null : element.textContent; };
  const lit = id => { const element = document.getElementById(id); return element !== null && element.classList.contains('lit'); };
  const measure = (key, element) => {
    const widths = window.interimActivity.widths;
    const width  = Math.round(element.getBoundingClientRect().width * 100) / 100;
    widths[key] = widths[key] || [];
    if (!widths[key].includes(width)) {
      widths[key].push(width);
    }
  };
  setInterval(() => {
    const seen = window.interimActivity;
    if (document.getElementById('altoActivity') === null || performance.getEntriesByType('paint').length === 0) {
      return;
    }
    seen.samples++;
    for (const row of document.querySelectorAll('#activityTasks [data-task]')) {
      const cycles = Number(row.querySelector('.cycles').textContent.replace(/,/g, ''));
      seen.tasks[row.dataset.task] = Math.max(seen.tasks[row.dataset.task] || 0, cycles);
      measure(row.dataset.task, row.querySelector('.cycles'));
    }
    const pc = text('activityPC');
    if (seen.pcs[seen.pcs.length - 1] !== pc) {
      seen.pcs.push(pc);
    }
    seen.pcMoving = seen.pcMoving || lit('activityPCMoving');
    for (const light of ['dp0Read', 'dp0Write', 'dp0Seek', 'dp1Read', 'dp1Write', 'dp1Seek']) {
      seen.lights[light] = seen.lights[light] || lit(light);
    }
    seen.places.dp0 = text('dp0Place');
    seen.places.dp1 = text('dp1Place');
    for (const id of ['activityMPC', 'activityPC', 'activityDAC']) {
      measure(id, document.getElementById(id));
    }
    if (seen.places.dp0.startsWith('cylinder')) {
      measure('dp0Place', document.getElementById('dp0Place'));
    }
    const state = text('activityState');
    if (seen.states[seen.states.length - 1] !== state) {
      seen.states.push(state);
    }
    seen.dac.push(text('activityDAC'));
    seen.dac = seen.dac.slice(-5);
  }, sampleMillis);
}

async function checkActivityPanel(report, page) {
  const seen = await page.evaluate(() => window.interimActivity);
  const pcs  = seen.pcs.filter(pc => pc !== null && pc !== '-');
  report.check('app: the activity panel shows the emulator\'s cycles each frame while xmsmall.dsk boots', seen.samples > 0 && seen.tasks.emulator > 0, JSON.stringify({ samples: seen.samples, emulator: seen.tasks.emulator }));
  report.check('app: the activity panel shows the disk sector, memory refresh, cursor, display and disk word tasks running', ['KSEC', 'MRT', 'CURT', 'DWT', 'DHT', 'DVT', 'KWD'].every(task => seen.tasks[task] > 0), JSON.stringify(seen.tasks));
  report.check('app: the activity panel shows the Nova PC in octal, changing, with its moving light lit', pcs.length > 1 && pcs.every(pc => /^[0-7]+$/.test(pc)) && seen.pcMoving, JSON.stringify({ pcs: pcs.slice(0, 5), moving: seen.pcMoving }));
  report.check('app: the activity panel lights DP0\'s read and seek lights while xmsmall.dsk boots, and none of DP1, which has no pack', seen.lights.dp0Read && seen.lights.dp0Seek && !seen.lights.dp1Read && !seen.lights.dp1Write && !seen.lights.dp1Seek, JSON.stringify(seen.lights));
  report.check('app: the activity panel shows where DP0\'s heads are, and that DP1 has no pack', /^cylinder \u2007*\d+ · head [01] · sector \u2007*\d+$/.test(seen.places.dp0) && seen.places.dp1 === 'no pack', JSON.stringify(seen.places));
  report.check('app: the activity panel says the Alto is running', seen.states[seen.states.length - 1] === 'Running', JSON.stringify(seen.states));
  const bar = await page.evaluate(() => Array.from(document.querySelectorAll('#activityBar span:not([hidden])')).map(segment => segment.style.background));
  report.check('app: the activity panel\'s bar has one segment per group of tasks that ran (emulator, disk, Ethernet, memory refresh, display, other), each its own colour', bar.length > 1 && bar.length <= 6 && new Set(bar).size === bar.length, JSON.stringify(bar));
  report.check('app: the activity panel shows the DAC\'s samples per frame, none from the Executive', seen.dac.length > 0 && seen.dac.every(samples => samples === '0'), JSON.stringify(seen.dac));
  report.check('app: the activity panel keeps each changing number (task cycles, emulator MPC, Nova PC, DP0\'s cylinder, head and sector, DAC samples) one width, so the labels and numbers after it do not shift', ['emulator', 'KSEC', 'activityMPC', 'activityPC', 'dp0Place', 'activityDAC'].every(key => seen.widths[key] !== undefined) && Object.values(seen.widths).every(widths => widths.length === 1), JSON.stringify(seen.widths));
}

async function testAppShowsAnIdleActivityPanel(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], XMSMALL_RUN, [WITHOUT_PROMS]);
  const panel = await page.evaluate(() => {
    const element = document.getElementById('altoActivity');
    return element === null ? null : { note: element.textContent.includes('emulator aid'), state: document.getElementById('activityState').textContent };
  });
  report.check('app: shows a hardware activity panel idle while no Alto runs, as when the PROMs cannot be fetched, marked as an emulator aid that a real Alto does not have', panel !== null && panel.note && panel.state === 'Idle', JSON.stringify(panel));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function audioContexts(page) {
  return page.evaluate(() => window.interimAudioContexts.map(context => ({ state: context.state, seconds: context.currentTime })));
}

async function checkAudio(report, page) {
  const before = await audioContexts(page);
  await page.waitForTimeout(AUDIO_MILLIS);
  const after = await audioContexts(page);
  const playing = before.length === 1 && after.length === 1 && after[0].state === 'running' && after[0].seconds > before[0].seconds;
  report.check('app: plays the Alto\'s DAC through one AudioContext, running and advancing after the user\'s gestures', playing, JSON.stringify({ before, after }));
}

function scriptAndArgument(initScript) {
  return Array.isArray(initScript) ? initScript : [initScript];
}

async function openApp(browser, origin, initScripts = [], query = XMSMALL_RUN, routes = []) {
  const context = await browser.newContext({ viewport: { width: 1000, height: 1000 } });
  const page = await context.newPage();
  const log = watch(page);
  for (const [url, handler] of routes) {
    await page.route(url, handler);
  }
  for (const initScript of [recordCompiledFunctions].concat(initScripts)) {
    await page.addInitScript(...scriptAndArgument(initScript));
  }
  await page.goto(origin + APP_PAGE + query);
  await page.waitForFunction(() => window.interimReady === true);
  return { context, page, log };
}

async function testAppShowsTheScreenAndTheBanner(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin);
  const size = await page.evaluate(() => { const c = document.getElementById('altoScreen'); return c.width + 'x' + c.height; });
  report.check('app: the canvas is the Alto screen, 606x808', size === '606x808', size);
  await checkBanner(report, page, log);
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function statusOnceSettled(page) {
  await page.waitForFunction(() => !document.getElementById('altoStatus').textContent.startsWith('Fetching'), null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  return page.textContent('#altoStatus');
}

async function testAppSaysItCannotFetchThePROMs(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], XMSMALL_RUN + '&resources=nowhere', [WITHOUT_PROMS]);
  const status = await statusOnceSettled(page);
  report.check('app: says it cannot fetch the Alto II XM PROMs from restricted/contralto2/ROM/AltoII/ when they are not there, whatever a resources parameter says', status.startsWith('Not started: cannot fetch the Alto II XM PROMs from restricted/contralto2/ROM/AltoII/ ('), JSON.stringify(status));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const SCREEN_CORNER_ROWS = 4;

const FIRST_FRAME_ACTIVITY = { halted: false, cycles: 0, tasks: [], mpc: '0', pc: '0', pcMoving: false, drives: [], tridents: [], dac: 0 };

async function inkOnTheScreen(page) {
  const screen = page.locator('#altoScreen');
  const height = (await screen.boundingBox()).height;
  return blackPointsOfThePNG(page, await screen.screenshot(), { top: SCREEN_CORNER_ROWS, bottom: height - SCREEN_CORNER_ROWS });
}

async function inkOnTheScreenOnceDrawn(page) {
  const start = Date.now();
  let ink = await inkOnTheScreen(page);
  while (ink === 0 && Date.now() - start < STATUS_TIMEOUT_MILLIS) {
    await page.waitForTimeout(100);
    ink = await inkOnTheScreen(page);
  }
  return ink;
}

async function never() {
}

async function testAppShowsTheSplashWhileItLoads(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], XMSMALL_RUN, [['**/ROM/AltoII/*', never]]);
  const ink    = await inkOnTheScreenOnceDrawn(page);
  const status = await page.textContent('#altoStatus');
  report.check('app: shows the Interim splash on the Alto screen while it fetches the PROMs', ink > 0 && status.startsWith('Fetching'), JSON.stringify({ ink, status }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppHidesTheSplashOnTheFirstFrame(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], XMSMALL_RUN, [WITHOUT_PROMS]);
  const status = await statusOnceSettled(page);
  const ink    = await inkOnTheScreenOnceDrawn(page);
  report.check('app: keeps the Interim splash on the Alto screen when the Alto cannot start, the status saying why', ink > 0 && status.startsWith('Not started: '), JSON.stringify({ ink, status }));
  await page.evaluate(activity => Module.onAltoActivity(0, JSON.stringify(activity)), FIRST_FRAME_ACTIVITY);
  const drawn = await inkOnTheScreen(page);
  report.check('app: hides the splash as soon as the Alto draws its first frame', ink > 0 && drawn === 0, JSON.stringify({ ink, drawn }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const ALTO_I_MUSIC = { name: 'Music on an Alto I', system: 'Alto I', controlRAM: '1K', drive0: 'contralto2/Disks/music.dsk', drive1: null };

async function testAppSaysItCannotFetchTheAltoIPROMs(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/alto-i.json', [['**/runs/alto-i.json', servedRun(ALTO_I_MUSIC)], ['**/ROM/AltoI/*', notFound]]);
  const status = await statusOnceSettled(page);
  report.check('app: says it cannot fetch the Alto I PROMs from restricted/contralto2/ROM/AltoI/ for a run of the Alto I when they are not there', status.startsWith('Not started: cannot fetch the Alto I PROMs from restricted/contralto2/ROM/AltoI/ ('), JSON.stringify(status));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppBootsARunOfTheAltoI(report, browser, origin) {
  if (!altoIResourcesPresent()) {
    report.log('SKIP app: a run of the Alto I fetches the Alto I PROMs and boots music.dsk (no Alto I PROMs or no music.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/alto-i.json', [['**/runs/alto-i.json', servedRun(ALTO_I_MUSIC)]]);
  const status  = await statusOnceSettled(page);
  const run     = await page.textContent('#altoRun');
  const fetched = log.requests.filter(request => request.includes('/ROM/'));
  const wanted  = ALTO_I_PROMS.map(prom => '/app/restricted/contralto2/ROM/AltoI/' + prom).concat(['/app/restricted/contralto2/ROM/ACSOURCE.NEW']);
  report.check('app: a run whose system is the Alto I shows it, and fetches the 36 Alto I PROMs of restricted/contralto2/ROM/AltoI/ and the dispatch PROM ACSOURCE.NEW, the Alto I\'s DP14, and no Alto II PROM',
        run === 'Music on an Alto I, Alto I, 1K control RAM' && status === 'Running. Drive 0: contralto2/Disks/music.dsk. Drive 1: none.' && JSON.stringify(fetched) === JSON.stringify(wanted), JSON.stringify({ run, status, fetched }));
  await page.waitForFunction(cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined, ALTO_I_DATE_PROMPT_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS }).catch(() => null);
  const shown = await page.evaluate(() => ({ cycles: Module.altoCycles(), halt: window.interimHalt === undefined ? null : window.interimHalt }));
  const ink   = await blackPoints(page, ALTO_I_DATE_PROMPT_ROWS);
  report.check('app: the Alto I boots music.dsk past cycle ' + ALTO_I_DATE_PROMPT_CYCLE + ' with no halt, its screen showing the OS\'s text (the date prompt)', shown.cycles > ALTO_I_DATE_PROMPT_CYCLE && shown.halt === null && ink > 0, JSON.stringify({ shown, ink }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function notFound(route) {
  await route.fulfill({ status: 404 });
}

const WITHOUT_PROMS = ['**/ROM/AltoII/*', notFound];

async function servedAsAPROM(route) {
  await route.fulfill({ status: 200, contentType: 'application/octet-stream', body: Buffer.alloc(256) });
}

async function testAppSaysItCannotFetchTheDispatchPROM(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], XMSMALL_RUN, [['**/ROM/AltoII/*', servedAsAPROM], ['**/ROM/ACSOURCE.OLD', notFound]]);
  const status = await statusOnceSettled(page);
  report.check('app: says it cannot fetch the dispatch PROM ACSOURCE.OLD, the Alto II 2KCTL.U3, from restricted/contralto2/ROM/ when the Alto II PROMs are there and it is not', status.startsWith('Not started: cannot fetch the dispatch PROM ACSOURCE.OLD from restricted/contralto2/ROM/ ('), JSON.stringify(status));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function servedRun(run) {
  return route => route.fulfill({ status: 200, contentType: 'application/json', body: JSON.stringify(run) });
}

function runWith(drive0, drive1) {
  return { name: 'Test run', controlRAM: '1K', drive0, drive1 };
}

async function testAppBootsTheRunOfTheURL(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: boots the run of the URL (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/games.json');
  const status = await statusOnceSettled(page);
  const fetched = log.requests.filter(request => request.endsWith('.dsk') || request.endsWith('.json'));
  const run     = await page.textContent('#altoRun');
  report.check('app: ?run=runs/games.json fetches the run, then games.dsk from restricted/, the path of its drive0, and runs it in drive 0', status === 'Running. Drive 0: contralto2/Disks/games.dsk. Drive 1: none.' && JSON.stringify(fetched) === '["/app/runs/games.json","/app/restricted/contralto2/Disks/games.dsk"]', JSON.stringify({ status, fetched }));
  report.check('app: shows the name of the run, its Alto and its control RAM', run === 'Games (games), Alto II XM, 1K control RAM', JSON.stringify(run));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppIgnoresTheOldDiskParameters(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: ignores disk0, disk and disk1, which a run replaces (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin, [], XMSMALL_RUN + '&disk0=games.dsk&disk=games.dsk&disk1=games.dsk');
  const status = await statusOnceSettled(page);
  const fetched = log.requests.filter(request => request.endsWith('.dsk') || request.endsWith('.json'));
  report.check('app: ignores disk0, disk and disk1: a run names the packs, runs/xmsmall.json here', status === 'Running. Drive 0: contralto2/Disks/xmsmall.dsk. Drive 1: none.' && JSON.stringify(fetched) === '["/app/runs/xmsmall.json","/app/restricted/contralto2/Disks/xmsmall.dsk"]', JSON.stringify({ status, fetched }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppBootsARunWithAPackInDrive1(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: puts the pack of the run\'s drive1 in drive 1 (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/two-drives.json', [['**/runs/two-drives.json', servedRun(runWith('contralto2/Disks/xmsmall.dsk', 'contralto2/Disks/games.dsk'))]]);
  const status = await statusOnceSettled(page);
  const packs  = log.requests.filter(request => request.endsWith('.dsk')).sort();
  report.check('app: a run with drive1 fetches its pack too and runs xmsmall.dsk in drive 0, games.dsk in drive 1', status === 'Running. Drive 0: contralto2/Disks/xmsmall.dsk. Drive 1: contralto2/Disks/games.dsk.' && JSON.stringify(packs) === '["/app/restricted/contralto2/Disks/games.dsk","/app/restricted/contralto2/Disks/xmsmall.dsk"]', JSON.stringify({ status, packs }));
  const executive = await page.waitForFunction(cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined, EXECUTIVE_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS }).then(() => true, () => false);
  const halt      = await page.evaluate(() => window.interimHalt);
  report.check('app: with a pack in drive 1 too, runs xmsmall.dsk past cycle ' + EXECUTIVE_CYCLE + ', the Alto Executive, with no halt', executive && halt === undefined, JSON.stringify(halt));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppSaysItBootsNothingWithNoPackInDrive0(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: says the screen stays blank with no pack in drive 0 (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/empty.json', [['**/runs/empty.json', servedRun(runWith(null, null))]]);
  const status = await statusOnceSettled(page);
  const packs  = log.requests.filter(request => request.endsWith('.dsk'));
  report.check('app: a run with null in drive0 runs the Alto with no pack and says its screen stays blank', status === 'Running. Drive 0: none. Drive 1: none. With no pack in drive 0 the Alto boots nothing: its screen stays blank.' && packs.length === 0, JSON.stringify({ status, packs }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const WRONG_RUNS = [
  { file: 'two-k.json', body: JSON.stringify({ name: 'Two K', controlRAM: '2K', drive0: 'contralto2/Disks/xmsmall.dsk', drive1: null }), status: 'Not started: the run runs/two-k.json says controlRAM "2K": it is "1K" or "3K"', what: 'a control RAM other than 1K or 3K' },
  { file: 'alto-iii.json', body: JSON.stringify({ name: 'Alto III', system: 'Alto III', drive0: 'contralto2/Disks/xmsmall.dsk', drive1: null }), status: 'Not started: the run runs/alto-iii.json says system "Alto III": it is "Alto I" or "Alto II XM"', what: 'a system other than the Alto I or the Alto II XM' },
  { file: 'no-drive0.json', body: JSON.stringify({ name: 'No drive 0', controlRAM: '1K', drive1: null }), status: 'Not started: the run runs/no-drive0.json has no drive0: it names the pack of drive 0, or null', what: 'no drive0' },
  { file: 'not-json.json', body: '{ "name": ', status: 'Not started: the run runs/not-json.json is not JSON (', what: 'text that is not JSON' },
  { file: 'typed.json', body: JSON.stringify({ name: 'Typed', drive0: null, commands: '?' }), status: 'Not started: the run runs/typed.json says commands "?": it is a list of commands, each with a label and a text', what: 'commands that are not a list' },
  { file: 'unlabelled.json', body: JSON.stringify({ name: 'Unlabelled', drive0: null, commands: [{ label: 'Help', text: '?' }, { text: '?' }] }), status: 'Not started: the run runs/unlabelled.json has command 2 without a label or a text: a command has both, as strings', what: 'a command with no label' },
  { file: 'untyped.json', body: JSON.stringify({ name: 'Untyped', drive0: null, commands: [{ label: 'Help', text: '' }] }), status: 'Not started: the run runs/untyped.json has command 1 without a label or a text: a command has both, as strings', what: 'a command with an empty text' },
  { file: 'listed.json', body: JSON.stringify({ name: 'Listed', drive0: null, commands: ['?'] }), status: 'Not started: the run runs/listed.json is not JSON (expected { at character 44)', what: 'a command that is not an object, as RunJSON reads a list of commands only as one of flat objects' },
  { file: 'said.json', body: JSON.stringify({ name: 'Said', featured: 'yes', drive0: 'contralto2/Disks/xmsmall.dsk', drive1: null }), status: 'Not started: the run runs/said.json says featured "yes": it is true or false', what: 'a featured other than true or false, which RunJSON refuses as the launcher does' },
  { file: 'trident-true.json', body: JSON.stringify({ name: 'Trident true', drive0: null, trident2: true }), status: 'Not started: the run runs/trident-true.json says trident2 true: it names a Trident pack, or null', what: 'a Trident drive that is neither a pack nor null' },
  { file: 'trident-list.json', body: JSON.stringify({ name: 'Trident list', drive0: null, trident0: [] }), status: 'Not started: the run runs/trident-list.json says trident0 a list: it names a Trident pack, or null', what: 'a Trident drive that is a list' },
  { file: 'sprint.json', body: JSON.stringify({ name: 'Sprint', printer: 'sprint', drive0: null }), status: 'Not started: the run runs/sprint.json says printer "sprint": it is "dover" or null', what: 'a printer other than the Dover' }
];

const PRINTER_RUN = { name: 'Printer run', controlRAM: '1K', printer: 'dover', drive0: null, drive1: null };

function pngChunk(type, data) {
  const length = Buffer.alloc(4);
  const crc    = Buffer.alloc(4);
  length.writeUInt32BE(data.length);
  crc.writeUInt32BE(zlib.crc32(Buffer.concat([Buffer.from(type), data])));
  return Buffer.concat([length, Buffer.from(type), data, crc]);
}

function sheetPNG() {
  const width  = 3;
  const height = 64;
  const header = Buffer.alloc(13);
  header.writeUInt32BE(width, 0);
  header.writeUInt32BE(height, 4);
  header[8] = 1;
  const rows = Buffer.alloc(height * 2, 0xFF);
  for (let row = 0; row < height; row++) {
    rows[row * 2] = 0;
  }
  rows[(height - 1) * 2 + 1] = 0x7F;
  return Buffer.concat([Buffer.from([0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A]), pngChunk('IHDR', header), pngChunk('IDAT', zlib.deflateSync(rows)), pngChunk('IEND', Buffer.alloc(0))]);
}

async function openPrinterRun(browser, origin) {
  const opened = await openApp(browser, origin, [], '?run=runs/printer.json', [['**/runs/printer.json', servedRun(PRINTER_RUN)]]);
  await opened.page.waitForFunction(() => document.getElementById('altoStatus').textContent.startsWith('Running.'), null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  return opened;
}

async function downloadedBy(page, selector) {
  const [download] = await Promise.all([page.waitForEvent('download', { timeout: STATUS_TIMEOUT_MILLIS }), page.click(selector)]);
  const file = path.join(fs.mkdtempSync(path.join(os.tmpdir(), 'interim-printer-')), download.suggestedFilename());
  await download.saveAs(file);
  return { name: download.suggestedFilename(), bytes: fs.readFileSync(file) };
}

async function testAppShowsThePrinterOnlyForARunThatPrintsOnTheDover(report, browser, origin) {
  const { context, page, log } = await openPrinterRun(browser, origin);
  const shown = await page.evaluate(() => ({ panel: !document.getElementById('altoPrinter').hidden, empty: document.getElementById('altoPrinterEmpty').textContent, pages: document.querySelectorAll('#altoPrinterPages img').length, pdf: !document.getElementById('altoPrinterPDF').disabled }));
  report.check('app: a run with "printer": "dover" shows the Printer panel, with no page yet and Download PDF disabled', shown.panel && shown.empty === 'No pages yet: the Dover\'s sheets show here as they come out.' && shown.pages === 0 && !shown.pdf, JSON.stringify(shown));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
  const other  = await openApp(browser, origin, [], '?run=runs/plain.json', [['**/runs/plain.json', servedRun(runWith(null, null))]]);
  await statusOnceSettled(other.page);
  const hidden = await other.page.evaluate(() => document.getElementById('altoPrinter').hidden);
  report.check('app: a run without a printer hides the Printer panel', hidden, JSON.stringify(hidden));
  await other.context.close();
}

async function testAppShowsEachPagePrintedInThePrinterPanel(report, browser, origin) {
  const { context, page, log } = await openPrinterRun(browser, origin);
  await page.evaluate(bytes => Module.onAltoPagePrinted(0, 1, new Uint8Array(bytes)), Array.from(sheetPNG()));
  const shown = await page.evaluate(async () => {
    const images = document.querySelectorAll('#altoPrinterPages img');
    await images[0].decode();
    const canvas = new OffscreenCanvas(images[0].naturalWidth, images[0].naturalHeight);
    canvas.getContext('2d').drawImage(images[0], 0, 0);
    const corner = canvas.getContext('2d').getImageData(0, images[0].naturalHeight - 1, 1, 1).data;
    const next   = canvas.getContext('2d').getImageData(1, images[0].naturalHeight - 1, 1, 1).data;
    return { thumbnails: images.length, size: images[0].naturalWidth + 'x' + images[0].naturalHeight, corner: Array.from(corner).join(','), next: Array.from(next).join(','), empty: document.getElementById('altoPrinterEmpty').hidden, pdf: !document.getElementById('altoPrinterPDF').disabled };
  });
  report.check('app: the Printer panel shows a thumbnail of each page printed, stood up as the sheet comes out: its bottom left pixel black, the next one white', shown.thumbnails === 1 && shown.size === '3x64' && shown.corner === '0,0,0,255' && shown.next === '255,255,255,255' && shown.empty && shown.pdf, JSON.stringify(shown));
  const png = await downloadedBy(page, '#altoPrinterPages button');
  report.check('app: Download PNG of a page gives the PNG of the sheet, named after the run and the page', png.name === 'printer-page-1.png' && png.bytes.subarray(0, 4).equals(Buffer.from([0x89, 0x50, 0x4E, 0x47])), JSON.stringify({ name: png.name, start: Array.from(png.bytes.subarray(0, 4)) }));
  const pdf = await downloadedBy(page, '#altoPrinterPDF');
  report.check('app: Download PDF gives the pages printed as a PDF named after the run', pdf.name === 'printer.pdf' && pdf.bytes.subarray(0, 5).toString('latin1') === '%PDF-', JSON.stringify({ name: pdf.name, start: pdf.bytes.subarray(0, 5).toString('latin1') }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppSaysWhatIsWrongWithARun(report, browser, origin) {
  for (const wrong of WRONG_RUNS) {
    const served = route => route.fulfill({ status: 200, contentType: 'application/json', body: wrong.body });
    const { context, page, log } = await openApp(browser, origin, [], '?run=runs/' + wrong.file, [['**/runs/' + wrong.file, served]]);
    const status  = await statusOnceSettled(page);
    const fetched = log.requests.filter(request => request.includes('/ROM/') || request.endsWith('.dsk'));
    report.check('app: says what is wrong with a run with ' + wrong.what + ', and fetches no PROM nor pack', status.startsWith(wrong.status) && fetched.length === 0, JSON.stringify({ status, fetched }));
    report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
    await context.close();
  }
}

async function testAppWithNoRunBootsNothing(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], '');
  const shown   = await page.evaluate(() => ({ run: document.getElementById('altoRun').textContent, status: document.getElementById('altoStatus').textContent, openRun: !document.getElementById('altoOpenRun').disabled }));
  const fetched = log.requests.filter(request => request.endsWith('.json') || request.endsWith('.dsk') || request.includes('/ROM/'));
  report.check('app: alto.html with no run boots nothing: it fetches no run, PROM nor pack, and says to choose a run in Runs… or to open one with Open run…',
        shown.run === 'none' && shown.status === 'No run: choose one in Runs…, or open one from your computer with Open run….' && shown.openRun && fetched.length === 0, JSON.stringify({ shown, fetched }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppSaysItCannotFetchTheRun(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/nope.json');
  const status = await statusOnceSettled(page);
  report.check('app: says it cannot fetch the run of the URL when it is not on the server', status === 'Not started: cannot fetch the run runs/nope.json (runs/nope.json: 404)', JSON.stringify(status));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const KEY_CODES = { ' ': 'Space', '.': 'Period', ';': 'Semicolon', '/': 'Slash' };

function keysOf(command) {
  return Array.from(command).map(character => KEY_CODES[character] || (/[0-9]/.test(character) ? 'Digit' : 'Key') + character.toUpperCase()).concat(['Enter']);
}

const MASTSTLK_COMMAND = 'altost80 altost80feb8.im';
const MOUSE_HELP       = 'Mouse: left RED, middle or Option+click (Alt+click) YELLOW, right BLUE.';
const BRAVO_X_HELP     = [MOUSE_HELP, 'Save all', 'Documents', 'Get', 'Exec', '`BravoX`'];
const BRAVO_X_RUNS     = [{ file: 'bravox.json', start: 'Bravo X starts by itself.' }, { file: 'bravox-bfs.json', start: 'Type `BravoX` to start Bravo X.' }, { file: 'bravox54.json', start: 'Type `BravoX` to start Bravo X.' }];
const BRAVO_HELP       = 'Type `Bravo` to start Bravo. ' + MOUSE_HELP + ' In the text RED selects a character, YELLOW a word, and BLUE extends the selection. Bravo\'s commands are one typed letter: `i` (Insert) types before the selection until ESC, `d` (Delete) deletes it, `p` (Put) saves the document and `g` (Get) opens one, each on the file name typed then ESC, and `q` (Quit) then Return goes back to the Executive.';
const BRAVO_RUNS       = ['bcpl.json', 'bcplprog.json', 'boggsifsscavdisk.json', 'cable-diag.json', 'diag.json', 'diags.json', 'gamesb.json', 'gsl.json', 'ifs-trident.json', 'ifs.json', 'josh.json', 'mesa5.json', 'mesaprog.json', 'nonprog-bfs.json', 'nonprog.json', 'proofreader.json', 'st76boot.json', 'st76experiment.json', 'tdisk4.json', 'tdisk8.json', 'trident-blank.json', 'xmst76.json'];
const SMALLTALK_76_RUNS = ['xmsmall.json', 'st76.json', 'xmst76.json', 'diablo44-blank.json', 'st80.json', 'st76-boots.json'];
const ST80_CYCLE = 230000000;
const SMALLTALK_80_RUNS = [
  { file: 'st80-asprstlk.json', pack: 'asprstlk.dsk', command: 'fillram;d80load alto.im', cycle: 400000000 },
  { file: 'st80-st80src.json', pack: 'st80src.dsk', command: 'fillram;alto80load alto.im', cycle: 400000000 }
];
const ST80SRC_SNAPSHOT = { file: 'st80-st80src.json', pack: 'st80src.dsk', command: 'fillram;alto80load snapshot.im', cycle: 400000000, screenshot: 'st80-st80src-snapshot-screen.png' };
const ST80_TIMEOUT_MILLIS = 600000;
const BELOW_SMALLTALK_80 = { top: 600, bottom: 808 };

async function smalltalk80State(page) {
  return page.evaluate(rows => {
    const data = document.getElementById('altoScreen').getContext('2d').getImageData(0, rows.top, 606, rows.bottom - rows.top).data;
    let black = 0;
    for (let i = 0; i < data.length; i += 4) {
      black += data[i] === 0 ? 1 : 0;
    }
    return { smalltalk80: black >= 0.99 * data.length / 4, cycles: Module.altoCycles(), halt: window.interimHalt === undefined ? null : window.interimHalt };
  }, BELOW_SMALLTALK_80);
}

async function loadSmalltalk80(page, command, cycle) {
  await page.waitForFunction(cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined, EXECUTIVE_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS }).catch(() => null);
  await page.click('#altoScreen');
  await typeOnTheAlto(page, keysOf(command));
  await page.waitForFunction(cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined, cycle, { timeout: ST80_TIMEOUT_MILLIS }).catch(() => null);
  return smalltalk80State(page);
}

async function testAppRunsSmalltalk80WithThe3KControlRAM(report, browser, origin) {
  if (!resourcesPresent() || !fs.existsSync(MASTSTLK)) {
    report.log('SKIP app: the run st80-maststlk.json, with the 3K control RAM, loads Smalltalk-80, also after a reset; with 1K it does not (no PROMs or no ' + MASTSTLK + ')');
    return;
  }
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/st80-maststlk.json');
  const run = await page.textContent('#altoRun');
  report.check('app: ?run=runs/st80-maststlk.json shows Smalltalk-80 (maststlk) with the 3K control RAM', run === 'Smalltalk-80 (maststlk), Alto II XM, 3K control RAM', JSON.stringify(run));
  await page.waitForFunction(cycles => Module.altoCycles() > cycles, RESET_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS }).catch(() => null);
  await chooseFromMyComputer(page, 0, MASTSTLK);
  await page.waitForFunction(() => document.getElementById('altoStatus').textContent.includes('from your computer'), null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const loaded = await loadSmalltalk80(page, MASTSTLK_COMMAND, ST80_CYCLE);
  await page.locator('#altoScreen').screenshot({ path: path.join(buildDir, 'smalltalk-80-screen.png') });
  report.check('app: after a reset with maststlk.dsk from the computer, the 3K control RAM of the run runs Smalltalk-80 at cycle ' + ST80_CYCLE + ' with "altost80 altost80feb8.im" typed at the Executive: its screen ends in black from row ' + BELOW_SMALLTALK_80.top + ', with no halt',
        loaded.smalltalk80 && loaded.halt === null, JSON.stringify(loaded));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
  const oneK = { name: 'Smalltalk-80 (maststlk) with 1K', controlRAM: '1K', drive0: 'disks/diablo/good/maststlk.dsk', drive1: null };
  const withOneK = await openApp(browser, origin, [], '?run=runs/st80-1k.json', [['**/runs/st80-1k.json', servedRun(oneK)]]);
  const failed = await loadSmalltalk80(withOneK.page, MASTSTLK_COMMAND, ST80_CYCLE);
  await withOneK.page.locator('#altoScreen').screenshot({ path: path.join(buildDir, 'smalltalk-80-1k-screen.png') });
  report.check('app: the same pack in a run with the 1K control RAM does not run Smalltalk-80 at cycle ' + ST80_CYCLE + ': the run\'s control RAM reaches the Alto', !failed.smalltalk80, JSON.stringify(failed));
  report.check('app: no page errors', withOneK.log.errors.length === 0, JSON.stringify(withOneK.log.errors));
  await withOneK.context.close();
}

function committedRuns() {
  const folder = path.join(buildDir, 'app', 'runs');
  return fs.readdirSync(folder).filter(file => file.endsWith('.json') && file !== 'index.json').sort()
    .map(file => ({ file, text: fs.readFileSync(path.join(folder, file), 'utf8') }))
    .map(({ file, text }) => ({ file, text, run: JSON.parse(text) }));
}

function readByTheWasm(page, runs) {
  return page.evaluate(runs => runs.map(({ file, text }) => Module.readRun('runs/' + file, text)), runs.map(({ file, text }) => ({ file, text })));
}

function packDetail(unit, path) {
  return { text: 'drive ' + unit + ': ' + (path ? path.split('/').pop() : 'none'), title: path || null };
}

function launcherCard({ file, run }, read) {
  const drives = [packDetail(0, run.drive0)].concat(run.drive1 ? [packDetail(1, run.drive1)] : []);
  return { href: 'alto.html?run=runs/' + file, name: run.name, details: [{ text: read.system, title: null }, { text: read.controlRAM + ' control RAM', title: null }].concat(drives), description: run.description ? run.description.replace(/`/g, '') : null };
}

function launcherCards(page) {
  return page.evaluate(() => Array.from(document.querySelectorAll('#runs > li')).map(card => {
    const shown = selector => card.querySelector(selector) === null ? null : card.querySelector(selector).textContent;
    return { href: card.querySelector('h2 a').getAttribute('href'), name: shown('h2 a'), details: Array.from(card.querySelectorAll('.details li')).map(detail => ({ text: detail.textContent, title: detail.getAttribute('title') })), description: shown('.description') };
  }));
}

function runsToggle(page) {
  return page.evaluate(() => { const toggle = document.getElementById('runsToggle'); return toggle === null ? null : { visible: toggle.offsetParent !== null, text: toggle.textContent }; });
}

async function showAllRuns(page, count) {
  const toggle = await runsToggle(page);
  if (toggle !== null && toggle.visible) {
    await page.click('#runsToggle');
  }
  await page.waitForFunction(count => document.querySelectorAll('#runs > li').length >= count, count, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
}

function webRuns() {
  return committedRuns().filter(({ run }) => run.ethernet !== 'udp');
}

async function testLauncherListsTheRuns(report, browser, origin) {
  const runs     = webRuns();
  const featured = runs.filter(({ run }) => run.featured === true);
  const first    = featured.length > 0 ? featured : runs;
  const context  = await browser.newContext();
  const page     = await context.newPage();
  const log      = watch(page);
  await page.route(...WITHOUT_PROMS);
  await page.goto(origin + '/app/');
  await page.waitForFunction(count => document.querySelectorAll('#runs > li').length >= count, first.length, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const shownFirst = await launcherCards(page);
  const read       = await readByTheWasm(page, runs);
  const cardOf     = committed => launcherCard(committed, read[runs.indexOf(committed)]);
  report.check('app: the launcher, the root page of the site, shows first the committed runs that say featured, in order, or every run when none does',
        JSON.stringify(shownFirst) === JSON.stringify(first.map(cardOf)), JSON.stringify(shownFirst.map(card => card.href)));
  await showAllRuns(page, runs.length);
  const shown = await launcherCards(page);
  report.check('app: the launcher, once it shows all the runs, shows a card for each run file of runs/, in order, titled with its name linked to the page with run=runs/<file>, its description, and small details: its Alto, its control RAM and the file name of each pack, the path relative to restricted/ as its title, drive 1 only when it holds one',
        JSON.stringify(shown) === JSON.stringify(runs.map(cardOf)), JSON.stringify(shown));
  await page.locator('#runs > li .thumbnail >> nth=0').scrollIntoViewIfNeeded();
  const thumbnail = await page.locator('#runs > li .thumbnail >> nth=0').boundingBox();
  await page.mouse.click(thumbnail.x + thumbnail.width / 2, thumbnail.y + thumbnail.height / 2);
  await page.waitForFunction(() => document.getElementById('altoRun') !== null && document.getElementById('altoRun').textContent !== 'none', null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const opened = await page.evaluate(() => ({ search: location.search, run: document.getElementById('altoRun') === null ? null : document.getElementById('altoRun').textContent }));
  report.check('app: a click anywhere on a card of the launcher, its thumbnail too, opens the page with its run', opened.search === '?run=runs/' + runs[0].file && opened.run === runs[0].run.name + ', ' + read[0].system + ', ' + read[0].controlRAM + ' control RAM', JSON.stringify(opened));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function committedRooms() {
  const folder = path.join(buildDir, 'app', 'rooms');
  return fs.readdirSync(folder).filter(file => file.endsWith('.json') && file !== 'index.json').sort()
    .map(file => ({ file, room: JSON.parse(fs.readFileSync(path.join(folder, file), 'utf8')) }));
}

function launcherRoomCards(page) {
  return page.evaluate(() => Array.from(document.querySelectorAll('#rooms > li')).map(card => {
    const shown = selector => card.querySelector(selector) === null ? null : card.querySelector(selector).textContent;
    return { href: card.querySelector('h2 a').getAttribute('href'), name: shown('h2 a'), details: Array.from(card.querySelectorAll('.details li')).map(detail => detail.textContent), description: shown('.description') };
  }));
}

function launcherRoomCard({ file, room }) {
  return { href: 'room.html?room=rooms/' + file, name: room.name, details: [room.machines.length + ' Altos'].concat(room.machines.map(machine => machine.label)), description: room.description ? room.description.replace(/`/g, '') : null };
}

async function testLauncherListsTheRoomsBeforeTheRuns(report, browser, origin) {
  const rooms   = committedRooms();
  const context = await browser.newContext();
  const page    = await context.newPage();
  const log     = watch(page);
  await page.route(...WITHOUT_PROMS);
  await page.goto(origin + '/app/');
  await page.waitForFunction(count => document.querySelectorAll('#rooms > li').length >= count && document.querySelectorAll('#runs > li').length > 0, rooms.length, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const shown  = await launcherRoomCards(page);
  const before = await page.evaluate(() => document.getElementById('rooms') !== null && (document.getElementById('rooms').compareDocumentPosition(document.getElementById('runs')) & Node.DOCUMENT_POSITION_FOLLOWING) !== 0);
  report.check('app: the launcher shows a card for each room file of rooms/, in order, before the runs, the music-xmsmall room first, titled with its name linked to room.html with room=rooms/<file>, its description, and its number of Altos and their labels as details',
        rooms.length > 0 && rooms[0].file === 'music-xmsmall.json' && before && JSON.stringify(shown) === JSON.stringify(rooms.map(launcherRoomCard)), JSON.stringify({ before, shown }));
  report.check('app: the launcher\'s room cards are cards as the runs\' are, of the same width',
        await page.evaluate(() => document.querySelector('#rooms > li') !== null && document.querySelector('#rooms > li').getBoundingClientRect().width === document.querySelector('#runs > li').getBoundingClientRect().width), 'widths differ');
  await page.click('#rooms > li h2 a');
  await page.waitForFunction(() => document.getElementById('roomName') !== null, null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const opened = await page.evaluate(() => location.pathname.split('/').pop() + location.search);
  report.check('app: a click on a room card opens the room page with its room', opened === 'room.html?room=rooms/' + rooms[0].file, JSON.stringify(opened));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testLauncherSaysWhatIsWrongWithARoom(report, browser, origin) {
  const context = await browser.newContext();
  const page    = await context.newPage();
  const log     = watch(page);
  await page.route(...WITHOUT_PROMS);
  await page.route('**/rooms/index.json', route => route.fulfill({ status: 200, contentType: 'application/json', body: JSON.stringify(['music-xmsmall.json', 'nowhere.json']) }));
  await page.route('**/rooms/nowhere.json', servedRun({ name: 'Nowhere', machines: [{ run: 'nope', label: 'Nope' }] }));
  await page.goto(origin + '/app/');
  await page.waitForFunction(() => document.getElementById('runsStatus').textContent !== '', null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const shown = { names: (await launcherRoomCards(page)).map(card => card.name), status: await page.textContent('#runsStatus') };
  report.check('app: the launcher leaves out a room that names a run with no run file and says why, as RoomCatalogue does',
        shown.names.length === 1 && shown.status.includes('the room nowhere.json says machine 1\'s run "nope": it names a run, and there is no run nope.json'), JSON.stringify(shown));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function testCommittedRunsSayWhatTheyAreAndWhatToDo(report) {
  const runs        = committedRuns();
  const unexplained = runs.filter(({ run }) => typeof run.description !== 'string' || run.description === '' || typeof run.help !== 'string' || run.help === '').map(({ file }) => file);
  report.check('runs: each committed run has a description, what it is, and a help, what the user can type at the Executive', unexplained.length === 0, JSON.stringify(unexplained));
  const commands  = [{ file: 'st80-maststlk.json', command: MASTSTLK_COMMAND }].concat(SMALLTALK_80_RUNS);
  const smalltalk = runs.filter(({ file }) => commands.some(command => command.file === file)).map(({ file, run }) => ({ file, controlRAM: run.controlRAM, description: run.description, help: run.help }));
  const wrong     = smalltalk.filter(({ file, controlRAM, description, help }) => controlRAM !== '3K' || description !== 'Smalltalk-80 (needs the 3K control RAM)' || !help.includes(commands.find(command => command.file === file).command) || !help.includes(MOUSE_HELP));
  report.check('runs: each Smalltalk-80 run says it needs the 3K control RAM, and its help names the command to type at the Executive and the mouse buttons', smalltalk.length === 3 && wrong.length === 0, JSON.stringify(wrong));
  const threeK = runs.filter(({ run }) => run.controlRAM === '3K').map(({ file }) => file).sort();
  report.check('runs: the 3K control RAM is for the Smalltalk-80 runs and the Mesa Alto Gateway, whose GateParameterAlto stops on the 1K RAM', JSON.stringify(threeK) === JSON.stringify(commands.map(({ file }) => file).concat(['gateway.json']).sort()), JSON.stringify(threeK));
  const unnamed = SMALLTALK_76_RUNS.filter(file => !runs.some(committed => committed.file === file && committed.run.help.includes(MOUSE_HELP)));
  report.check('runs: the Smalltalk-76 runs, xmsmall, st76, xmst76, diablo44-blank, st80 and st76-boots, name the mouse buttons in their help, as Smalltalk-76 menus need YELLOW', unnamed.length === 0, JSON.stringify(unnamed));
  const unsaid = BRAVO_X_RUNS.map(({ file, start }) => ({ file, run: runs.find(committed => committed.file === file), texts: [start].concat(BRAVO_X_HELP) }))
                             .map(({ file, run, texts }) => ({ file, unsaid: texts.filter(text => run === undefined || !run.run.help.includes(text)) }))
                             .filter(({ unsaid }) => unsaid.length > 0);
  report.check('runs: the Bravo X runs, bravox, bravox-bfs and bravox54, say in their help how to start Bravo X and how to use it, as the Xerox Document System Editor 5.1 manual tells: the mouse buttons, marking a menu command with RED, inserting, selecting, saving with Save all, opening with Documents and Get, and leaving with Exec', unsaid.length === 0, JSON.stringify(unsaid));
  const unsaidBravo = BRAVO_RUNS.filter(file => !runs.some(committed => committed.file === file && committed.run.help.includes(BRAVO_HELP)));
  report.check('runs: nonprog, nonprog-bfs, gsl and the other runs whose packs hold Bravo.run say in their help how to use Bravo, as the Bravo Manual of the Alto User\'s Handbook tells: typing Bravo at the Executive, the mouse buttons, selecting, and the typed commands Insert, Delete, Put, Get and Quit', unsaidBravo.length === 0, JSON.stringify(unsaidBravo));
}

const MUSIC_STEPS = [
  { cycle: 30000000, keys: keysOf('12/18 1200') },
  { cycle: 60000000, shifted: 'Digit2', keys: keysOf('hh') },
  { cycle: 200000000, keys: keysOf('resume hh.sv2') },
  { cycle: 420000000, keys: keysOf('hh p').slice(0, -1).concat(['ArrowDown']) }
];
const MUSIC_TYPED = ['12/18 1200', '@hh', 'resume hh.sv2', 'hh p'];
const MUSIC_SILENCE_CYCLE = 520000000;

function committedMusicRun() {
  return committedRuns().find(({ file }) => file === 'music.json').run;
}

async function testTheMusicRunIsAnAltoIAndSaysWhatToType(report) {
  const music  = committedMusicRun();
  const missed = MUSIC_TYPED.concat(['LF', 'Down arrow', 'Return']).filter(text => !music.help.includes(text));
  report.check('runs: music.json, the Smalltalk-72 Music System, runs on the Alto I, says so in its description, and its help names what to type: ' + MUSIC_TYPED.join(', ') + ', the LF key (Down arrow) and Return',
        music.system === 'Alto I' && music.description.includes('Alto I') && missed.length === 0, JSON.stringify({ system: music.system, description: music.description, missed }));
}

const ANIMATION_TYPED = ['12/18 1200', '@a', 'resume asmall.sv', '3+4'];

const ANIMATION_KEYS = ['LF', 'Down arrow', 'Return', 'Esc', 'Shift+2', 'Left arrow', "Shift+'"];

async function testTheAnimationRunIsAnAltoIAndSaysWhatToType(report) {
  const animation = committedRuns().find(({ file }) => file === 'animation.json').run;
  const missed    = ANIMATION_TYPED.concat(ANIMATION_KEYS, ['no music', 'music.json']).filter(text => !animation.help.includes(text));
  report.check('runs: animation.json, the Smalltalk-72 Animation System, runs on the Alto I, says so in its description, and its help names what to type: ' + ANIMATION_TYPED.join(', ') + ', the keys ' + ANIMATION_KEYS.join(', ') + ', and that its music is on music.json',
        animation.system === 'Alto I' && animation.description.includes('Alto I') && missed.length === 0, JSON.stringify({ system: animation.system, description: animation.description, missed }));
}

async function testAppPlaysTheMusicRunAsItsHelpSays(report, browser, origin) {
  if (!altoIResourcesPresent()) {
    report.log('SKIP app: the run music.json plays Smalltalk-72 music on the Alto I when typed what its help says (no Alto I PROMs or no music.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/music.json');
  const run = await page.textContent('#altoRun');
  report.check('app: ?run=runs/music.json shows the Smalltalk-72 Music System on the Alto I with the 1K control RAM', run === committedMusicRun().name + ', Alto I, 1K control RAM', JSON.stringify(run));
  for (const step of MUSIC_STEPS) {
    await page.waitForFunction(cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined, step.cycle, { timeout: ST80_TIMEOUT_MILLIS }).catch(() => null);
    if (step === MUSIC_STEPS[0]) {
      await page.click('#altoScreen');
    }
    if (step.shifted) {
      await typeShifted(page, step.shifted);
    }
    await typeOnTheAlto(page, step.keys);
  }
  await page.waitForFunction(cycles => Number(document.getElementById('activityDAC').textContent) > 0 || Module.altoCycles() > cycles || window.interimHalt !== undefined, MUSIC_SILENCE_CYCLE, { timeout: ST80_TIMEOUT_MILLIS }).catch(() => null);
  const played = await page.evaluate(() => ({ samples: Number(document.getElementById('activityDAC').textContent), cycles: Module.altoCycles(), halt: window.interimHalt === undefined ? null : window.interimHalt }));
  await page.locator('#altoScreen').screenshot({ path: path.join(buildDir, 'music-screen.png') });
  report.check('app: the run music.json plays: typed what its help says (' + MUSIC_TYPED.join(', ') + ', then LF), the Alto I sends samples to the DAC before cycle ' + MUSIC_SILENCE_CYCLE + ', with no halt',
        played.samples > 0 && played.cycles <= MUSIC_SILENCE_CYCLE + 1000000 && played.halt === null, JSON.stringify(played));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function testCommittedRunsMarkTheirCommands(report) {
  const commands = [{ file: 'xmsmall.json', command: 'resume xmsmall.boot' }, { file: 'st80-maststlk.json', command: MASTSTLK_COMMAND }].concat(SMALLTALK_80_RUNS);
  const unmarked = committedRuns().filter(({ file, run }) => run.help.includes('Type ?') || commands.some(command => command.file === file && !run.help.includes('`' + command.command + '`')))
    .map(({ file, run }) => ({ file, help: run.help }));
  report.check('runs: each committed run marks between backticks the commands its help names, ? and the command that starts its program, so they show in monospace', unmarked.length === 0, JSON.stringify(unmarked));
}

const GAMES_PACK_COMMANDS = ['aclock', 'BootFrom AstroRoids.boot', 'BattleShip', 'breakout', 'calculator', 'Chess', 'clock', 'cutie', 'dali', 'dance', 'equinox', 'Fly', 'BootFrom galaxian.boot', 'Go9', 'Invaders', 'kal', 'kal60', 'kinetic4', 'Life', 'Life64', 'MasterMind', 'maze', 'mazewar', 'missile', 'MugShot', 'othello', 'pacman7', 'BootFrom Petal.Boot', 'Pinball', 'Pinball-easy', 'polygons', 'pool', 'ppong', 'rubic', 'SpaceWar', 'StarWars', 'Trek'];

const ANIMATION_COMMANDS = ['12/18 1200', '@a', 'resume asmall.sv', '3+4`', 'for i to 4 (@ turn 90 go 100)`', '@ home erase`', 'for i to 120 (@ go i turn 89)`', 'to square size (:size. for i to 4 (@ go size turn 90))`', 'for j to 12 (square 80. @ turn 30)`', '"joe _ turtle`', 'joe turn 45 go 80 turn 90 go 80`', 'repeat (@ goto mx my)`', '"disp _ dispframe 16 480 8 220 string 2000`', 'show for`', 'disp clear`', 'to box : pal size (isnew?("pal _ turtle. "size _ 50. SELF draw. !SELF) %draw?(for i to 4 (pal go size turn 90)) %undraw?(pal white. SELF draw. pal black) %turn?(SELF undraw. pal turn :. SELF draw) %grow?(SELF undraw. "size _ size + :. SELF draw))`', '"joe _ box`', 'joe turn 30`', 'joe grow 20`', '"jill _ box`', 'for k to 10 (joe turn 20. jill turn 340)`', 'repeat (joe turn 11. jill turn 347)`'];

const TYPED_COMMANDS = {
  'xmsmall.json': ['resume xmsmall.boot', 'Rectangle new fromuser comp.', "ParagraphEditor understands: 'complementfrom: a to: b [super complementfrom: a to: b. super complementfrom: (a origin+2 rect: a corner+2) to: (b origin+2 rect: b corner+2)]'", "ParagraphEditor understands: 'scrollUp: n [self scrollby: n asFloat/self lineheight]'"],
  'xmst76.json': ['resume xmsmall.boot'],
  'diablo44-blank.json': ['resume xmsmall.boot'],
  'st76.json': ['resume release.boot', "ParagraphEditor understands: 'scrollUp: n [self scrollby: n asFloat/self lineheight]'"],
  'st80.json': ['resume small.boot'],
  'st80-asprstlk.json': ['fillram;d80load alto.im'],
  'st80-maststlk.json': [MASTSTLK_COMMAND],
  'st80-st80src.json': ['fillram;alto80load alto.im', 'fillram;alto80load snapshot.im'],
  'animation.json': ANIMATION_COMMANDS,
  'music.json': ['12/18 1200', '@hh', 'resume hh.sv2'],
  'animbkup.json': ['12/18 1300', '?'],
  'games.json': GAMES_PACK_COMMANDS,
  'allgames.json': GAMES_PACK_COMMANDS,
  'gamesb.json': ['BattleShip', 'Chess', 'Fly', 'Go9', 'Invaders', 'Kinetic4', 'MasterMind', 'maze', 'MugShot', 'Pinball-easy', 'Pool', 'spacewar', 'Trek', 'Turkey', 'Z-PACMAN'],
  'clark-games.json': ['AClock', 'Dali', 'Equinox', 'Kal', 'Kal60', 'Kinetic4', 'Maze', 'PacMan7', 'Polygons', 'Pool', 'PPong'],
  'mesa5.json': ['Binder', 'Bravo', 'Compiler', 'Mesa', 'Neptune', 'Mesa tachy'],
  'st76-boots.json': ['Install', 'resume calendar.boot', 'resume xmcalendar.boot', 'resume QuickSilver.boot'],
  'alto-boots.json': ['Install', 'BootFrom Boggs.boot', 'BootFrom CRTTest.boot', 'BootFrom DMT.boot', 'BootFrom EDP.boot', 'BootFrom EtherLoad.boot', 'BootFrom FTP.boot', 'BootFrom Invaders.boot', 'BootFrom Kal.boot', 'BootFrom KeyTest.boot', 'BootFrom MadTest.boot', 'BootFrom MissileCommand.boot', 'BootFrom Neptune.boot', 'BootFrom NetExec.boot', 'BootFrom PinBall.boot', 'BootFrom Pool.boot', 'BootFrom Reversi.boot', 'BootFrom StarWars.boot', 'BootFrom Trek.boot', 'BootFrom What.boot'],
  'netboot-games.json': ['Install', 'BootFrom AstroRoids.boot', 'BootFrom DMT-netboot.boot', 'BootFrom Galaxians.boot', 'BootFrom Invaders-netboot.boot', 'BootFrom IranWars.boot', 'BootFrom Pinball-netboot.boot', 'BootFrom Pool-netboot.boot', 'BootFrom StarTrek.boot', 'BootFrom StarWars-netboot.boot'],
  'st80-dec80.json': ['Install', 'resume small.boot'],
  'mesa6.json': ['Install', 'Draw', 'Neptune', 'Mesa PressOut triarithimpl triangles'],
  'gateway.json': ['Install', 'InstallSwat', 'RunMesa Gateway'],
  'spruce-server-trident.json': ['spruce'],
  'ifs-trident.json': ['tfu certify 1', 'tfu erase', 'tfu directory'],
  'trident-blank.json': ['tfu certify 1', 'tfu erase', 'tfu directory'],
  'cable-diag.json': ['Ftp', 'Retrieve DIAG.CM', 'Quit'],
  'spruce-print.json': ['Spruce print align.press'],
  'orbittest.json': ['orbittest'],
  'nonprog.json': ['CHAT', 'DRAW', 'Laurel', 'MARKUP'],
  'gsl.json': ['CHAT', 'DRAW', 'Laurel', 'MARKUP'],
  'bcpl.json': ['CHAT', 'DRAW', 'MARKUP', 'SCAVENGER']
};

const SHIFT_LF = '`';

function shownText(command) {
  return command.text.endsWith(SHIFT_LF) ? command.text.slice(0, -1) : command.text;
}

function testCommittedRunsGiveTheCommandsTheirHelpNames(report) {
  const wrong = committedRuns().filter(({ file, run }) => {
    const commands = run.commands || [];
    const texts    = commands.map(command => command.text);
    return JSON.stringify(texts) !== JSON.stringify(TYPED_COMMANDS[file] || []) || commands.some(command => typeof command.label !== 'string' || command.label === '' || !run.help.includes('`' + shownText(command) + '`'));
  }).map(({ file, run }) => ({ file, commands: run.commands }));
  report.check('runs: the committed runs whose help names the commands that start their program give them as commands, each labelled and between backticks in the help, without the backquote, Shift+LF, that ends a Smalltalk-72 line to run it, and the other runs give none', wrong.length === 0, JSON.stringify(wrong));
}

function testCommittedRunsFeatureAFew(report) {
  const runs     = committedRuns();
  const featured = runs.filter(({ run }) => run.featured === true).map(({ file }) => file);
  const wrong    = runs.filter(({ run }) => run.featured !== undefined && run.featured !== true && run.featured !== false).map(({ file, run }) => ({ file, featured: run.featured }));
  report.check('runs: some committed runs say featured true, not all, so the launcher starts on a few, and none says featured anything but true or false',
        featured.length > 0 && featured.length < runs.length && wrong.length === 0, JSON.stringify({ featured, wrong }));
}

function testCommittedRunsNameTheirScreenshots(report) {
  const runs    = committedRuns();
  const unnamed = runs.filter(({ file, run }) => run.screenshot !== 'screenshots/' + file.replace(/\.json$/, '.png')).map(({ file, run }) => ({ file, screenshot: run.screenshot }));
  report.check('runs: each committed run names its screenshot, screenshots/<run>.png under restricted/, the name Screenshot gives it', runs.length === 54 && unnamed.length === 0, JSON.stringify(unnamed));
}

async function openLauncherWithRuns(browser, origin, runs) {
  const context = await browser.newContext();
  const page    = await context.newPage();
  const log     = watch(page);
  await page.route('**/runs/index.json', route => route.fulfill({ status: 200, contentType: 'application/json', body: JSON.stringify(Object.keys(runs)) }));
  await page.route('**/rooms/index.json', route => route.fulfill({ status: 200, contentType: 'application/json', body: '[]' }));
  for (const file of Object.keys(runs)) {
    await page.route('**/runs/' + file, servedRun(runs[file]));
  }
  await page.goto(origin + '/app/');
  await page.waitForFunction(() => document.querySelectorAll('#runs > li').length > 0 || document.getElementById('runsStatus').textContent !== '', null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  return { context, page, log };
}

async function launcherNames(page) {
  return (await launcherCards(page)).map(card => card.name);
}

const FEATURED_RUNS = {
  'animation.json': { name: 'Animation', featured: false, drive0: null },
  'games.json':     { name: 'Games', featured: true, drive0: null },
  'josh.json':      { name: 'Josh', drive0: null },
  'xmsmall.json':   { name: 'Smalltalk-76', featured: true, drive0: null }
};

async function testLauncherShowsTheFeaturedRunsThenAll(report, browser, origin) {
  const { context, page, log } = await openLauncherWithRuns(browser, origin, FEATURED_RUNS);
  const featured = { names: await launcherNames(page), toggle: await runsToggle(page) };
  report.check('app: the launcher shows only the runs that say featured true, sorted by file name as RunCatalogue sorts them and runs/index.json lists them, and a Show all runs button that counts every run',
        JSON.stringify(featured) === JSON.stringify({ names: ['Games', 'Smalltalk-76'], toggle: { visible: true, text: 'Show all runs (4)' } }), JSON.stringify(featured));
  await page.click('#runsToggle');
  const all = { names: await launcherNames(page), toggle: await runsToggle(page) };
  report.check('app: Show all runs shows every run in order, and the button turns into Show featured runs',
        JSON.stringify(all) === JSON.stringify({ names: ['Animation', 'Games', 'Josh', 'Smalltalk-76'], toggle: { visible: true, text: 'Show featured runs' } }), JSON.stringify(all));
  await page.click('#runsToggle');
  const again = { names: await launcherNames(page), toggle: await runsToggle(page) };
  report.check('app: Show featured runs shows only the featured runs again',
        JSON.stringify(again) === JSON.stringify(featured), JSON.stringify(again));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const COLORED_RUNS = {
  'green.json': { name: 'Green', description: 'Dark, type `?`', backgroundColor: '#24483e', drive0: null },
  'paper.json': { name: 'Paper', description: 'Light, type `?`', backgroundColor: '#f3ead2', drive0: null },
  'plain.json': { name: 'Plain', description: 'No color, type `?`', drive0: null }
};

function cardColors() {
  return Array.from(document.querySelectorAll('#runs > li')).map(card => ({
    card: getComputedStyle(card).backgroundColor,
    title: getComputedStyle(card.querySelector('h2 a')).color,
    description: getComputedStyle(card.querySelector('.description')).color,
    code: getComputedStyle(card.querySelector('.description code')).color
  }));
}

async function testLauncherShowsTheBackgroundColorOfARunOnItsCard(report, browser, origin) {
  const { context, page, log } = await openLauncherWithRuns(browser, origin, COLORED_RUNS);
  const light  = 'rgb(230, 232, 235)';
  const dark   = 'rgb(18, 20, 23)';
  const colors = await page.evaluate(cardColors);
  report.check('app: the launcher paints the card of a run with its backgroundColor, its texts dark on a light color and light on a dark one, its commands as always',
        JSON.stringify(colors.slice(0, 2)) === JSON.stringify([{ card: 'rgb(36, 72, 62)', title: light, description: light, code: light }, { card: 'rgb(243, 234, 210)', title: dark, description: dark, code: light }]), JSON.stringify(colors));
  report.check('app: the launcher leaves the card of a run with no backgroundColor as it was',
        JSON.stringify(colors[2]) === JSON.stringify({ card: 'rgb(27, 30, 35)', title: light, description: light, code: light }), JSON.stringify(colors));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testLauncherShowsEveryRunWhenNoneIsFeatured(report, browser, origin) {
  const { context, page, log } = await openLauncherWithRuns(browser, origin, { 'games.json': { name: 'Games', drive0: null }, 'josh.json': { name: 'Josh', featured: false, drive0: null } });
  const shown = { names: await launcherNames(page), toggle: await runsToggle(page) };
  report.check('app: the launcher shows every run, and no Show all runs button, when no run says featured true',
        JSON.stringify(shown.names) === JSON.stringify(['Games', 'Josh']) && shown.toggle !== null && !shown.toggle.visible, JSON.stringify(shown));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testLauncherSaysWhatIsWrongWithAFeatured(report, browser, origin) {
  const { context, page, log } = await openLauncherWithRuns(browser, origin, {
    'games.json':  { name: 'Games', featured: true, drive0: null },
    'josh.json':   { name: 'Josh', drive0: null },
    'nulled.json': { name: 'Nulled', featured: null, drive0: null },
    'said.json':   { name: 'Said', featured: 'yes', drive0: null }
  });
  const shown = { names: await launcherNames(page), toggle: await runsToggle(page), status: await page.textContent('#runsStatus') };
  report.check('app: the launcher leaves out a run whose featured is not true or false and says why, as alto.html says what is wrong with a run, one line a run',
        JSON.stringify(shown) === JSON.stringify({ names: ['Games'], toggle: { visible: true, text: 'Show all runs (2)' }, status: 'the run runs/nulled.json says featured null: it is true or false\nthe run runs/said.json says featured "yes": it is true or false' }),
        JSON.stringify(shown));
  const lines = await page.evaluate(() => getComputedStyle(document.getElementById('runsStatus')).whiteSpace);
  report.check('app: the launcher shows each problem on a line of its own', lines === 'pre-line', JSON.stringify(lines));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testLauncherLeavesOutTheRunsOnTheUDPCable(report, browser, origin) {
  const { context, page, log } = await openLauncherWithRuns(browser, origin, {
    'cabled.json': { name: 'Cabled', featured: true, ethernet: 'udp', drive0: null },
    'games.json':  { name: 'Games', featured: true, drive0: null },
    'josh.json':   { name: 'Josh', ethernet: 'none', drive0: null }
  });
  const featured = { names: await launcherNames(page), toggle: await runsToggle(page), status: await page.textContent('#runsStatus') };
  report.check('app: the launcher leaves out a run whose Alto is plugged into the UDP cable, which alto.html refuses, does not count it and says nothing about it: the iOS app runs it',
        JSON.stringify(featured) === JSON.stringify({ names: ['Games'], toggle: { visible: true, text: 'Show all runs (2)' }, status: '' }), JSON.stringify(featured));
  await page.click('#runsToggle');
  const all = await launcherNames(page);
  report.check('app: Show all runs leaves out the runs on the UDP cable too', JSON.stringify(all) === JSON.stringify(['Games', 'Josh']), JSON.stringify(all));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testLauncherSaysWhatIsWrongWithARun(report, browser, origin) {
  const { context, page, log } = await openLauncherWithRuns(browser, origin, {
    'games.json': { name: 'Games', featured: true, drive0: null },
    'typed.json': { name: 'Typed', drive0: null, commands: '?' }
  });
  const shown = { names: await launcherNames(page), status: await page.textContent('#runsStatus') };
  report.check('app: the launcher leaves out a run that RunJSON refuses, as one whose commands are not a list, and says why, as alto.html does',
        JSON.stringify(shown) === JSON.stringify({ names: ['Games'], status: 'the run runs/typed.json says commands "?": it is a list of commands, each with a label and a text' }), JSON.stringify(shown));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testLauncherShowsTheDescriptionButNotTheHelpOfARun(report, browser, origin) {
  const described = { name: 'Described', description: 'What this run is', help: 'Type ? at the Executive.', drive0: null };
  const plain     = { name: 'Plain', drive0: null };
  const context   = await browser.newContext();
  const page      = await context.newPage();
  const log       = watch(page);
  await page.route('**/runs/index.json', route => route.fulfill({ status: 200, contentType: 'application/json', body: JSON.stringify(['described.json', 'plain.json']) }));
  await page.route('**/runs/described.json', servedRun(described));
  await page.route('**/runs/plain.json', servedRun(plain));
  await page.goto(origin + '/app/');
  await page.waitForFunction(() => document.querySelectorAll('#runs > li').length >= 2, null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const shown = await page.evaluate(help => Array.from(document.querySelectorAll('#runs > li')).map(card => ({ description: card.querySelector('.description') === null ? null : card.querySelector('.description').textContent, help: card.textContent.includes(help) })), described.help);
  report.check('app: the launcher shows the description of a run under its link, and nothing for a run with none, but not its help, which only the page of the run shows',
        JSON.stringify(shown) === JSON.stringify([{ description: described.description, help: false }, { description: null, help: false }]), JSON.stringify(shown));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const LONG_NAME = 'A run with a name long enough to take more than two lines in a card of the launcher';

function shownLinesOfTheFirstCard() {
  const card  = document.querySelector('#runs > li');
  const lines = element => ({ lines: Math.round(element.clientHeight / parseFloat(getComputedStyle(element).lineHeight)), clipped: element.scrollHeight > element.clientHeight });
  return { title: lines(card.querySelector('h2')), description: lines(card.querySelector('.description')), tooltip: card.querySelector('h2 a').title };
}

async function testLauncherClampsTheTitleAndDescriptionOfACardToTwoLines(report, browser, origin) {
  const description = committedRuns().find(({ file }) => file === 'animation.json').run.description;
  const context     = await browser.newContext({ viewport: { width: 1440, height: 900 } });
  const page        = await context.newPage();
  const log         = watch(page);
  await page.route('**/runs/index.json', route => route.fulfill({ status: 200, contentType: 'application/json', body: JSON.stringify(['long.json']) }));
  await page.route('**/runs/long.json', servedRun({ name: LONG_NAME, description, drive0: null }));
  await page.goto(origin + '/app/');
  await page.waitForFunction(() => document.querySelector('#runs .description') !== null, null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const shown = await page.evaluate(shownLinesOfTheFirstCard);
  report.check('app: the launcher clamps the title and the description of a card to two lines, so the cards of a row are about as tall, and gives the whole title and description as the tooltip of its link',
        JSON.stringify(shown) === JSON.stringify({ title: { lines: 2, clipped: true }, description: { lines: 2, clipped: true }, tooltip: LONG_NAME + '\n' + description.replace(/`/g, '') }), JSON.stringify(shown));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const MARKED_HELP = 'Type `?` for the files. Type `resume xmsmall.boot` to start. <b>not bold</b>';

function shownMarkedText(selector) {
  const element = document.querySelector(selector);
  return element === null ? null : {
    text:      element.textContent,
    commands:  Array.from(element.querySelectorAll('code')).map(code => code.textContent),
    monospace: Array.from(element.querySelectorAll('code')).every(code => getComputedStyle(code).fontFamily.includes('monospace')),
    elements:  Array.from(element.querySelectorAll('*')).map(child => child.tagName)
  };
}

function expectedMarkedText() {
  return { text: MARKED_HELP.replace(/`/g, ''), commands: ['?', 'resume xmsmall.boot'], monospace: true, elements: ['CODE', 'CODE'] };
}

async function testLauncherShowsTheCommandsOfARunInMonospace(report, browser, origin) {
  const context = await browser.newContext();
  const page    = await context.newPage();
  const log     = watch(page);
  await page.route('**/runs/index.json', route => route.fulfill({ status: 200, contentType: 'application/json', body: JSON.stringify(['marked.json']) }));
  await page.route('**/runs/marked.json', servedRun({ name: 'Marked', description: MARKED_HELP, drive0: null }));
  await page.goto(origin + '/app/');
  await page.waitForFunction(() => document.querySelector('#runs .description') !== null, null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const shown = await page.evaluate(shownMarkedText, '#runs .description');
  report.check('app: the launcher shows each command of a description, between backticks in the run, in monospace with no backticks, and the rest as plain text, never as HTML',
        JSON.stringify(shown) === JSON.stringify(expectedMarkedText()), JSON.stringify(shown));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppShowsTheCommandsOfTheRunInMonospace(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/marked.json', [WITHOUT_PROMS, ['**/runs/marked.json', servedRun({ name: 'Marked', description: MARKED_HELP, help: MARKED_HELP, drive0: null })]]);
  await statusOnceSettled(page);
  const shown = [await page.evaluate(shownMarkedText, '#altoDescription'), await page.evaluate(shownMarkedText, '#altoHelp')];
  report.check('app: shows each command of the run\'s description or help, between backticks in the run, in monospace with no backticks, and the rest as plain text, never as HTML',
        JSON.stringify(shown) === JSON.stringify([expectedMarkedText(), expectedMarkedText()]), JSON.stringify(shown));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const PNG = Buffer.from('iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR42mNkYPhfDwAChwGA60e6kgAAAABJRU5ErkJggg==', 'base64');

function servedPNG(route) {
  return route.fulfill({ status: 200, contentType: 'image/png', body: PNG });
}

function servedScreenshotList(paths) {
  return ['**/app/screenshots.json', route => route.fulfill({ status: 200, contentType: 'application/json', body: JSON.stringify(paths) })];
}

async function launcherThumbnails(browser, origin, runs, routes) {
  const context = await browser.newContext();
  const page    = await context.newPage();
  const log     = watch(page);
  await page.route('**/runs/index.json', route => route.fulfill({ status: 200, contentType: 'application/json', body: JSON.stringify(runs.map(run => run.name + '.json')) }));
  for (const run of runs) {
    await page.route('**/runs/' + run.name + '.json', servedRun(run));
  }
  for (const [url, handler] of routes) {
    await page.route(url, handler);
  }
  await page.goto(origin + '/app/');
  await page.waitForFunction(count => document.querySelectorAll('#runs > li').length >= count, runs.length, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  await page.waitForLoadState('networkidle');
  const shown = await page.evaluate(() => Array.from(document.querySelectorAll('#runs > li')).map(card => {
    const thumbnail = card.firstElementChild;
    return { thumbnailFirst: thumbnail.classList.contains('thumbnail'), images: Array.from(card.querySelectorAll('img')).map(image => ({ src: image.getAttribute('src'), loaded: image.complete && image.naturalWidth > 0, inThumbnail: image.parentElement === thumbnail })), text: thumbnail.textContent };
  }));
  await context.close();
  return { shown, fetched: log.requests.filter(request => request.includes('/restricted/screenshots/')).sort(), errors: log.errors };
}

const NO_SCREENSHOT_CARD = { thumbnailFirst: true, images: [], text: 'No screenshot' };

async function testLauncherShowsTheScreenshotOfARun(report, browser, origin) {
  const pictured = { name: 'pictured', screenshot: 'screenshots/pictured.png', drive0: null };
  const missing  = { name: 'missing', screenshot: 'screenshots/missing.png', drive0: null };
  const unsaved  = { name: 'unsaved', screenshot: 'screenshots/unsaved.png', drive0: null };
  const plain    = { name: 'plain', drive0: null };
  const listed   = await launcherThumbnails(browser, origin, [missing, pictured, plain, unsaved],
                         [servedScreenshotList(['screenshots/pictured.png', 'screenshots/missing.png']), ['**/restricted/screenshots/pictured.png', servedPNG], ['**/restricted/screenshots/missing.png', notFound]]);
  report.check('app: the launcher shows the screenshot of a run, its path relative to restricted/, as the thumbnail on top of its own card, and "No screenshot" there for a run with no screenshot, one not saved or one that cannot be fetched',
        JSON.stringify(listed.shown) === JSON.stringify([NO_SCREENSHOT_CARD, { thumbnailFirst: true, images: [{ src: 'restricted/screenshots/pictured.png', loaded: true, inThumbnail: true }], text: '' }, NO_SCREENSHOT_CARD, NO_SCREENSHOT_CARD]), JSON.stringify(listed.shown));
  report.check('app: the launcher asks only for the screenshots that the runs name and screenshots.json lists as saved, so a run whose screenshot is not saved asks for nothing',
        JSON.stringify(listed.fetched) === JSON.stringify(['/app/restricted/screenshots/missing.png', '/app/restricted/screenshots/pictured.png']), JSON.stringify(listed.fetched));
  const unlisted = await launcherThumbnails(browser, origin, [pictured, plain], [['**/app/screenshots.json', notFound], ['**/restricted/screenshots/pictured.png', servedPNG]]);
  report.check('app: with no screenshots.json, as from a server that is not serve-wasm.sh, the launcher asks for no screenshot and shows No screenshot on every card',
        JSON.stringify(unlisted.fetched) === '[]' && JSON.stringify(unlisted.shown) === JSON.stringify([NO_SCREENSHOT_CARD, NO_SCREENSHOT_CARD]), JSON.stringify(unlisted));
  report.check('app: no page errors', listed.errors.length === 0 && unlisted.errors.length === 0, JSON.stringify(listed.errors.concat(unlisted.errors)));
}

function cardBoxes() {
  const box = element => { const rectangle = element.getBoundingClientRect(); return { left: Math.round(rectangle.left), top: Math.round(rectangle.top), right: Math.round(rectangle.right), bottom: Math.round(rectangle.bottom), width: Math.round(rectangle.width), height: Math.round(rectangle.height) }; };
  return { cards: Array.from(document.querySelectorAll('#runs > li')).map(card => ({ card: box(card), thumbnail: box(card.querySelector('.thumbnail')), title: box(card.querySelector('h2')) })), overflows: document.documentElement.scrollWidth > window.innerWidth };
}

function sameSize(boxes) {
  return boxes.every(box => box.width === boxes[0].width && box.height === boxes[0].height);
}

function thumbnailsOnTopOfTheirCards(cards) {
  const border = 1;
  return cards.every(({ card, thumbnail, title }) => thumbnail.top - card.top <= border && thumbnail.left - card.left <= border && card.right - thumbnail.right <= border && title.top >= thumbnail.bottom && title.bottom <= card.bottom);
}

function fourByThree(box) {
  return Math.abs(box.width * 3 - box.height * 4) <= 4;
}

const SMALL_THUMBNAIL_PIXELS = 96;

function thumbnailsBesideTheirTitles(rows) {
  const border = 1;
  return rows.every(({ card, thumbnail, title }) => thumbnail.left - card.left <= border && thumbnail.top - card.top <= border && title.left >= thumbnail.right && title.top < thumbnail.bottom);
}

function threeByFour(box) {
  return Math.abs(box.width * 4 - box.height * 3) <= 4;
}

async function launcherBoxesAt(browser, origin, width, routes) {
  const context = await browser.newContext({ viewport: { width, height: 900 } });
  const page    = await context.newPage();
  const log     = watch(page);
  for (const [url, handler] of routes) {
    await page.route(url, handler);
  }
  await page.goto(origin + '/app/');
  await page.waitForFunction(() => document.querySelectorAll('#runs > li').length >= 5 && document.querySelector('#runs .thumbnail img') !== null, null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const boxes = await page.evaluate(cardBoxes);
  await context.close();
  return { boxes, errors: log.errors };
}

async function testLauncherShowsTheRunsAsAGridOfCards(report, browser, origin) {
  const files  = ['a.json', 'b.json', 'c.json', 'd.json', 'e.json'];
  const routes = [['**/runs/index.json', route => route.fulfill({ status: 200, contentType: 'application/json', body: JSON.stringify(files) })], servedScreenshotList(['screenshots/0.png', 'screenshots/2.png', 'screenshots/4.png']), ['**/restricted/screenshots/*.png', servedPNG]]
    .concat(files.map((file, index) => ['**/runs/' + file, servedRun({ name: 'Run ' + index, description: 'A run', help: index === 0 ? 'A longer help that takes more than one line in a card of the grid, to see that the cards stay aligned.' : 'Type `?`', screenshot: index % 2 === 0 ? 'screenshots/' + index + '.png' : undefined, drive0: 'contralto2/Disks/' + index + '.dsk' })]));
  const wide   = await launcherBoxesAt(browser, origin, 1280, routes);
  const cards  = wide.boxes.cards;
  report.check('app: on a wide window the launcher lays out its cards as a grid, at least three a row, all of one width, each thumbnail on top of its own card above its title and as big in every card, with or without a screenshot, in the 4:3 of the top of an Alto screen',
        cards.length === 5 && cards[0].card.top === cards[1].card.top && cards[1].card.top === cards[2].card.top && cards[1].card.left > cards[0].card.right
        && sameSize(cards.map(card => card.thumbnail)) && cards.every(card => card.card.width === cards[0].card.width)
        && thumbnailsOnTopOfTheirCards(cards) && fourByThree(cards[0].thumbnail) && !wide.boxes.overflows, JSON.stringify(wide.boxes));
  const narrow = await launcherBoxesAt(browser, origin, 390, routes);
  const rows   = narrow.boxes.cards;
  report.check('app: on a phone-wide window the launcher shows its runs as a list of rows, one under the other, each with a small thumbnail in the 3:4 of the whole Alto screen beside its title, with no sideways scrolling',
        rows.length === 5 && rows.every((row, index) => row.card.left === rows[0].card.left && (index === 0 || row.card.top >= rows[index - 1].card.bottom))
        && thumbnailsBesideTheirTitles(rows) && sameSize(rows.map(row => row.thumbnail)) && threeByFour(rows[0].thumbnail) && rows[0].thumbnail.width <= SMALL_THUMBNAIL_PIXELS && !narrow.boxes.overflows, JSON.stringify(narrow.boxes));
  report.check('app: no page errors', wide.errors.length === 0 && narrow.errors.length === 0, JSON.stringify(wide.errors.concat(narrow.errors)));
}

async function testLauncherShowsTheCredits(report, browser, origin) {
  const { context, page, log } = await openLauncherWithRuns(browser, origin, { 'games.json': { name: 'Games', featured: true, drive0: null } });
  await page.click('#openCredits');
  const shown = await page.evaluate(() => ({
    introduction: document.getElementById('creditsIntroduction').textContent,
    credits:      Array.from(document.querySelectorAll('#creditsList > li')).map(credit => {
      const link = credit.querySelector('a');
      return { name: link.textContent, href: link.getAttribute('href'), target: link.target, rel: link.rel, contribution: credit.querySelector('.contribution').textContent };
    }),
    inView: document.getElementById('credits').getBoundingClientRect().top < innerHeight,
    path:   location.pathname + location.hash
  }));
  const bitsavers = shown.credits.find(credit => credit.href === 'http://www.bitsavers.org/bits/Xerox/Alto/');
  report.check('app: Credits, in the header of the launcher, goes to the credits under the runs, which say where the PROMs and packs are downloaded from',
        shown.introduction.includes('download') && shown.inView && shown.path === '/app/#credits', JSON.stringify(shown));
  report.check('app: each credit names its site, says what it gave and links to it in a tab of its own',
        bitsavers !== undefined && bitsavers.name === 'Bitsavers: PROMs and packs' && bitsavers.contribution.includes('PROM dumps')
        && shown.credits.every(credit => credit.name !== '' && credit.contribution !== '' && /^https?:/.test(credit.href) && credit.target === '_blank' && credit.rel === 'noopener'), JSON.stringify(shown.credits));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testLauncherShowsTheCreditsOnAPhone(report, browser, origin) {
  const { context, page, log } = await openLauncherWithRuns(browser, origin, { 'games.json': { name: 'Games', featured: true, drive0: null } });
  await page.setViewportSize({ width: 375, height: 667 });
  const shown = await page.evaluate(() => ({ credits: document.querySelectorAll('#creditsList > li').length, overflows: document.documentElement.scrollWidth > innerWidth, linkHeights: Array.from(document.querySelectorAll('.masthead .button')).map(link => link.offsetHeight) }));
  report.check('app: on a phone-wide window the credits and the links of the header, each on one line, fit with no sideways scrolling', shown.credits > 0 && !shown.overflows && shown.linkHeights.every(height => height === TAP_TARGET_PIXELS), JSON.stringify(shown));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testLauncherLinksToOpenRun(report, browser, origin) {
  const context = await browser.newContext();
  const page    = await context.newPage();
  const log     = watch(page);
  await page.goto(origin + '/app/');
  const link = await page.evaluate(() => { const openRun = document.getElementById('openRun'); return openRun === null ? null : { href: openRun.getAttribute('href'), text: openRun.textContent }; });
  report.check('app: the launcher links to alto.html with no run, as Open run…, to open a run from the computer', link !== null && link.href === 'alto.html' && link.text === 'Open run…', JSON.stringify(link));
  if (link !== null) {
    await page.click('#openRun');
    await page.waitForFunction(() => window.interimReady === true, null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  }
  const opened = await page.evaluate(() => ({ path: location.pathname + location.search, openRun: document.getElementById('altoOpenRun') !== null && !document.getElementById('altoOpenRun').disabled }));
  report.check('app: the link opens alto.html with no run, its Open run… ready', opened.path === '/app/alto.html' && opened.openRun, JSON.stringify(opened));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const ICON_LINKS = [
  { rel: 'icon', sizes: '16x16 32x32 48x48', href: 'favicon.ico' },
  { rel: 'icon', sizes: '16x16', href: 'icons/favicon-16.png' },
  { rel: 'icon', sizes: '32x32', href: 'icons/favicon-32.png' },
  { rel: 'icon', sizes: '48x48', href: 'icons/favicon-48.png' },
  { rel: 'icon', sizes: '192x192', href: 'icons/icon-192.png' },
  { rel: 'icon', sizes: '512x512', href: 'icons/icon-512.png' },
  { rel: 'apple-touch-icon', sizes: '180x180', href: 'icons/apple-touch-icon.png' }
];

const SITE_PAGES = ['/app/', '/app/alto.html', '/app/room.html'];

function iconSizes(bytes) {
  if (bytes.length >= 24 && bytes.readUInt32BE(0) === 0x89504e47) {
    return bytes.readUInt32BE(16) + 'x' + bytes.readUInt32BE(20);
  }
  if (bytes.length >= 6 && bytes.readUInt16LE(0) === 0 && bytes.readUInt16LE(2) === 1) {
    return Array.from({ length: bytes.readUInt16LE(4) }, (_, index) => (bytes[6 + 16 * index] || 256) + 'x' + (bytes[7 + 16 * index] || 256)).join(' ');
  }
  return 'not an icon';
}

async function iconLinksOf(page) {
  return page.evaluate(() => Array.from(document.querySelectorAll('link[rel~="icon"], link[rel="apple-touch-icon"]'))
    .map(link => ({ rel: link.rel, sizes: link.getAttribute('sizes'), href: link.getAttribute('href') })));
}

async function servedIcon(context, url) {
  if (!url.startsWith('http')) {
    return { url, status: 'not served', sizes: 'not an icon' };
  }
  const response = await context.request.get(url);
  return { url, status: response.status(), sizes: iconSizes(await response.body()) };
}

async function testEveryPageLinksTheInterimIcons(report, browser, origin) {
  const context = await browser.newContext();
  for (const sitePage of SITE_PAGES) {
    const page = await context.newPage();
    await page.route(...WITHOUT_PROMS);
    await page.goto(origin + sitePage);
    const links  = await iconLinksOf(page);
    const served = await Promise.all(links.map(link => servedIcon(context, new URL(link.href, origin + sitePage).href)));
    const wrong  = served.filter((icon, index) => icon.status !== 200 || icon.sizes !== links[index].sizes);
    report.check('app: ' + sitePage + ' links the Interim icons: favicon.ico with 16, 32 and 48 pixels, PNGs of 16, 32, 48, 192 and 512 pixels, and the 180 pixel apple-touch-icon',
          JSON.stringify(links) === JSON.stringify(ICON_LINKS), JSON.stringify(links));
    report.check('app: ' + sitePage + ' is served each icon it links, an image of the sizes its link says',
          links.length > 0 && wrong.length === 0, JSON.stringify(wrong));
    await page.close();
  }
  await context.close();
}

const DESKTOP_CORNER = { x: 0, y: 792, width: 8, height: 8 };

const DEVICE_PIXEL_RATIOS = [1, 1.25, 2];

async function desktopCornerPixels(page, deviceScaleFactor) {
  const bytes = await page.screenshot({ clip: DESKTOP_CORNER });
  return page.evaluate(async ([base64, ratio]) => {
    const bitmap = await createImageBitmap(await (await fetch('data:image/png;base64,' + base64)).blob());
    const canvas = new OffscreenCanvas(bitmap.width, bitmap.height);
    canvas.getContext('2d').drawImage(bitmap, 0, 0);
    const data  = canvas.getContext('2d').getImageData(0, 0, bitmap.width, bitmap.height).data;
    const first = data[0];
    const wrong = [];
    for (let y = 0; y < bitmap.height; y++) {
      for (let x = 0; x < bitmap.width; x++) {
        const at       = 4 * (y * bitmap.width + x);
        const checker  = (Math.floor(x / ratio) + Math.floor(y / ratio)) % 2;
        const expected = Number.isInteger(ratio) ? [checker === 0 ? first : 255 - first] : [0, 255];
        if (!expected.includes(data[at]) || data[at + 1] !== data[at] || data[at + 2] !== data[at]) {
          wrong.push(x + ',' + y + '=' + Array.from(data.subarray(at, at + 3)).join('/'));
        }
      }
    }
    return { size: bitmap.width + 'x' + bitmap.height, wrong: wrong.slice(0, 4) };
  }, [bytes.toString('base64'), deviceScaleFactor]);
}

async function testLauncherShowsTheSmalltalkDesktopDither(report, browser, origin) {
  for (const deviceScaleFactor of DEVICE_PIXEL_RATIOS) {
    const context = await browser.newContext({ viewport: { width: 1280, height: 800 }, deviceScaleFactor });
    const page    = await context.newPage();
    await page.route(...WITHOUT_PROMS);
    await page.goto(origin + '/app/');
    const pixels = await desktopCornerPixels(page, deviceScaleFactor);
    report.check('app: /app/ at ' + deviceScaleFactor + 'x shows the Smalltalk desktop around its panels, crisp black and white checks of one CSS pixel',
          pixels.wrong.length === 0, JSON.stringify(pixels));
    await context.close();
  }
}

async function notBlackPixels(page, clip) {
  const bytes = await page.screenshot({ clip });
  return page.evaluate(async base64 => {
    const bitmap = await createImageBitmap(await (await fetch('data:image/png;base64,' + base64)).blob());
    const canvas = new OffscreenCanvas(bitmap.width, bitmap.height);
    canvas.getContext('2d').drawImage(bitmap, 0, 0);
    const data  = canvas.getContext('2d').getImageData(0, 0, bitmap.width, bitmap.height).data;
    const wrong = [];
    for (let at = 0; at < data.length; at += 4) {
      if (data[at] !== 0 || data[at + 1] !== 0 || data[at + 2] !== 0) {
        wrong.push((at / 4) % bitmap.width + ',' + Math.floor(at / 4 / bitmap.width) + '=' + Array.from(data.subarray(at, at + 3)).join('/'));
      }
    }
    return { size: bitmap.width + 'x' + bitmap.height, wrong: wrong.slice(0, 4) };
  }, bytes.toString('base64'));
}

async function testAppShowsPlainBlackAroundTheAltoScreen(report, browser, origin) {
  for (const deviceScaleFactor of DEVICE_PIXEL_RATIOS) {
    const context = await browser.newContext({ viewport: { width: 1280, height: 800 }, deviceScaleFactor });
    const page    = await context.newPage();
    await page.route(...WITHOUT_PROMS);
    await page.goto(origin + '/app/alto.html');
    const screen  = await page.locator('#altoScreen').boundingBox();
    const leftOf  = await notBlackPixels(page, { x: screen.x - 16, y: screen.y + 16, width: 8, height: 8 });
    const corner  = await notBlackPixels(page, DESKTOP_CORNER);
    report.check('app: /app/alto.html at ' + deviceScaleFactor + 'x shows plain black around the Alto screen, not the Smalltalk desktop',
          leftOf.wrong.length === 0 && corner.wrong.length === 0, JSON.stringify({ leftOf, corner }));
    await context.close();
  }
}

async function testEveryPageSmoothsItsImagesOnTheDesktop(report, browser, origin) {
  const context = await browser.newContext();
  for (const sitePage of SITE_PAGES) {
    const page = await context.newPage();
    await page.route(...WITHOUT_PROMS);
    await page.goto(origin + sitePage);
    const rendering = await page.evaluate(() => getComputedStyle(document.body).imageRendering);
    report.check('app: ' + sitePage + ' keeps the pixelated rendering of the desktop off the images of its body', rendering === 'auto', rendering);
    await page.close();
  }
  await context.close();
}

async function textsOnTheDesktop(page) {
  return page.evaluate(() => {
    const opaque = element => !/^(transparent|rgba\(.*, 0\))$/.test(getComputedStyle(element).backgroundColor);
    const texts  = Array.from(document.body.querySelectorAll('*')).filter(element =>
      element.getClientRects().length > 0 && Array.from(element.childNodes).some(node => node.nodeType === Node.TEXT_NODE && node.textContent.trim() !== ''));
    return texts.filter(element => {
      let backing = element;
      while (backing !== document.body && !opaque(backing)) {
        backing = backing.parentElement;
      }
      return backing === document.body;
    }).map(element => (element.id || element.className || element.tagName) + ': ' + element.textContent.trim().slice(0, 30));
  });
}

const PAGES_WITH_EVERY_TEXT = [
  { name: 'the launcher', sitePage: '/app/', routes: [WITHOUT_PROMS] },
  { name: 'the launcher that cannot fetch the runs', sitePage: '/app/', routes: [WITHOUT_PROMS, ['**/runs/index.json', notFound]] },
  { name: 'the app showing a run and its speed', sitePage: '/app/alto.html?run=runs/described.json', routes: [WITHOUT_PROMS, ['**/runs/described.json', servedRun({ name: 'Described', description: 'What this run is', help: 'Type ? at the Executive.', drive0: null })]] }
];

async function testEveryPageKeepsItsTextsOffTheDesktop(report, browser, origin) {
  const context = await browser.newContext();
  for (const { name, sitePage, routes } of PAGES_WITH_EVERY_TEXT) {
    const page = await context.newPage();
    for (const route of routes) {
      await page.route(...route);
    }
    await page.goto(origin + sitePage);
    await page.waitForLoadState('networkidle');
    await page.evaluate(() => window.Module && Module.onAltoSpeed && Module.onAltoSpeed(0, '1.00x real time', false));
    const bare = await textsOnTheDesktop(page);
    report.check('app: ' + name + ' sets every text on a solid background, never on the desktop dither',
          bare.length === 0, JSON.stringify(bare));
    await page.close();
  }
  await context.close();
}

async function testAppLinksToTheLauncher(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], '', [WITHOUT_PROMS]);
  const link = await page.evaluate(() => { const runs = document.getElementById('altoRuns'); return runs === null ? null : { href: runs.getAttribute('href'), text: runs.textContent }; });
  report.check('app: links to the launcher of runs, the root page of the site', link !== null && link.href === './' && link.text === 'Runs…', JSON.stringify(link));
  if (link !== null) {
    await page.click('#altoRuns');
    await page.waitForLoadState();
  }
  report.check('app: the link opens the launcher', await page.title() === 'Interim runs', JSON.stringify(await page.title()));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function openARunFromMyComputer(page, file) {
  await page.evaluate(() => document.exitPointerLock());
  const [chooser] = await Promise.all([page.waitForEvent('filechooser', { timeout: STATUS_TIMEOUT_MILLIS }), page.click('#altoOpenRun')]);
  await chooser.setFiles(file);
  return chooser;
}

async function testAppSaysWhatIsWrongWithARunFromTheUsersComputer(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], '', [WITHOUT_PROMS]);
  await statusOnceSettled(page);
  const file    = path.join(fs.mkdtempSync(path.join(os.tmpdir(), 'interim-run-')), 'two-k.json');
  fs.writeFileSync(file, JSON.stringify({ name: 'Two K', controlRAM: '2K', drive0: 'contralto2/Disks/xmsmall.dsk', drive1: null }));
  const chooser = await openARunFromMyComputer(page, file);
  report.check('app: Open run… opens a file chooser for one .json', !chooser.isMultiple() && await chooser.element().getAttribute('accept') === '.json', await chooser.element().getAttribute('accept'));
  await page.waitForFunction(() => document.getElementById('altoStatus').textContent.includes('two-k.json'), null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const status = await page.textContent('#altoStatus');
  report.check('app: says what is wrong with a run opened from the computer', status === 'Not started: the run two-k.json says controlRAM "2K": it is "1K" or "3K"', JSON.stringify(status));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppSaysWhatIsWrongWithTheHostAddressOfARun(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], '', [WITHOUT_PROMS]);
  await statusOnceSettled(page);
  const file = path.join(fs.mkdtempSync(path.join(os.tmpdir(), 'interim-run-')), 'broadcast.json');
  fs.writeFileSync(file, JSON.stringify({ name: 'Broadcast', hostAddress: '0', drive0: null }));
  await openARunFromMyComputer(page, file);
  await page.waitForFunction(() => document.getElementById('altoStatus').textContent.includes('broadcast.json'), null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const status = await page.textContent('#altoStatus');
  report.check('app: refuses a hostAddress the Ethernet keeps for broadcast, as RunJSON does, saying it is an octal address from 1 to 375',
        status === 'Not started: the run broadcast.json says hostAddress "0": it is the Alto\'s Ethernet host address in octal, "1" to "375"', JSON.stringify(status));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function pageColor() {
  return getComputedStyle(document.documentElement).backgroundColor;
}

async function pageColorAroundTheAltoOf(page, run) {
  const file = path.join(fs.mkdtempSync(path.join(os.tmpdir(), 'interim-run-')), run.name + '.json');
  fs.writeFileSync(file, JSON.stringify(run));
  await openARunFromMyComputer(page, file);
  await page.waitForFunction(name => document.getElementById('altoRunTitle').textContent === name, run.name, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  return page.evaluate(pageColor);
}

async function testAppShowsTheBackgroundColorOfARun(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], '', [WITHOUT_PROMS]);
  await statusOnceSettled(page);
  const green = await pageColorAroundTheAltoOf(page, { name: 'green', backgroundColor: '#24483e', drive0: null });
  report.check('app: shows the backgroundColor of a run around its Alto', green === 'rgb(36, 72, 62)', JSON.stringify(green));
  const plain = await pageColorAroundTheAltoOf(page, { name: 'plain', drive0: null });
  report.check('app: shows black around the Alto of a run with no backgroundColor, also after one that has it', plain === 'rgb(0, 0, 0)', JSON.stringify(plain));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const BACKGROUND_PATH = 'restricted/backgrounds/parc.png';

function pageImage() {
  const style  = getComputedStyle(document.getElementById('altoBackground'));
  const screen = document.getElementById('altoScreen').getBoundingClientRect();
  const credit = document.getElementById('altoBackgroundCredit');
  return {
    image: style.backgroundImage.replace(/^url\("(.*)"\)$/, '$1').replace(new URL('.', location.href).href, ''),
    size: style.backgroundSize,
    repeat: style.backgroundRepeat,
    credit: credit.checkVisibility() ? credit.textContent : null,
    behind: document.elementFromPoint(screen.left + 5, screen.top + 5).id === 'altoScreen'
  };
}

async function pageImageAroundTheAltoOf(page, run) {
  await pageColorAroundTheAltoOf(page, run);
  return page.evaluate(pageImage);
}

async function testAppShowsTheBackgroundImageOfARun(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], '', [WITHOUT_PROMS]);
  await page.route('**/' + BACKGROUND_PATH, route => route.fulfill({ contentType: 'image/png', body: fs.readFileSync(path.join(buildDir, 'app', 'splash.png')) }));
  await statusOnceSettled(page);
  const filled = await pageImageAroundTheAltoOf(page, { name: 'filled', backgroundImage: BACKGROUND_PATH, backgroundCredit: 'PARC, 2006 <b>', drive0: null });
  report.check('app: fills the page behind the Alto of a run with its backgroundImage, and says its backgroundCredit',
        JSON.stringify(filled) === JSON.stringify({ image: BACKGROUND_PATH, size: 'cover', repeat: 'no-repeat', credit: 'PARC, 2006 <b>', behind: true }), JSON.stringify(filled));
  const fitted = await pageImageAroundTheAltoOf(page, { name: 'fitted', backgroundImage: BACKGROUND_PATH, backgroundFit: 'fit', drive0: null });
  report.check('app: shows a backgroundImage whole when its backgroundFit is fit',
        fitted.image === BACKGROUND_PATH && fitted.size === 'contain' && fitted.repeat === 'no-repeat', JSON.stringify(fitted));
  const tiled = await pageImageAroundTheAltoOf(page, { name: 'tiled', backgroundImage: BACKGROUND_PATH, backgroundFit: 'tile', drive0: null });
  report.check('app: repeats a backgroundImage at its own size when its backgroundFit is tile',
        tiled.image === BACKGROUND_PATH && tiled.size === 'auto' && tiled.repeat === 'repeat', JSON.stringify(tiled));
  const plain = await pageImageAroundTheAltoOf(page, { name: 'plain', drive0: null });
  report.check('app: shows no image nor credit for a run with no backgroundImage, also after one that has it',
        plain.image === 'none' && plain.credit === null, JSON.stringify(plain));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function panelBorders() {
  return Array.from(new Set(Array.from(document.querySelectorAll('aside .panel, #altoActivity')).filter(panel => panel.checkVisibility()).map(panel => getComputedStyle(panel).borderWidth + ' ' + getComputedStyle(panel).borderColor)));
}

function screenCorners() {
  return Array.from(new Set(Array.from(document.querySelectorAll('canvas')).map(canvas => getComputedStyle(canvas).borderRadius)));
}

async function testAppSetsThePanelsApartFromABackgroundImage(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], '', [WITHOUT_PROMS]);
  await page.route('**/' + BACKGROUND_PATH, route => route.fulfill({ contentType: 'image/png', body: fs.readFileSync(path.join(buildDir, 'app', 'splash.png')) }));
  await statusOnceSettled(page);
  const corners = await page.evaluate(screenCorners);
  report.check('app: shows the screen of the Alto with square corners', JSON.stringify(corners) === JSON.stringify(['0px']), JSON.stringify(corners));
  await pageColorAroundTheAltoOf(page, { name: 'photo', backgroundImage: BACKGROUND_PATH, drive0: null });
  const onImage = await page.evaluate(panelBorders);
  report.check('app: gives every panel a black border over a backgroundImage, as thick as the blue one of the screen in focus', JSON.stringify(onImage) === JSON.stringify(['2px rgb(0, 0, 0)']), JSON.stringify(onImage));
  await pageColorAroundTheAltoOf(page, { name: 'plain', drive0: null });
  const onPlain = await page.evaluate(panelBorders);
  report.check('app: gives every panel its thin border with no backgroundImage, also after a run that has it', JSON.stringify(onPlain) === JSON.stringify(['1px rgb(46, 51, 59)']), JSON.stringify(onPlain));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppRefusesARunOnTheUDPCable(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], '', [WITHOUT_PROMS]);
  await statusOnceSettled(page);
  const folder = fs.mkdtempSync(path.join(os.tmpdir(), 'interim-run-'));
  const cabled = path.join(folder, 'cabled.json');
  const tcp    = path.join(folder, 'tcp.json');
  fs.writeFileSync(cabled, JSON.stringify({ name: 'Cabled', ethernet: 'udp', drive0: null }));
  fs.writeFileSync(tcp, JSON.stringify({ name: 'TCP', ethernet: 'tcp', drive0: null }));
  await openARunFromMyComputer(page, cabled);
  await page.waitForFunction(() => document.getElementById('altoStatus').textContent.includes('cabled.json'), null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const cabledStatus = await page.textContent('#altoStatus');
  await openARunFromMyComputer(page, tcp);
  await page.waitForFunction(() => document.getElementById('altoStatus').textContent.includes('tcp.json'), null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const tcpStatus = await page.textContent('#altoStatus');
  report.check('app: refuses a run whose Alto is plugged into the UDP cable, saying a browser has no UDP',
        cabledStatus === 'Not started: the run cabled.json says ethernet "udp": a browser has no UDP, so the web cannot plug its Alto into the UDP cable', JSON.stringify(cabledStatus));
  report.check('app: refuses an ethernet RunJSON refuses, with its words',
        tcpStatus === 'Not started: the run tcp.json says ethernet "tcp": it is "none" or "udp"', JSON.stringify(tcpStatus));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function runStarted(page, run) {
  const file = path.join(fs.mkdtempSync(path.join(os.tmpdir(), 'interim-run-')), 'started.json');
  fs.writeFileSync(file, JSON.stringify(run));
  await page.evaluate(() => { window.startedRun = undefined; });
  await openARunFromMyComputer(page, file);
  await page.waitForFunction(() => window.startedRun !== undefined, null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  return page.evaluate(() => window.startedRun === undefined ? null : window.startedRun);
}

async function testAppStartsTheAltoWithItsWholeRun(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], '', [['**/ROM/AltoII/*', servedAsAPROM], ['**/ROM/ACSOURCE.OLD', servedAsAPROM]]);
  await statusOnceSettled(page);
  await page.evaluate(() => {
    const startAlto = Module.startAlto;
    Module.startAlto = function(...started) {
      window.startedRun = started.slice(1);
      return startAlto(...started);
    };
  });
  const server  = { name: 'FTP server', controlRAM: '3K', hostAddress: '123', printer: 'dover', drive0: null, trident0: 'blank T-80' };
  const started = await runStarted(page, server);
  report.check('app: starts the Alto with its whole run, the file and the text RunJSON reads, and no pack in its drives', JSON.stringify(started) === JSON.stringify(['started.json', JSON.stringify(server), '', '']), JSON.stringify(started));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppOpensARunFromTheUsersComputer(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: opens a run from the user\'s computer and boots it (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin);
  await page.waitForFunction(cycles => Module.altoCycles() > cycles, RESET_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS }).catch(() => null);
  const before = await page.evaluate(() => Module.altoCycles());
  await openARunFromMyComputer(page, path.join(buildDir, 'app', 'runs', 'games.json'));
  await page.waitForFunction(() => document.getElementById('altoStatus').textContent.includes('a run from your computer'), null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const opened = await page.evaluate(() => ({ status: document.getElementById('altoStatus').textContent, run: document.getElementById('altoRun').textContent, cycles: Module.altoCycles() }));
  report.check('app: Open run… boots the run chosen on the computer, its packs from the server, and says the URL cannot hold it',
        opened.status === 'Running. Drive 0: contralto2/Disks/games.dsk. Drive 1: none. The URL cannot hold a run from your computer.' && opened.run === 'Games (games), Alto II XM, 1K control RAM' && opened.cycles < before, JSON.stringify({ before, opened }));
  const url = await urlParameters(page);
  report.check('app: the URL keeps the run it had', url.parameters === 'run=runs/xmsmall.json', JSON.stringify(url));
  const executive = await runsPastTheExecutive(page);
  report.check('app: runs the run opened from the computer past cycle ' + EXECUTIVE_CYCLE + ' with no halt', executive, executive);
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppRunsSmalltalk80OfTheRun(report, browser, origin, smalltalk80) {
  const pack = path.join(RESOURCES, 'restricted', 'disks', 'diablo', 'good', smalltalk80.pack);
  if (!resourcesPresent() || !fs.existsSync(pack)) {
    report.log('SKIP app: the run ' + smalltalk80.file + ', with the 3K control RAM, runs Smalltalk-80 (no PROMs or no ' + pack + ')');
    return;
  }
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/' + smalltalk80.file);
  const loaded = await loadSmalltalk80(page, smalltalk80.command, smalltalk80.cycle);
  await page.locator('#altoScreen').screenshot({ path: path.join(buildDir, smalltalk80.screenshot || smalltalk80.file.replace('.json', '-screen.png')) });
  report.check('app: the run ' + smalltalk80.file + ', with the 3K control RAM, runs Smalltalk-80 at cycle ' + smalltalk80.cycle + ' with "' + smalltalk80.command + '" typed at the Executive: its screen ends in black from row ' + BELOW_SMALLTALK_80.top + ', with no halt',
        loaded.smalltalk80 && loaded.halt === null, JSON.stringify(loaded));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function runningAudioContexts(page) {
  return page.evaluate(() => window.interimAudioContexts.filter(context => context.state !== 'closed').length);
}

async function testAppResetsTheAltoWhenADriveChanges(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: choosing a pack in a drive resets the Alto with it (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin, [recordAudioContexts]);
  await page.waitForFunction(cycles => Module.altoCycles() > cycles, RESET_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS }).catch(() => null);
  const before    = await page.evaluate(() => Module.altoCycles());
  const dp1Before = await page.textContent('#dp1Place');
  await chooseFromMyComputer(page, 1, GAMES);
  await page.waitForFunction(() => document.getElementById('altoStatus').textContent.includes('Drive 1: games.dsk'), null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const status = await page.textContent('#altoStatus');
  const after  = await page.evaluate(() => Module.altoCycles());
  report.check('app: choosing games.dsk from the computer in drive 1 resets the Alto with xmsmall.dsk in drive 0 and games.dsk in drive 1: it runs again from cycle 0', status === 'Running. Drive 0: contralto2/Disks/xmsmall.dsk. Drive 1: games.dsk (from your computer). The URL cannot hold a pack from your computer.' && before > RESET_CYCLE && after < before, JSON.stringify({ status, before, after }));
  await chooseFromMyComputer(page, 0, GAMES);
  const executive = await page.waitForFunction(cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined, EXECUTIVE_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS }).then(() => true, () => false);
  const reset     = await page.evaluate(() => ({ status: document.getElementById('altoStatus').textContent, halt: window.interimHalt === undefined ? null : window.interimHalt }));
  report.check('app: choosing games.dsk in drive 0 too resets the Alto again and runs games.dsk past cycle ' + EXECUTIVE_CYCLE + ' with no halt', executive && reset.status === 'Running. Drive 0: games.dsk (from your computer). Drive 1: games.dsk (from your computer). The URL cannot hold a pack from your computer.' && reset.halt === null, JSON.stringify(reset));
  await page.locator('#altoScreen').screenshot({ path: path.join(buildDir, 'games-screen.png') });
  const running = await runningAudioContexts(page);
  report.check('app: after two resets only one Alto runs: one AudioContext left open, the others closed', running === 1, running);
  const panel = await page.evaluate(() => ({ state: document.getElementById('activityState').textContent, dp1: document.getElementById('dp1Place').textContent }));
  report.check('app: after the resets the activity panel shows the new Alto running, with a pack in DP1, which had none before', dp1Before === 'no pack' && panel.state === 'Running' && panel.dp1 !== 'no pack', JSON.stringify({ dp1Before, panel }));
  const screen = { top: 0, bottom: 808 };
  const quiet  = await blackPoints(page, screen);
  await page.click('#altoScreen');
  await typeShifted(page, 'Slash');
  await page.waitForTimeout(ANSWER_MILLIS);
  const answered = await blackPoints(page, screen);
  report.check('app: after the resets the new Alto takes the keys: the Executive of games.dsk answers a ? typed on the canvas', answered !== quiet, JSON.stringify({ quiet, answered }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppBootsAPackFromTheUsersComputer(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: boots a pack from the user\'s computer (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/xmsmall.json');
  await statusOnceSettled(page);
  const [chooser] = await Promise.all([page.waitForEvent('filechooser', { timeout: STATUS_TIMEOUT_MILLIS }), page.click('#altoChoose0')]);
  report.check('app: From my computer… opens a file chooser for one .dsk', !chooser.isMultiple() && await chooser.element().getAttribute('accept') === '.dsk', await chooser.element().getAttribute('accept'));
  await chooser.setFiles(GAMES);
  await page.waitForFunction(() => document.getElementById('altoStatus').textContent.includes('from your computer'), null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const status = await page.textContent('#altoStatus');
  report.check('app: boots the pack chosen from the computer and says the URL cannot hold it', status === 'Running. Drive 0: games.dsk (from your computer). Drive 1: none. The URL cannot hold a pack from your computer.', JSON.stringify(status));
  const shown = (await drives(page))[0].pack;
  report.check('app: drive 0 shows the pack chosen from the computer', shown === 'games.dsk (from your computer)', JSON.stringify(shown));
  const url = await urlParameters(page);
  report.check('app: the URL keeps its run', url.parameters === 'run=runs/xmsmall.json', JSON.stringify(url));
  const executive = await page.waitForFunction(cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined, EXECUTIVE_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS }).then(() => true, () => false);
  const halt      = await page.evaluate(() => window.interimHalt);
  report.check('app: runs the pack from the computer past cycle ' + EXECUTIVE_CYCLE + ' with no halt', executive && halt === undefined, JSON.stringify(halt));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppSaysItCannotFetchThePack(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: says it cannot fetch a pack that is not on the server (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/nope.json', [['**/runs/nope.json', servedRun(runWith('contralto2/Disks/nope.dsk', null))]]);
  const status = await statusOnceSettled(page);
  report.check('app: says it cannot fetch the pack of the run from its folder under restricted/ when it is not there', status.startsWith('Not started: cannot fetch the pack nope.dsk from restricted/contralto2/Disks/ ('), JSON.stringify(status));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function servedGzip(bytes) {
  return route => route.fulfill({ status: 200, contentType: 'application/gzip', body: zlib.gzipSync(bytes) });
}

const TRIDENT_RUN = { name: 'Trident run', controlRAM: '1K', drive0: 'contralto2/Disks/xmsmall.dsk', drive1: null, trident0: 'blank T-80', trident1: 'disks/trident/test.dsk80', trident2: null };

async function packFilesInTheWasm(page) {
  return page.evaluate(() => {
    const filesIn = folder => Module.FS.readdir(folder).filter(name => !['.', '..', 'dev', 'proc', 'proms'].includes(name)).flatMap(name => {
      const file = folder + name;
      return Module.FS.isDir(Module.FS.stat(file).mode) ? filesIn(file + '/') : [file];
    });
    return filesIn('/');
  });
}

async function testAppConnectsATridentBoardForARunWithTridentDrives(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: connects a Trident board for a run that names Trident drives (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const routes = [['**/runs/trident.json', servedRun(TRIDENT_RUN)], ['**/restricted/disks/trident/test.dsk80.gz', servedGzip(Buffer.alloc(T80_IMAGE_BYTES))]];
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/trident.json', routes);
  const status = await statusOnceSettled(page);
  const packs  = log.requests.filter(request => request.includes('/disks/trident/'));
  report.check('app: a run that names Trident drives fetches the gzip-compressed image of each Trident pack it names, test.dsk80.gz from restricted/disks/trident/, makes a blank T-80 for "blank T-80", and says which pack each Trident drive holds',
        status === 'Running. Drive 0: contralto2/Disks/xmsmall.dsk. Drive 1: none. Trident 0: blank T-80. Trident 1: disks/trident/test.dsk80.' && JSON.stringify(packs) === '["/app/restricted/disks/trident/test.dsk80.gz"]', JSON.stringify({ status, packs }));
  const kept = await packFilesInTheWasm(page);
  report.check('app: once the Alto has its packs, Diablo and Trident, their files leave the memory of the wasm', kept.length === 0, JSON.stringify(kept));
  const executive = await page.waitForFunction(cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined, EXECUTIVE_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS }).then(() => true, () => false);
  const halt      = await page.evaluate(() => window.interimHalt);
  report.check('app: with a Trident board, runs xmsmall.dsk past cycle ' + EXECUTIVE_CYCLE + ', the Alto Executive, with no halt', executive && halt === undefined, JSON.stringify(halt));
  const tridentTasks = await page.evaluate(() => ['TRIDENT OUT', 'TRIDENT IN'].map(task => {
    const name = document.querySelector('#activityTasks [data-task="' + task + '"] .name');
    return name === null ? null : name.textContent + ': ' + name.title;
  }));
  report.check('app: with a Trident board, the activity panel shows the Trident tasks by name, in the disk group', JSON.stringify(tridentTasks) === JSON.stringify(['TRIDENT OUT: Trident output task (disk)', 'TRIDENT IN: Trident input task (disk)']), JSON.stringify(tridentTasks));
  const tridentDrives = await page.evaluate(() => Array.from(document.querySelectorAll('#activityTridents .row')).map(row => row.textContent));
  report.check('app: with a Trident board, the activity panel shows a row for each Trident drive that holds a pack, Trident 0 and Trident 1, with read and write lights', JSON.stringify(tridentDrives) === JSON.stringify(['Trident 0readwrite', 'Trident 1readwrite']), JSON.stringify(tridentDrives));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppReadsWhichTridentPacksOfARunAreBlank(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], '', [WITHOUT_PROMS]);
  const run     = { drive0: null, trident0: 'blank T-80', trident1: 'disks/trident/test.dsk80', trident2: 'blank T-300' };
  const named   = await page.evaluate(text => Module.readRun('runs/trident.json', text).tridents.slice(0, 4), JSON.stringify(run));
  const written = [{ name: 'blank T-80', blank: true }, { name: 'disks/trident/test.dsk80', blank: false }, { name: 'blank T-300', blank: true }, { name: '', blank: false }];
  report.check('app: a run says which of its Trident packs are blank, made in memory, as BlankTridentPack names them, and which are images to fetch', JSON.stringify(named) === JSON.stringify(written), JSON.stringify(named));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppSaysItCannotFetchATridentPack(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: says it cannot fetch a Trident pack that is not on the server (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/trident.json', [['**/runs/trident.json', servedRun(TRIDENT_RUN)], ['**/restricted/disks/trident/test.dsk80.gz', notFound]]);
  const status = await statusOnceSettled(page);
  report.check('app: says it cannot fetch the compressed image of a Trident pack from its folder under restricted/ when it is not there', status.startsWith('Not started: cannot fetch the pack test.dsk80.gz from restricted/disks/trident/ ('), JSON.stringify(status));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function spruceResourcesPresent() {
  return promFiles().every(file => fs.existsSync(file)) && fs.existsSync(SPRUCE_SERVER) && fs.existsSync(SPRUCE_SERVER_T300);
}

async function testAppRunsSpruceWithItsTridentPack(report, browser, origin) {
  if (!spruceResourcesPresent()) {
    report.log('SKIP app: runs Spruce with spruce-server.dsk300 in Trident drive 0 (no PROMs, spruce-server.dsk or spruce-server.dsk300 in ' + RESOURCES + '/restricted)');
    return;
  }
  const routes = [['**/restricted/disks/trident/spruce-server.dsk300.gz', servedGzip(fs.readFileSync(SPRUCE_SERVER_T300))]];
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/spruce-server-trident.json', routes);
  await page.waitForFunction(() => !document.getElementById('altoStatus').textContent.startsWith('Fetching'), null, { timeout: SPRUCE_TIMEOUT_MILLIS }).catch(() => null);
  const status = await page.textContent('#altoStatus');
  report.check('app: the spruce-server-trident run fetches spruce-server.dsk300.gz and runs spruce-server.dsk with spruce-server.dsk300 in Trident drive 0',
        status === 'Running. Drive 0: disks/diablo/good/spruce-server.dsk. Drive 1: none. Trident 0: disks/trident/spruce-server.dsk300.', JSON.stringify(status));
  await page.waitForFunction(cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined, SPRUCE_TYPED_CYCLE, { timeout: SPRUCE_TIMEOUT_MILLIS }).catch(() => null);
  await page.evaluate(() => Module.typeOnAlto('spruce\r'));
  const handle = await page.waitForFunction(([banner, points, header, cycles]) => {
    const canvas = document.getElementById('altoScreen');
    const black  = rows => {
      const data = canvas.getContext('2d').getImageData(0, rows.top, canvas.width, rows.bottom - rows.top).data;
      let points = 0;
      for (let i = 0; i < data.length; i += 4) {
        points += data[i] === 0 ? 1 : 0;
      }
      return points;
    };
    const shown = black(banner) === points && black(header) === 0;
    const over  = Module.altoCycles() > cycles || window.interimHalt !== undefined;
    return shown || over ? { banner: shown, cycles: Module.altoCycles(), halt: window.interimHalt === undefined ? null : window.interimHalt, screen: canvas.toDataURL() } : false;
  }, [SPRUCE_BANNER_ROWS, SPRUCE_BANNER_POINTS, EXECUTIVE_HEADER_ROWS, SPRUCE_GONE_CYCLE], { timeout: SPRUCE_TIMEOUT_MILLIS, polling: 'raf' }).catch(() => null);
  const shown = handle === null ? { banner: false, cycles: 0, halt: null, screen: '' } : await handle.jsonValue();
  const png   = path.join(buildDir, 'spruce-server-trident.png');
  fs.writeFileSync(png, Buffer.from(shown.screen.split(',')[1] || '', 'base64'));
  report.log('app: Spruce\'s screen is in ' + png);
  report.check('app: Spruce, typed at the Executive at cycle ' + SPRUCE_TYPED_CYCLE + ', clears the Executive and shows its banner line below >Spruce.RUN, the 212 black points of Spruce Server 11.2 in the screen of the core test, before ' + SPRUCE_GONE_CYCLE + ', with no halt, as the core does with this pack',
        shown.banner && shown.halt === null, JSON.stringify({ cycles: shown.cycles, halt: shown.halt }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function checkBanner(report, page, log) {
  const bannerMessages = () => log.console.filter(line => line.text.includes(BANNER_MARK));
  await waitFor(() => bannerMessages().length > 0, BANNER_WAIT_MILLIS);
  const messages = bannerMessages();
  const lines = log.console.filter(line => line.text.includes('Workspace') || line.text.includes(BANNER_MARK));
  report.check('app: prints the AltoBanner to the console as one message', messages.length === 1 && lines.length === 1, JSON.stringify(lines.map(line => line.text)));
  if (messages.length === 0) {
    return;
  }
  const args = await Promise.all(messages[0].args.map(arg => arg.jsonValue()));
  report.check('app: prints the banner monospace, its spaces kept: "%c" and "' + MONOSPACE + '"', args.length === 2 && args[0].startsWith('%c') && args[1] === MONOSPACE, JSON.stringify(args.slice(1)));
  const shown = await page.evaluate(mark => document.body.innerText.includes(mark), BANNER_MARK);
  report.check('app: keeps the banner off the page, on the console only', !shown, shown);
}

async function drives(page) {
  return page.evaluate(() => [0, 1].map(unit => {
    const pack   = document.getElementById('altoPack' + unit);
    const choose = document.getElementById('altoChoose' + unit);
    const drive  = pack === null ? null : pack.closest('.drive');
    return { label: drive === null ? null : drive.querySelector('.label').textContent, pack: pack === null ? null : pack.textContent, choose: choose === null ? null : choose.textContent };
  }));
}

async function chooseFromMyComputer(page, unit, file) {
  await page.evaluate(() => document.exitPointerLock());
  const [chooser] = await Promise.all([page.waitForEvent('filechooser', { timeout: STATUS_TIMEOUT_MILLIS }), page.click('#altoChoose' + unit)]);
  await chooser.setFiles(file);
}

async function testAppShowsTheDescriptionAndHelpOfTheRun(report, browser, origin) {
  const described = { name: 'Described', description: 'What this run is', help: 'Type ? at the Executive.', drive0: null };
  const plain     = { name: 'Plain', drive0: null };
  const shown     = [];
  for (const [file, run] of [['described.json', described], ['plain.json', plain]]) {
    const { context, page, log } = await openApp(browser, origin, [], '?run=runs/' + file, [WITHOUT_PROMS, ['**/runs/' + file, servedRun(run)]]);
    await statusOnceSettled(page);
    shown.push(await page.evaluate(() => ({ run: document.getElementById('altoRun').textContent, description: document.getElementById('altoDescription') === null ? null : document.getElementById('altoDescription').textContent, help: document.getElementById('altoHelp') === null ? null : document.getElementById('altoHelp').textContent })));
    report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
    await context.close();
  }
  report.check('app: shows the description and the help of the run near its name, and nothing for a run with neither',
        JSON.stringify(shown) === JSON.stringify([{ run: 'Described, Alto II XM, 1K control RAM', description: described.description, help: described.help }, { run: 'Plain, Alto II XM, 1K control RAM', description: '', help: '' }]), JSON.stringify(shown));
}

const ONE_COMMAND  = [{ label: 'Start Smalltalk-76', text: 'resume xmsmall.boot' }];
const TWO_COMMANDS = [{ label: 'Set the date', text: '12/18 1200' }, { label: 'Load the microcode', text: '@a' }];

function shownCommands() {
  const panel  = document.getElementById('altoCommands');
  const select = document.getElementById('altoCommand');
  const button = document.getElementById('altoTypeCommand');
  return {
    shown: !panel.hidden,
    label: document.getElementById('altoCommandLabel').hidden ? null : document.getElementById('altoCommandLabel').textContent,
    choices: select.hidden ? null : Array.from(select.options).map(option => option.textContent),
    button: button.textContent,
    code: Array.from(button.querySelectorAll('code')).map(code => code.textContent),
    disabled: button.disabled
  };
}

async function testAppShowsTheCommandsOfTheRun(report, browser, origin) {
  const shown = [];
  for (const [file, commands] of [['none.json', undefined], ['empty.json', []], ['one.json', ONE_COMMAND], ['two.json', TWO_COMMANDS]]) {
    const run = Object.assign({ name: 'Commands', drive0: null }, commands === undefined ? {} : { commands });
    const { context, page, log } = await openApp(browser, origin, [], '?run=runs/' + file, [WITHOUT_PROMS, ['**/runs/' + file, servedRun(run)]]);
    await statusOnceSettled(page);
    shown.push(await page.evaluate(shownCommands));
    report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
    await context.close();
  }
  const hidden = { shown: false, label: null, choices: null, button: 'Type ', code: [''], disabled: true };
  report.check('app: shows no Commands panel for a run with no commands or an empty list of them',
        JSON.stringify(shown.slice(0, 2)) === JSON.stringify([hidden, hidden]), JSON.stringify(shown.slice(0, 2)));
  report.check('app: shows the one command of a run as its label and a button Type with its text in monospace, disabled while no Alto runs',
        JSON.stringify(shown[2]) === JSON.stringify({ shown: true, label: 'Start Smalltalk-76', choices: null, button: 'Type resume xmsmall.boot', code: ['resume xmsmall.boot'], disabled: true }), JSON.stringify(shown[2]));
  report.check('app: shows the commands of a run with several to choose one from, by label, and a button Type with the text of the first in monospace',
        JSON.stringify(shown[3]) === JSON.stringify({ shown: true, label: null, choices: ['Set the date', 'Load the microcode'], button: 'Type 12/18 1200', code: ['12/18 1200'], disabled: true }), JSON.stringify(shown[3]));
}

async function testAppTypesTheTextOfTheCommandChosen(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/two.json', [WITHOUT_PROMS, ['**/runs/two.json', servedRun({ name: 'Commands', drive0: null, commands: TWO_COMMANDS })]]);
  await statusOnceSettled(page);
  await page.selectOption('#altoCommand', { index: 1 });
  const chosen = await page.evaluate(shownCommands);
  report.check('app: choosing another command shows its text in the button Type',
        chosen.button === 'Type @a' && JSON.stringify(chosen.code) === '["@a"]', JSON.stringify(chosen));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const LONG_COMMANDS = [
  { label: 'Outline text selections', text: "ParagraphEditor understands: 'complementfrom: a to: b [super complementfrom: a to: b. super complementfrom: (a origin+2 rect: a corner+2) to: (b origin+2 rect: b corner+2)]'" },
  { label: 'Copy a file of a long name', text: 'Copy ' + 'Smalltalk76'.repeat(16) + '.st _ old.st' }
];
const LONG_COMMANDS_RUN = { name: 'Long commands', drive0: null, help: LONG_COMMANDS.map(command => 'Type `' + command.text + '`.').join(' '), commands: LONG_COMMANDS };

function longCommandsKeptInside() {
  const within = (code, container) => code.getBoundingClientRect().right <= container.getBoundingClientRect().right;
  const help   = document.getElementById('altoHelp');
  const button = document.getElementById('altoTypeCommand');
  return {
    help:      Array.from(help.querySelectorAll('code')).every(code => within(code, help)),
    button:    within(button.querySelector('code'), document.getElementById('altoCommands')),
    overflows: document.documentElement.scrollWidth > window.innerWidth
  };
}

async function testAppWrapsTheLongCommandsOfARun(report, browser, origin) {
  for (const device of [DESKTOP_WINDOW, IPHONE_15_PORTRAIT]) {
    const { context, page, log } = await openAppOn(browser, origin, device, '?run=runs/long.json', [WITHOUT_PROMS, ['**/runs/long.json', servedRun(LONG_COMMANDS_RUN)]]);
    await statusOnceSettled(page);
    for (const index of [0, 1]) {
      await page.selectOption('#altoCommand', { index });
      const kept = await page.evaluate(longCommandsKeptInside);
      report.check('app: on the ' + device.name + ' window a command too long for a line, ' + LONG_COMMANDS[index].label + ', wraps inside the help and the button Type, with no sideways scrolling',
            JSON.stringify(kept) === JSON.stringify({ help: true, button: true, overflows: false }), JSON.stringify(kept));
    }
    report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
    await context.close();
  }
}

async function testAppTypesTheCommandOnTheAlto(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: types the command of the run on the Alto (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const run = Object.assign(runWith('contralto2/Disks/xmsmall.dsk', null), { commands: [{ label: 'List the files', text: '?' }] });
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/listing.json', [['**/runs/listing.json', servedRun(run)]]);
  await page.waitForFunction(cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined, EXECUTIVE_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS });
  const enabled = await page.evaluate(() => !document.getElementById('altoTypeCommand').disabled);
  const before  = await blackPoints(page, ABOVE_PROMPT);
  await page.click('#altoTypeCommand');
  await page.waitForTimeout(ANSWER_MILLIS);
  const after   = await blackPoints(page, ABOVE_PROMPT);
  const focused = await page.evaluate(() => document.activeElement.id);
  report.check('app: the button Type, enabled once the Alto runs, types the text of the command and RETURN on the Alto as a paste does, and gives the screen back the keyboard: the Executive answers ?',
        enabled && before === 0 && after > 0 && focused === 'altoScreen', JSON.stringify({ enabled, before, after, focused }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppShowsThePackOfEachDrive(report, browser, origin) {
  const twoDrives = { name: 'Two drives', drive0: 'contralto2/Disks/xmsmall.dsk', drive1: 'contralto2/Disks/games.dsk' };
  const { context, page, log } = await openApp(browser, origin, [], '?run=runs/two-drives.json', [WITHOUT_PROMS, ['**/runs/two-drives.json', servedRun(twoDrives)]]);
  await statusOnceSettled(page);
  const run = await page.textContent('#altoRun');
  report.check('app: a run with no system is the Alto II XM, and with no controlRAM has the Alto II\'s standard 1K control RAM', run === 'Two drives, Alto II XM, 1K control RAM', JSON.stringify(run));
  const shown = await drives(page);
  report.check('app: shows each drive, Drive 0 and Drive 1, with the pack its run names and a From my computer… button',
        JSON.stringify(shown) === JSON.stringify([{ label: 'Drive 0', pack: 'contralto2/Disks/xmsmall.dsk', choose: 'From my computer…' }, { label: 'Drive 1', pack: 'contralto2/Disks/games.dsk', choose: 'From my computer…' }]), JSON.stringify(shown));
  const pickers = await page.evaluate(() => ['altoPROMs', 'altoDisk', 'altoStart', 'altoDrive0', 'altoDrive1'].filter(id => document.getElementById(id) !== null).concat(Array.from(document.querySelectorAll('select:not(#altoCommand)')).map(select => select.id)));
  report.check('app: has no PROM file picker, no disk file picker, no Start button and no dropdown of server packs: the URL names what the Alto runs and it starts by itself', pickers.length === 0, JSON.stringify(pickers));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function urlParameters(page) {
  return page.evaluate(() => ({ parameters: Array.from(new URLSearchParams(location.search).entries()).sort().map(entry => entry.join('=')).join('&'), history: history.length }));
}

function controlPlaces() {
  const box     = element => element.getBoundingClientRect();
  const header  = document.querySelector('header');
  const inside  = (container, ids) => ids.every(id => container !== null && container.contains(document.getElementById(id)));
  const drives  = [0, 1].map(unit => {
    const group = document.getElementById('altoPack' + unit).closest('.drive');
    return group !== null && group.querySelector('.label').textContent === 'Drive ' + unit && inside(group, ['altoChoose' + unit, 'altoDownload' + unit]);
  });
  const screen  = box(document.getElementById('altoScreen'));
  const panel   = document.querySelector('aside');
  return {
    header:        inside(header, ['altoRuns', 'altoRun', 'altoOpenRun', 'altoScreenshot']),
    drives,
    drivesInPanel: inside(panel, ['altoPack0', 'altoPack1', 'altoStatus', 'altoMouseHelp']),
    panelBeside:   panel !== null && box(panel).left >= screen.right && box(panel).top < screen.bottom,
    screenBelow:   header !== null && screen.top >= box(header).bottom,
    overflows:     document.documentElement.scrollWidth > window.innerWidth
  };
}

async function testAppGroupsItsControls(report, browser, origin) {
  const context = await browser.newContext({ viewport: { width: 1400, height: 1000 } });
  const page    = await context.newPage();
  const log     = watch(page);
  await page.route(...WITHOUT_PROMS);
  await page.goto(origin + '/app/alto.html' + XMSMALL_RUN);
  await statusOnceSettled(page);
  const places = await page.evaluate(controlPlaces);
  report.check('app: a header holds Runs…, the run and its control RAM, Open run… and Screenshot; a panel beside the screen holds each drive, its pack, From my computer… and Download pack grouped under Drive 0 and Drive 1, the status and the mouse help; the screen sits under the header, with no sideways scrolling',
        JSON.stringify(places) === JSON.stringify({ header: true, drives: [true, true], drivesInPanel: true, panelBeside: true, screenBelow: true, overflows: false }), JSON.stringify(places));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const IPHONE_15_PORTRAIT  = { name: 'iPhone 15 portrait', viewport: { width: 393, height: 659 }, deviceScaleFactor: 3, isMobile: true, hasTouch: true };
const IPHONE_15_LANDSCAPE = { name: 'iPhone 15 landscape', viewport: { width: 734, height: 343 }, deviceScaleFactor: 3, isMobile: true, hasTouch: true };
const IPHONE_8_PORTRAIT   = { name: 'iPhone 8 portrait', viewport: { width: 375, height: 667 }, deviceScaleFactor: 2, isMobile: true, hasTouch: true };
const DESKTOP_WINDOW      = { name: 'desktop', viewport: { width: 1440, height: 900 } };
const PHONES              = [IPHONE_15_PORTRAIT, IPHONE_15_LANDSCAPE, IPHONE_8_PORTRAIT];
const SHORT_WINDOW        = { name: '734x343 window', viewport: { width: 734, height: 343 } };

function contextOptionsOf(device) {
  const { name, ...options } = device;
  return options;
}

async function openAppOn(browser, origin, device, query, routes) {
  const context = await browser.newContext(contextOptionsOf(device));
  const page    = await context.newPage();
  const log     = watch(page);
  for (const [url, handler] of routes) {
    await page.route(url, handler);
  }
  await page.goto(origin + APP_PAGE + query);
  await page.waitForFunction(() => window.interimReady === true);
  return { context, page, log };
}

function screenFit(window) {
  const screen   = document.getElementById('altoScreen');
  const box      = screen.getBoundingClientRect();
  const masthead = document.querySelector('.masthead').getBoundingClientRect();
  return {
    backing:       screen.width + 'x' + screen.height,
    shown:         Math.round(box.width) + 'x' + Math.round(box.height),
    ratioKept:     Math.abs(box.width * 808 - box.height * 606) <= 808,
    atMostFull:    box.width <= 606 && box.height <= 808,
    fitsTheWidth:  box.left >= 0 && box.right <= window.width,
    fitsTheHeight: box.height <= window.height - masthead.height,
    activity:      Math.round(document.getElementById('altoActivity').getBoundingClientRect().width),
    pageWidth:     document.documentElement.scrollWidth,
    overflows:     document.documentElement.scrollWidth > window.width
  };
}

function fitsThePhone(fit) {
  return fit.backing === '606x808' && fit.ratioKept && fit.atMostFull && fit.fitsTheWidth && fit.fitsTheHeight && !fit.overflows;
}

async function testAppFitsTheScreenInAPhoneWindow(report, browser, origin) {
  for (const phone of PHONES) {
    const { context, page, log } = await openAppOn(browser, origin, phone, XMSMALL_RUN, [WITHOUT_PROMS]);
    await statusOnceSettled(page);
    const fit = await page.evaluate(screenFit, phone.viewport);
    report.check('app: on an ' + phone.name + ' window the Alto screen shrinks to fit the width and, below the masthead, the height of the window, in the 606:808 of the Alto, its canvas still 606x808, with no sideways scrolling',
          fitsThePhone(fit), JSON.stringify(fit));
    report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
    await context.close();
  }
}

async function testAppShowsTheScreenAtItsFullSizeOnTheDesktop(report, browser, origin) {
  const { context, page, log } = await openAppOn(browser, origin, DESKTOP_WINDOW, XMSMALL_RUN, [WITHOUT_PROMS]);
  await statusOnceSettled(page);
  const fit = await page.evaluate(screenFit, DESKTOP_WINDOW.viewport);
  report.check('app: on a 1440x900 desktop window the Alto screen and the hardware activity panel keep their full 606 px width, the screen 606x808',
        fit.backing === '606x808' && fit.shown === '606x808' && fit.activity === 606 && !fit.overflows, JSON.stringify(fit));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function scrolledAndFocused(page) {
  return page.evaluate(() => ({ scrollY: Math.round(window.scrollY), focused: document.activeElement.id }));
}

async function testAppKeepsTheMastheadInViewWhenTheAltoTakesTheKeyboard(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: keeps the masthead in view when the Alto takes the keyboard (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const run = Object.assign(runWith(null, null), { commands: [{ label: 'List the files', text: '?' }] });
  const { context, page, log } = await openAppOn(browser, origin, SHORT_WINDOW, '?run=runs/listing.json', [['**/runs/listing.json', servedRun(run)]]);
  const status  = await statusOnceSettled(page);
  const started = await scrolledAndFocused(page);
  report.check('app: on a 734x343 window the Alto takes the keyboard when it starts without scrolling the page, so the masthead stays in view',
        status.startsWith('Running.') && JSON.stringify(started) === JSON.stringify({ scrollY: 0, focused: 'altoScreen' }), JSON.stringify({ status, started }));
  await page.evaluate(() => document.getElementById('altoTypeCommand').scrollIntoView({ block: 'end' }));
  const before = await scrolledAndFocused(page);
  await page.click('#altoTypeCommand');
  const typed  = await scrolledAndFocused(page);
  report.check('app: on a 734x343 window the button Type gives the Alto the keyboard without scrolling the page',
        before.scrollY > 0 && typed.scrollY === before.scrollY && typed.focused === 'altoScreen', JSON.stringify({ before, typed }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const TAP_TARGET_PIXELS = 44;
const UNZOOMED_FONT_PIXELS = 16;
const HELPED_RUN = { name: 'Executive and Smalltalk-76, resume xmsmall.boot (xmsmall)', description: 'Alto OS Executive with Smalltalk-76', help: 'Type `resume xmsmall.boot` to start Smalltalk-76.', drive0: null, commands: TWO_COMMANDS };
const HELPED_RUN_ROUTE = ['**/runs/helped.json', servedRun(HELPED_RUN)];

function mastheadLine() {
  const shown    = element => element.getClientRects().length > 0;
  const masthead = document.querySelector('.masthead');
  const boxes    = Array.from(masthead.children).filter(shown).map(child => child.getBoundingClientRect());
  const run      = getComputedStyle(document.getElementById('altoRun'));
  return {
    oneLine:   boxes.every(box => box.top < boxes[0].bottom && box.bottom > boxes[0].top),
    fits:      masthead.scrollWidth <= masthead.clientWidth,
    ellipsis:  run.textOverflow === 'ellipsis' && run.whiteSpace === 'nowrap' && run.overflow === 'hidden',
    shownName: document.getElementById('altoRun').innerText
  };
}

async function testAppShowsAOneLineMastheadOnAPhone(report, browser, origin) {
  for (const phone of PHONES) {
    const { context, page, log } = await openAppOn(browser, origin, phone, '?run=runs/helped.json', [WITHOUT_PROMS, HELPED_RUN_ROUTE]);
    await statusOnceSettled(page);
    const line = await page.evaluate(mastheadLine);
    report.check('app: on an ' + phone.name + ' window the masthead is one line that fits the page, the run shown by its name alone, cut with an ellipsis when too long',
          line.oneLine && line.fits && line.ellipsis && line.shownName === HELPED_RUN.name, JSON.stringify(line));
    report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
    await context.close();
  }
}

async function testAppShowsTheWholeRunNameOnTheDesktop(report, browser, origin) {
  const { context, page, log } = await openAppOn(browser, origin, DESKTOP_WINDOW, '?run=runs/helped.json', [WITHOUT_PROMS, HELPED_RUN_ROUTE]);
  await statusOnceSettled(page);
  const line = await page.evaluate(mastheadLine);
  report.check('app: on a 1440x900 desktop window the masthead is one line showing the name of the run, its Alto and its control RAM',
        line.oneLine && line.shownName === HELPED_RUN.name + ', Alto II XM, 1K control RAM', JSON.stringify(line));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function helpShown() {
  const shown   = element => element !== null && element.checkVisibility();
  const summary = document.querySelector('#altoRunInfo summary');
  return { help: shown(document.getElementById('altoHelp')), summary: shown(summary) ? summary.textContent : null, summaryHeight: shown(summary) ? Math.round(summary.getBoundingClientRect().height) : 0 };
}

async function testAppFoldsTheHelpOfTheRunOnAPhone(report, browser, origin) {
  for (const phone of PHONES) {
    const { context, page, log } = await openAppOn(browser, origin, phone, '?run=runs/helped.json', [WITHOUT_PROMS, HELPED_RUN_ROUTE]);
    await statusOnceSettled(page);
    const folded = await page.evaluate(helpShown);
    const opened = folded.summary === null ? folded : await page.click('#altoRunInfo summary').then(() => page.evaluate(helpShown));
    report.check('app: on an ' + phone.name + ' window the help of the run is folded behind a Help disclosure, a tap target of at least ' + TAP_TARGET_PIXELS + ' px, that unfolds it',
          !folded.help && folded.summary === 'Help' && folded.summaryHeight >= TAP_TARGET_PIXELS && opened.help, JSON.stringify({ folded, opened }));
    report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
    await context.close();
  }
}

async function testAppShowsTheHelpOfTheRunUnfoldedOnTheDesktop(report, browser, origin) {
  const { context, page, log } = await openAppOn(browser, origin, DESKTOP_WINDOW, '?run=runs/helped.json', [WITHOUT_PROMS, HELPED_RUN_ROUTE]);
  await statusOnceSettled(page);
  const shown = await page.evaluate(helpShown);
  report.check('app: on a 1440x900 desktop window the help of the run shows beside its description, with no disclosure to unfold',
        shown.help && shown.summary === null, JSON.stringify(shown));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function touchControls(tapTargetPixels) {
  const shown    = element => element.getClientRects().length > 0;
  const controls = Array.from(document.querySelectorAll('button, .button, select, summary')).filter(shown);
  return {
    small:      controls.filter(control => control.getBoundingClientRect().height < tapTargetPixels).map(control => (control.id || control.textContent.trim()) + ' ' + Math.round(control.getBoundingClientRect().height)),
    fontPixels: Array.from(document.querySelectorAll('select, input:not([hidden])')).filter(shown).map(field => parseFloat(getComputedStyle(field).fontSize)),
    textSizeAdjust: getComputedStyle(document.documentElement).webkitTextSizeAdjust
  };
}

function touchFriendly(controls) {
  return controls.small.length === 0 && controls.fontPixels.every(pixels => pixels >= UNZOOMED_FONT_PIXELS) && controls.textSizeAdjust === '100%';
}

async function testEveryPageGivesAPhoneTouchSizedControls(report, browser, origin) {
  for (const phone of PHONES) {
    const { context, page, log } = await openAppOn(browser, origin, phone, '?run=runs/helped.json', [WITHOUT_PROMS, HELPED_RUN_ROUTE]);
    await statusOnceSettled(page);
    const run = await page.evaluate(touchControls, TAP_TARGET_PIXELS);
    report.check('app: on an ' + phone.name + ' window every button, link button, disclosure and dropdown of alto.html is at least ' + TAP_TARGET_PIXELS + ' px tall, its dropdown text ' + UNZOOMED_FONT_PIXELS + ' px so iOS does not zoom in, and the page asks for no text size adjustment',
          touchFriendly(run) && run.fontPixels.length === 1, JSON.stringify(run));
    await page.goto(origin + '/app/');
    await page.waitForFunction(() => document.querySelectorAll('#runs > li').length > 0, null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
    const launcher = await page.evaluate(touchControls, TAP_TARGET_PIXELS);
    report.check('app: on an ' + phone.name + ' window every button and link button of the launcher is at least ' + TAP_TARGET_PIXELS + ' px tall, and the page asks for no text size adjustment',
          touchFriendly(launcher), JSON.stringify(launcher));
    report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
    await context.close();
  }
}

const TOUCH_HELP_LINES = ['Drag a finger on the screen, anywhere, to move the cursor, as on a trackpad.', 'Tap: RED', 'Buttons RED, YELLOW and BLUE: hold one while another finger drags, to select or to choose in a menu'];

function shownMouseHelp(page) {
  return page.evaluate(() => { const help = document.getElementById('altoMouseHelp'); return help === null ? null : Array.from(help.querySelectorAll('li, p')).filter(line => line.checkVisibility()).map(line => line.textContent); });
}

async function testAppShowsATouchScreenHowAFingerIsTheMouse(report, browser, origin) {
  const { context, page, log } = await openAppOn(browser, origin, IPHONE_15_PORTRAIT, XMSMALL_RUN, [WITHOUT_PROMS]);
  await statusOnceSettled(page);
  const help = await shownMouseHelp(page);
  report.check('app: on a touch screen the mouse help says how a finger is the mouse, and nothing of a mouse to capture', JSON.stringify(help) === JSON.stringify(TOUCH_HELP_LINES), JSON.stringify(help));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function touchScreenOf(page) {
  const session = await page.context().newCDPSession(page);
  const send    = (type, touchPoints) => session.send('Input.dispatchTouchEvent', { type, touchPoints });
  return {
    tap:  async ({ x, y }) => { await send('touchStart', [{ x, y }]); await send('touchEnd', []); },
    drag: async (from, step, steps) => {
      await send('touchStart', [from]);
      for (let moved = 1; moved <= steps; moved++) {
        await send('touchMove', [{ x: from.x + moved * step.x, y: from.y + moved * step.y }]);
      }
      await send('touchEnd', []);
    }
  };
}

function areInViewWithNoScrolling(buttons, viewport) {
  return buttons.every(button => button.y + button.height <= viewport.height);
}

function shownMouseButtons(page) {
  return page.evaluate(() => Array.from(document.querySelectorAll('.mouseButtons button')).filter(button => button.checkVisibility()).map(button => {
    const box = button.getBoundingClientRect();
    return { title: button.textContent, x: box.x, y: box.y, width: box.width, height: box.height, disabled: button.disabled };
  }));
}

function areMouseButtonsInReach(buttons, screen, viewport) {
  return buttons.map(button => button.title).join(' ') === 'RED YELLOW BLUE'
      && buttons.every(button => Math.min(button.width, button.height) >= TAP_TARGET_PIXELS && button.x >= 0 && button.x + button.width <= viewport.width && button.y + button.height - screen.y <= viewport.height)
      && buttons.every(button => button.y >= screen.y + screen.height || button.x >= screen.x + screen.width);
}

const IPAD_LANDSCAPE = { name: 'iPad landscape', viewport: { width: 1180, height: 746 }, deviceScaleFactor: 2, isMobile: true, hasTouch: true };

async function testAppShowsTheMouseButtonsOnATouchScreen(report, browser, origin) {
  for (const device of PHONES.concat([IPAD_LANDSCAPE])) {
    const { context, page, log } = await openAppOn(browser, origin, device, XMSMALL_RUN, [WITHOUT_PROMS]);
    await statusOnceSettled(page);
    const isPortrait = device.viewport.height > device.viewport.width;
    const buttons = await shownMouseButtons(page);
    const screen  = await page.locator('#altoScreen').boundingBox();
    report.check('app: on an ' + device.name + ' window the buttons RED, YELLOW and BLUE show below or beside the Alto screen, at least ' + TAP_TARGET_PIXELS + ' px each way, all in one window with it' + (isPortrait ? ', in view with no scrolling' : ''),
          areMouseButtonsInReach(buttons, screen, device.viewport) && (!isPortrait || areInViewWithNoScrolling(buttons, device.viewport)), JSON.stringify({ buttons, screen }));
    report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
    await context.close();
  }
}

async function testAppShowsNoMouseButtonsOnTheDesktop(report, browser, origin) {
  const { context, page, log } = await openAppOn(browser, origin, DESKTOP_WINDOW, XMSMALL_RUN, [WITHOUT_PROMS]);
  await statusOnceSettled(page);
  const buttons = await shownMouseButtons(page);
  report.check('app: a desktop with a mouse shows no mouse buttons on the page', buttons.length === 0, JSON.stringify(buttons));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function recordMouseButtonsOfTheAlto() {
  window.interimMouseButtons = [];
  Module.pressMouseButton    = button => window.interimMouseButtons.push(button + ' down');
  Module.releaseMouseButton  = button => window.interimMouseButtons.push(button + ' up');
}

async function testAppHoldsAMouseButtonWhileAnotherFingerDrags(report, browser, origin) {
  const { context, page, log } = await openAppOn(browser, origin, IPHONE_15_PORTRAIT, XMSMALL_RUN, [WITHOUT_PROMS]);
  await statusOnceSettled(page);
  await page.evaluate(recordMouseButtonsOfTheAlto);
  const session = await context.newCDPSession(page);
  const send    = (type, touchPoints) => session.send('Input.dispatchTouchEvent', { type, touchPoints });
  const buttons = await shownMouseButtons(page);
  const screen  = middleOfBox(await page.locator('#altoScreen').boundingBox());
  const recorded = () => page.evaluate(() => window.interimMouseButtons.join(', '));
  const held    = [];
  for (const button of buttons) {
    const finger = { ...middleOfBox(button), id: 1 };
    await send('touchStart', [finger]);
    await send('touchStart', [finger, { ...screen, id: 2 }]);
    await send('touchMove', [finger, { x: screen.x + 40, y: screen.y, id: 2 }]);
    await send('touchMove', [finger]);
    held.push(await recorded());
    await send('touchEnd', []);
  }
  const all = await recorded();
  report.check('app: on a phone each of the buttons RED, YELLOW and BLUE holds its mouse button from the touch until the finger lifts, while another finger drags on the screen',
        JSON.stringify(held) === JSON.stringify(['0 down', '0 down, 0 up, 1 down', '0 down, 0 up, 1 down, 1 up, 2 down']) && all === '0 down, 0 up, 1 down, 1 up, 2 down, 2 up', JSON.stringify({ held, all }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function inkBox(page, id, rows) {
  return page.evaluate(([id, top, bottom]) => {
    const data = document.getElementById(id).getContext('2d').getImageData(0, top, 606, bottom - top).data;
    const ink  = [];
    for (let point = 0; point < data.length / 4; point++) {
      if (data[4 * point] === 0) {
        ink.push({ x: point % 606, y: top + Math.floor(point / 606) });
      }
    }
    return ink.length === 0 ? null : { left: Math.min(...ink.map(point => point.x)), top: Math.min(...ink.map(point => point.y)) };
  }, [id, rows.top, rows.bottom]);
}

const DRAG_STEP          = { x: 10, y: 10 };
const DRAG_STEPS         = 11;
const DRAG_START         = { x: 200, y: 200 };
const DRAG_ERROR_POINTS  = 3;
const CURSOR_MOVE_MILLIS = 500;

const DRAG_PLACE_ABOVE_PROMPT = (ABOVE_PROMPT.top + ABOVE_PROMPT.bottom) / 2;

function draggedTo(screen, steps = DRAG_STEPS) {
  return Math.round((steps - 1) * DRAG_STEP.x * 606 / screen.width);
}

function dragStepsAboveThePrompt(screen) {
  return Math.round(DRAG_PLACE_ABOVE_PROMPT * screen.width / 606 / DRAG_STEP.x) + 1;
}

function isCursorAt(ink, place) {
  return ink !== null && Math.abs(ink.left - place) <= DRAG_ERROR_POINTS && Math.abs(ink.top - place) <= DRAG_ERROR_POINTS;
}

async function testAppTakesAFingerAsATrackpad(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: a finger dragged on the screen moves the Alto cursor (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openAppOn(browser, origin, IPHONE_15_PORTRAIT, XMSMALL_RUN, []);
  await page.evaluate(recordPointerLockRequests);
  await page.waitForFunction(cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined, EXECUTIVE_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS }).catch(() => null);
  const screen = await page.locator('#altoScreen').boundingBox();
  const touch  = await touchScreenOf(page);
  const before = await inkBox(page, 'altoScreen', ABOVE_PROMPT);
  await touch.drag({ x: screen.x + DRAG_START.x, y: screen.y + DRAG_START.y }, DRAG_STEP, DRAG_STEPS);
  await page.waitForTimeout(CURSOR_MOVE_MILLIS);
  const after  = await inkBox(page, 'altoScreen', ABOVE_PROMPT);
  const place  = draggedTo(screen);
  report.check('app: on a phone a finger dragged over the Alto screen moves the cursor from where it was, not to the finger, as far over the screen as the finger goes',
        before === null && isCursorAt(after, place), JSON.stringify({ before, after, place }));
  await page.evaluate(() => document.activeElement.blur());
  await touch.tap({ x: screen.x + DRAG_START.x, y: screen.y + DRAG_START.y });
  await page.waitForTimeout(CURSOR_MOVE_MILLIS);
  const tapped = { cursor: await inkBox(page, 'altoScreen', ABOVE_PROMPT), locks: await page.evaluate(() => window.interimPointerLockRequests), page: await scrolledAndFocused(page) };
  report.check('app: on a phone neither the drag scrolls the page nor the tap locks the pointer or moves the cursor, and the Alto takes the keyboard',
        isCursorAt(tapped.cursor, place) && tapped.locks.length === 0 && JSON.stringify(tapped.page) === JSON.stringify({ scrollY: 0, focused: 'altoScreen' }), JSON.stringify(tapped));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const MOUSE_HELP_LINES = ['Click the screen to capture the mouse; Esc releases it.', 'Left button: RED', 'Middle button or Option+click (Alt+click): YELLOW', 'Right button or two-finger click: BLUE'];

async function testAppAlwaysShowsTheMouseHelp(report, browser, origin) {
  const shown = [];
  for (const query of ['', '?run=runs/plain.json', XMSMALL_RUN]) {
    const { context, page, log } = await openApp(browser, origin, [], query, [WITHOUT_PROMS, ['**/runs/plain.json', servedRun({ name: 'Plain', drive0: null })]]);
    await statusOnceSettled(page);
    shown.push(await shownMouseHelp(page));
    report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
    await context.close();
  }
  report.check('app: always shows a mouse help, with no run, with a run with no help and with a run with help: click the screen to capture the mouse, Esc releases it, left RED, middle or Option+click (Alt+click) YELLOW, right or two-finger click BLUE',
        shown.every(lines => JSON.stringify(lines) === JSON.stringify(MOUSE_HELP_LINES)), JSON.stringify(shown));
}

async function drivesDisabled(page) {
  return page.evaluate(() => ['altoChoose0', 'altoChoose1', 'altoOpenRun'].map(id => document.getElementById(id) === null ? null : document.getElementById(id).disabled));
}

async function testAppDisablesTheDrivesUntilTheRuntimeIsReady(report, browser, origin) {
  const context = await browser.newContext();
  const page    = await context.newPage();
  const log     = watch(page);
  let releaseTheRuntime;
  const runtimeHeld = new Promise(resolve => releaseTheRuntime = resolve);
  await page.route('**/InterimAppEmscripten.js', async route => {
    await runtimeHeld;
    await route.continue();
  });
  await page.route(...WITHOUT_PROMS);
  await page.goto(origin + APP_PAGE, { waitUntil: 'commit' });
  await page.waitForSelector('#altoChoose1', { state: 'attached' });
  const before = await drivesDisabled(page);
  releaseTheRuntime();
  await page.waitForFunction(() => window.interimReady === true);
  const after = await drivesDisabled(page);
  report.check('app: the drives cannot be changed nor a run opened until the runtime is ready, then they can', JSON.stringify(before) === '[true,true,true]' && JSON.stringify(after) === '[false,false,false]', JSON.stringify({ before, after }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const COMMAND_KEYS = ['KeyC', 'KeyO', 'KeyP', 'KeyY', 'Space', 'KeyN', 'KeyE', 'KeyW', 'Period', 'KeyT', 'KeyX', 'KeyT', 'Space', 'ArrowLeft', 'Space', 'KeyU', 'KeyS', 'KeyE', 'KeyR', 'Period', 'KeyC', 'KeyM', 'Enter'];
const COMMAND_LINE = 'new.txt _ user.cm\r';

async function downloadButtons(page) {
  return page.evaluate(() => ['altoDownload0', 'altoDownload1'].map(id => {
    const button = document.getElementById(id);
    return button === null ? null : { text: button.textContent, disabled: button.disabled };
  }));
}

async function testAppCannotDownloadAPackWithNoAltoRunning(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], XMSMALL_RUN, [WITHOUT_PROMS]);
  await statusOnceSettled(page);
  const buttons = await downloadButtons(page);
  report.check('app: each drive has a Download pack button, disabled while no Alto runs', JSON.stringify(buttons) === JSON.stringify([{ text: 'Download pack', disabled: true }, { text: 'Download pack', disabled: true }]), JSON.stringify(buttons));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function downloadedPack(page, unit) {
  await page.evaluate(() => document.exitPointerLock());
  const [download] = await Promise.all([page.waitForEvent('download', { timeout: STATUS_TIMEOUT_MILLIS }), page.click('#altoDownload' + unit)]);
  const file = path.join(fs.mkdtempSync(path.join(os.tmpdir(), 'interim-download-')), download.suggestedFilename());
  await download.saveAs(file);
  return { name: download.suggestedFilename(), file, bytes: fs.readFileSync(file) };
}

async function testAppCannotTakeAScreenshotWithNoAltoRunning(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [], XMSMALL_RUN, [WITHOUT_PROMS]);
  await statusOnceSettled(page);
  const button = await page.evaluate(() => { const screenshot = document.getElementById('altoScreenshot'); return screenshot === null ? null : { text: screenshot.textContent, disabled: screenshot.disabled }; });
  report.check('app: has a Screenshot button, disabled while no Alto runs', JSON.stringify(button) === JSON.stringify({ text: 'Screenshot', disabled: true }), JSON.stringify(button));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const PNG_SIGNATURE = '89504e470d0a1a0a';

function pngSize(bytes) {
  return bytes.subarray(0, 8).toString('hex') === PNG_SIGNATURE && bytes.subarray(12, 16).toString('latin1') === 'IHDR' ? bytes.readUInt32BE(16) + 'x' + bytes.readUInt32BE(20) : null;
}

async function downloadedScreenshot(page) {
  await page.evaluate(() => document.exitPointerLock());
  await page.waitForFunction(() => !document.getElementById('altoScreenshot').disabled, null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const [download] = await Promise.all([page.waitForEvent('download', { timeout: STATUS_TIMEOUT_MILLIS }), page.click('#altoScreenshot')]);
  const file = path.join(fs.mkdtempSync(path.join(os.tmpdir(), 'interim-screenshot-')), download.suggestedFilename());
  await download.saveAs(file);
  const bytes = fs.readFileSync(file);
  return { name: download.suggestedFilename(), size: pngSize(bytes), bytes };
}

async function blackPointsOfThePNG(page, bytes, rows) {
  return page.evaluate(async ([base64, top, bottom]) => {
    const bitmap = await createImageBitmap(await (await fetch('data:image/png;base64,' + base64)).blob());
    const canvas = new OffscreenCanvas(bitmap.width, bitmap.height);
    canvas.getContext('2d').drawImage(bitmap, 0, 0);
    const data = canvas.getContext('2d').getImageData(0, top, bitmap.width, bottom - top).data;
    let black = 0;
    for (let i = 0; i < data.length; i += 4) {
      black += data[i] === 0 && data[i + 3] === 255 ? 1 : 0;
    }
    return black;
  }, [bytes.toString('base64'), rows.top, rows.bottom]);
}

function recordTheBannerWhenAScreenshotIsTaken([top, bottom]) {
  const toBlob = HTMLCanvasElement.prototype.toBlob;
  HTMLCanvasElement.prototype.toBlob = function(...callbackAndType) {
    const data = this.getContext('2d').getImageData(0, top, this.width, bottom - top).data;
    let black = 0;
    for (let i = 0; i < data.length; i += 4) {
      black += data[i] === 0 ? 1 : 0;
    }
    window.interimBannerWhenScreenshotTaken = black;
    return toBlob.apply(this, callbackAndType);
  };
}

async function testAppDownloadsAScreenshotNamedAfterTheRun(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: Screenshot downloads the Alto screen as a PNG named after the run (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin, [[recordTheBannerWhenAScreenshotIsTaken, [BANNER.top, BANNER.bottom]]]);
  await runsPastTheExecutive(page);
  await page.click('#altoScreen');
  const shot   = await downloadedScreenshot(page);
  const banner = { canvas: await page.evaluate(() => window.interimBannerWhenScreenshotTaken), png: await blackPointsOfThePNG(page, shot.bytes, BANNER) };
  report.check('app: Screenshot, with the pointer freed from the canvas, downloads the Alto screen as a PNG of 606x808 named after the run file, xmsmall.png',
        shot.name === 'xmsmall.png' && shot.size === '606x808', JSON.stringify({ name: shot.name, size: shot.size }));
  report.check('app: the screenshot holds the screen: the black points of its banner rows are those of the canvas at the moment the PNG is taken from it', banner.png > 0 && banner.png === banner.canvas, JSON.stringify(banner));
  await openARunFromMyComputer(page, path.join(buildDir, 'app', 'runs', 'games.json'));
  await page.waitForFunction(() => document.getElementById('altoStatus').textContent.includes('a run from your computer'), null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const local = await downloadedScreenshot(page);
  report.check('app: the screenshot of a run opened from the computer is named after its file, games.png', local.name === 'games.png' && local.size === '606x808', JSON.stringify({ name: local.name, size: local.size }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
  const noRun = await openApp(browser, origin, [], '');
  await chooseFromMyComputer(noRun.page, 0, XMSMALL);
  await noRun.page.waitForFunction(() => document.getElementById('altoStatus').textContent.startsWith('Running'), null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const unnamed = await downloadedScreenshot(noRun.page);
  report.check('app: the screenshot with no run is alto.png', unnamed.name === 'alto.png' && unnamed.size === '606x808', JSON.stringify({ name: unnamed.name, size: unnamed.size }));
  report.check('app: no page errors', noRun.log.errors.length === 0, JSON.stringify(noRun.log.errors));
  await noRun.context.close();
}

async function typeOnTheAlto(page, codes) {
  for (const code of codes) {
    await page.keyboard.down(code);
    await page.waitForTimeout(KEY_HOLD_MILLIS);
    await page.keyboard.up(code);
  }
}

function packText(bytes) {
  const swapped = Buffer.alloc(bytes.length);
  for (let i = 0; i + 1 < bytes.length; i += 2) {
    swapped[i]     = bytes[i + 1];
    swapped[i + 1] = bytes[i];
  }
  return swapped.toString('latin1');
}

async function runsPastTheExecutive(page) {
  const executive = await page.waitForFunction(cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined, EXECUTIVE_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS }).then(() => true, () => false);
  const halt      = await page.evaluate(() => window.interimHalt);
  return executive && halt === undefined;
}

async function testAppDownloadsThePackOfADrive(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: downloads the pack of a drive, with what the Alto wrote into it (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin);
  await statusOnceSettled(page);
  const buttons = await downloadButtons(page);
  report.check('app: Download pack is enabled in drive 0, which holds xmsmall.dsk, and disabled in drive 1, which holds none', JSON.stringify(buttons.map(button => button && button.disabled)) === '[false,true]', JSON.stringify(buttons));
  await runsPastTheExecutive(page);
  await page.click('#altoScreen');
  await typeOnTheAlto(page, COMMAND_KEYS);
  await page.waitForTimeout(ANSWER_MILLIS);
  const original = fs.readFileSync(XMSMALL);
  const pack     = await downloadedPack(page, 0);
  report.check('app: Download pack downloads the pack of drive 0 as xmsmall.dsk, the size of the pack', pack.name === 'xmsmall.dsk' && pack.bytes.length === original.length, JSON.stringify({ name: pack.name, size: pack.bytes.length }));
  report.check('app: the downloaded pack holds what the Alto wrote into it: the command line the Executive wrote into Com.cm, which the served pack does not hold',
        packText(pack.bytes).includes(COMMAND_LINE) && !packText(original).includes(COMMAND_LINE), JSON.stringify({ downloaded: packText(pack.bytes).includes(COMMAND_LINE), served: packText(original).includes(COMMAND_LINE) }));
  await chooseFromMyComputer(page, 0, pack.file);
  await page.waitForFunction(() => document.getElementById('altoStatus').textContent.includes('from your computer'), null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const rebooted = await runsPastTheExecutive(page);
  const again    = await downloadedPack(page, 0);
  report.check('app: the downloaded pack, chosen From my computer…, boots past cycle ' + EXECUTIVE_CYCLE + ' with no halt and still holds the command line',
        rebooted && packText(again.bytes).includes(COMMAND_LINE), JSON.stringify({ rebooted, holds: packText(again.bytes).includes(COMMAND_LINE) }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testAppLocksThePointerOnTheCanvas(report, browser, origin) {
  const { context, page, log } = await openApp(browser, origin, [recordPointerLockRequests]);
  await page.click('#altoScreen');
  const requests = await page.evaluate(() => window.interimPointerLockRequests);
  report.check('app: a click on the canvas locks the pointer to it, so the Alto cursor reaches every edge', JSON.stringify(requests) === '["altoScreen"]', JSON.stringify(requests));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const ROOM_PAGE = '/app/room.html';

const MUSIC_XMSMALL_ROOM = '?room=rooms/music-xmsmall.json';

const ROOM_RUNNING_MILLIS = 3000;

const ROOM_WINDOW = { name: '1280x800 window', viewport: { width: 1280, height: 800 } };

async function openRoom(browser, origin, query = MUSIC_XMSMALL_ROOM, routes = [], initScripts = [], device = ROOM_WINDOW) {
  const context = await browser.newContext(contextOptionsOf(device));
  const page = await context.newPage();
  const log = watch(page);
  for (const [url, handler] of routes) {
    await page.route(url, handler);
  }
  for (const initScript of initScripts) {
    await page.addInitScript(...scriptAndArgument(initScript));
  }
  await page.goto(origin + ROOM_PAGE + query);
  await page.waitForFunction(() => window.interimReady === true, null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  return { context, page, log };
}

async function roomStatusOnceSettled(page) {
  await page.waitForFunction(() => document.getElementById('roomStatus') !== null && !document.getElementById('roomStatus').textContent.startsWith('Fetching') && !document.getElementById('roomStatus').textContent.startsWith('Loading'),
                             null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  return page.evaluate(() => document.getElementById('roomStatus') === null ? null : document.getElementById('roomStatus').textContent);
}

function roomScreenBoxes(page) {
  return page.evaluate(() => Array.from(document.querySelectorAll('#roomScreens canvas')).map(canvas => {
    const box = canvas.getBoundingClientRect();
    return { id: canvas.id, size: canvas.width + 'x' + canvas.height, x: Math.round(box.x), y: Math.round(box.y), width: Math.round(box.width), height: Math.round(box.height) };
  }));
}

function roomCycles(page) {
  return page.evaluate(() => Array.from(document.querySelectorAll('#roomScreens canvas')).map((canvas, machine) => Module.roomCycles(machine)));
}

function roomResourcesPresent() {
  return altoIResourcesPresent() && resourcesPresent();
}

async function testRoomPageStartsEveryAltoOfTheRoomInTheOverview(report, browser, origin) {
  if (!roomResourcesPresent()) {
    report.log('SKIP room: the music-xmsmall room starts its Alto I and its Alto II XM (no Alto I or Alto II PROMs, music.dsk or xmsmall.dsk in ' + RESOURCES + '/restricted)');
    return;
  }
  const { context, page, log } = await openRoom(browser, origin);
  const status = await roomStatusOnceSettled(page);
  const name   = await page.evaluate(() => document.getElementById('roomName') === null ? null : document.getElementById('roomName').textContent);
  report.check('room: room.html?room=rooms/music-xmsmall.json shows the room\'s name and starts it', name === 'Alto I Music and Alto II Smalltalk-76 (music-xmsmall)' && status === 'Running.', JSON.stringify({ name, status }));
  const fetched = log.requests.filter(request => request.includes('/ROM/') || request.endsWith('.dsk'));
  const wanted  = ['/ROM/AltoI/00_23.BIN', '/ROM/AltoII/U55', '/Disks/music.dsk', '/Disks/xmsmall.dsk'];
  report.check('room: the page fetches the PROMs of each kind of Alto of the room, the Alto I\'s and the Alto II\'s, and the packs of each machine\'s run',
        wanted.every(wantedFile => fetched.some(request => request.endsWith(wantedFile))), JSON.stringify(fetched));
  const boxes = await roomScreenBoxes(page);
  const sideBySide = boxes.length === 2 && boxes.every(box => box.size === '606x808') && boxes[0].width === boxes[1].width && boxes[0].height === boxes[1].height &&
                     boxes[0].y === boxes[1].y && boxes[1].x > boxes[0].x + boxes[0].width && boxes[0].width > 300;
  report.check('room: the page shows one canvas of the Alto screen for each Alto of the room, both as big, side by side, in the overview of a 1280 by 800 window', sideBySide, JSON.stringify(boxes));
  const before = await roomCycles(page);
  await page.waitForTimeout(ROOM_RUNNING_MILLIS);
  const after  = await roomCycles(page);
  const halts  = await page.evaluate(() => window.interimHalts);
  report.check('room: both Altos run, their cycles growing, and neither halts', after[0] > before[0] && after[1] > before[1] && halts.length === 0, JSON.stringify({ before, after, halts }));
  const corners = await page.evaluate(screenCorners);
  report.check('room: shows the screens of the Altos with square corners', JSON.stringify(corners) === JSON.stringify(['0px']), JSON.stringify(corners));
  report.check('room: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function middleOfBox(box) {
  return { x: box.x + box.width / 2, y: box.y + box.height / 2 };
}

async function testRoomPageFocusesTheAltoClickedAndGoesBackToTheOverview(report, browser, origin) {
  if (!roomResourcesPresent()) {
    report.log('SKIP room: a click on an Alto of the overview focuses it (no Alto I or Alto II PROMs, music.dsk or xmsmall.dsk in ' + RESOURCES + '/restricted)');
    return;
  }
  const { context, page, log } = await openRoom(browser, origin, MUSIC_XMSMALL_ROOM, [], [recordPointerLockRequests]);
  await roomStatusOnceSettled(page);
  const overview = { focused: await page.evaluate(() => Module.roomFocused()), overviewButton: await page.evaluate(() => document.getElementById('roomOverview').disabled) };
  report.check('room: the page starts in the overview, no Alto focused, its Overview button disabled', overview.focused === -1 && overview.overviewButton === true, JSON.stringify(overview));
  const second = middleOfBox((await roomScreenBoxes(page))[1]);
  await page.mouse.click(second.x, second.y);
  const boxes   = await roomScreenBoxes(page);
  const focused = { focused: await page.evaluate(() => Module.roomFocused()), overviewButton: await page.evaluate(() => document.getElementById('roomOverview').disabled), locks: await page.evaluate(() => window.interimPointerLockRequests) };
  const bigAndThumbnail = boxes.length === 2 && boxes[1].height > 2 * boxes[0].height && boxes[0].x > boxes[1].x + boxes[1].width;
  report.check('room: a click on the second Alto of the overview focuses it: it is shown big, the first as a thumbnail in the strip on its right, and the Overview button is enabled; the click does not lock the pointer',
        focused.focused === 1 && focused.overviewButton === false && bigAndThumbnail && focused.locks.length === 0, JSON.stringify({ focused, boxes }));
  await page.waitForFunction(pattern => new RegExp(pattern).test(document.getElementById('roomSpeed').textContent), SPEED_TEXT.source, { timeout: SPEED_TIMEOUT_MILLIS }).catch(() => null);
  const speed = await page.textContent('#roomSpeed');
  report.check('room: the page shows the speed of the focused Alto', SPEED_TEXT.test(speed), JSON.stringify(speed));
  const big = middleOfBox(boxes[1]);
  await page.mouse.click(big.x, big.y);
  const locks = await page.evaluate(() => window.interimPointerLockRequests);
  report.check('room: a click on the focused Alto locks the pointer to its screen, as alto.html does, so the Alto takes the mouse', JSON.stringify(locks) === '["altoScreen1"]', JSON.stringify(locks));
  const thumbnail = middleOfBox(boxes[0]);
  await page.mouse.click(thumbnail.x, thumbnail.y);
  const moved = await page.evaluate(() => Module.roomFocused());
  report.check('room: a click on the thumbnail of the other Alto moves the focus to it', moved === 0, JSON.stringify(moved));
  await page.click('#roomOverview');
  const back = { focused: await page.evaluate(() => Module.roomFocused()), boxes: await roomScreenBoxes(page), speed: await page.textContent('#roomSpeed') };
  report.check('room: the Overview button goes back to the overview: no Alto focused, both screens as big again, no speed shown',
        back.focused === -1 && back.boxes[0].width === back.boxes[1].width && back.boxes[0].height === back.boxes[1].height && back.speed === '', JSON.stringify(back));
  report.check('room: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const ROOM_JUST_ABOVE_THE_ALTO_HEIGHT = 870;

async function roomWindowJustAboveTheAlto(browser, origin, deviceScaleFactor) {
  const { context, page, log } = await openRoom(browser, origin);
  const screens = await page.evaluate(() => document.getElementById('roomScreens').clientHeight);
  await context.close();
  const wider = await browser.newContext({ viewport: { width: 1280, height: 800 - screens + ROOM_JUST_ABOVE_THE_ALTO_HEIGHT }, deviceScaleFactor });
  const shown = await wider.newPage();
  const shownLog = watch(shown);
  await shown.goto(origin + ROOM_PAGE + MUSIC_XMSMALL_ROOM);
  await shown.waitForFunction(() => window.interimReady === true, null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  await roomStatusOnceSettled(shown);
  return { context: wider, page: shown, log: shownLog };
}

function roomScreensAndFrames(page) {
  return page.evaluate(() => {
    const room = document.getElementById('roomScreens').getBoundingClientRect();
    return { frames: Module.roomFrames(), screens: Array.from(document.querySelectorAll('#roomScreens canvas')).map(canvas => {
      const box = canvas.getBoundingClientRect();
      return { x: box.x - room.x, y: box.y - room.y, width: box.width, height: box.height };
    }) };
  });
}

function showsWholePixelsCentredInTheirFrames({ frames, screens }, deviceScaleFactor, pixels) {
  return screens.length === 2 && screens.every((screen, machine) => {
    const frame = frames[machine];
    return screen.width * deviceScaleFactor === 606 * pixels && screen.height * deviceScaleFactor === 808 * pixels &&
           Math.abs(screen.x + screen.width / 2 - (frame.x + frame.width / 2)) <= 1 && Math.abs(screen.y + screen.height / 2 - (frame.y + frame.height / 2)) <= 1;
  });
}

async function testRoomPageShowsTheScreensAtWholePixelsWhenTheirFramesAreLessThanATenthAboveThem(report, browser, origin) {
  if (!roomResourcesPresent()) {
    report.log('SKIP room: the screens show whole pixels for each Alto point when their frames are less than a tenth above them (no Alto I or Alto II PROMs, music.dsk or xmsmall.dsk in ' + RESOURCES + '/restricted)');
    return;
  }
  for (const deviceScaleFactor of [1, 2]) {
    const { context, page, log } = await roomWindowJustAboveTheAlto(browser, origin, deviceScaleFactor);
    const overview = await roomScreensAndFrames(page);
    report.check('room: in an overview whose frames are less than a tenth above the Alto screen, at ' + deviceScaleFactor + ' device pixels per CSS pixel, each canvas shows the Alto at ' + deviceScaleFactor + ' device pixels for each Alto point, centred in its frame, so the stippled grays keep their pattern',
          overview.frames.every(frame => frame.width > 606 && frame.width * deviceScaleFactor < 606 * deviceScaleFactor * 1.1) && showsWholePixelsCentredInTheirFrames(overview, deviceScaleFactor, deviceScaleFactor), JSON.stringify(overview));
    report.check('room: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
    await context.close();
  }
}

function recordMouseUpsAfterThePage() {
  window.interimMouseUps = 0;
  window.addEventListener('mouseup', () => { window.interimMouseUps += 1; }, true);
}

function pressAndReleaseInTheMiddleOf(page, id) {
  return page.evaluate(id => {
    const canvas = document.getElementById(id);
    const box    = canvas.getBoundingClientRect();
    const where  = { bubbles: true, cancelable: true, button: 0, clientX: box.x + box.width / 2, clientY: box.y + box.height / 2 };
    canvas.dispatchEvent(new MouseEvent('mousedown', where));
    canvas.dispatchEvent(new MouseEvent('mouseup', where));
    canvas.dispatchEvent(new MouseEvent('click', where));
    return { focused: Module.roomFocused(), locks: window.interimPointerLockRequests.slice(), mouseUps: window.interimMouseUps };
  }, id);
}

async function testRoomPageFocusingClickOnlyFocuses(report, browser, origin) {
  if (!roomResourcesPresent()) {
    report.log('SKIP room: the click that focuses an Alto only focuses it (no Alto I or Alto II PROMs, music.dsk or xmsmall.dsk in ' + RESOURCES + '/restricted)');
    return;
  }
  const { context, page, log } = await openRoom(browser, origin, MUSIC_XMSMALL_ROOM, [], [recordPointerLockRequests]);
  await roomStatusOnceSettled(page);
  await page.evaluate(recordMouseUpsAfterThePage);
  const focusing = await pressAndReleaseInTheMiddleOf(page, 'altoScreen1');
  report.check('room: the click that focuses an Alto only focuses it, even when its click lands on the focused screen: no pointer lock, and its release does not reach the Alto',
        focusing.focused === 1 && focusing.locks.length === 0 && focusing.mouseUps === 0, JSON.stringify(focusing));
  const locking = await pressAndReleaseInTheMiddleOf(page, 'altoScreen1');
  report.check('room: the next click on the focused Alto locks the pointer to its screen, and its release reaches the Alto',
        locking.focused === 1 && JSON.stringify(locking.locks) === '["altoScreen1"]' && locking.mouseUps === 1, JSON.stringify(locking));
  report.check('room: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function recordTouchesSentToTheAltos() {
  window.interimTouches = [];
  const post = Worker.prototype.postMessage;
  Worker.prototype.postMessage = function(message, ...transfer) {
    if (message.kind.startsWith('touch') || message.kind.startsWith('mouse')) {
      window.interimTouches.push(message.kind + (message.button === undefined ? '' : ' ' + message.button));
    }
    return post.call(this, message, ...transfer);
  };
}

async function roomLaidOutWithItsSpeed(page) {
  await page.waitForFunction(() => document.getElementById('roomSpeed').textContent !== '', null, { timeout: SPEED_TIMEOUT_MILLIS }).catch(() => null);
  await page.evaluate(() => new Promise(resolve => requestAnimationFrame(() => requestAnimationFrame(resolve))));
}

async function testRoomPageTakesAFingerAsATrackpad(report, browser, origin) {
  if (!roomResourcesPresent()) {
    report.log('SKIP room: a finger moves the cursor of the focused Alto (no Alto I or Alto II PROMs, music.dsk or xmsmall.dsk in ' + RESOURCES + '/restricted)');
    return;
  }
  const { context, page, log } = await openRoom(browser, origin, MUSIC_XMSMALL_ROOM, [], [recordPointerLockRequests, recordTouchesSentToTheAltos], IPHONE_15_PORTRAIT);
  await roomStatusOnceSettled(page);
  await page.waitForFunction(cycles => Module.roomCycles(1) > cycles || window.interimHalts.length > 0, EXECUTIVE_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS }).catch(() => null);
  const touch = await touchScreenOf(page);
  const overviewButtons = await shownMouseButtons(page);
  await touch.tap(middleOfBox((await roomScreenBoxes(page))[1]));
  await page.waitForFunction(() => Module.roomFocused() === 1, null, { timeout: STATUS_TIMEOUT_MILLIS }).catch(() => null);
  const focused = await page.evaluate(() => ({ focused: Module.roomFocused(), touches: window.interimTouches.slice() }));
  report.check('room: on a phone the tap that focuses an Alto of the overview only focuses it: it does not click on the Alto', focused.focused === 1 && focused.touches.length === 0, JSON.stringify(focused));
  await roomLaidOutWithItsSpeed(page);
  const buttons = await shownMouseButtons(page);
  const boxes   = await roomScreenBoxes(page);
  const screen  = boxes[1];
  report.check('room: on a phone the buttons RED, YELLOW and BLUE show below the Altos, in view, disabled in the overview and enabled once an Alto is focused',
        areMouseButtonsInReach(buttons, screen, IPHONE_15_PORTRAIT.viewport) && areInViewWithNoScrolling(buttons, IPHONE_15_PORTRAIT.viewport) && overviewButtons.length === 3 && overviewButtons.every(button => button.disabled) && buttons.every(button => !button.disabled), JSON.stringify({ overviewButtons, buttons }));
  const steps  = dragStepsAboveThePrompt(screen);
  const before = await inkBox(page, 'altoScreen1', ABOVE_PROMPT);
  await touch.drag(middleOfBox(screen), DRAG_STEP, steps);
  await touch.tap(middleOfBox(screen));
  await page.waitForTimeout(CURSOR_MOVE_MILLIS);
  const after  = await inkBox(page, 'altoScreen1', ABOVE_PROMPT);
  const place  = draggedTo(screen, steps);
  report.check('room: on a phone a finger dragged over the focused Alto moves its cursor as far over the screen as the finger goes', before === null && isCursorAt(after, place), JSON.stringify({ before, after, place }));
  const tapped = await page.evaluate(() => ({ touches: window.interimTouches.slice(-2), locks: window.interimPointerLockRequests, keyboard: document.activeElement.id }));
  report.check('room: on a phone a tap on the focused Alto goes to it, which takes the keyboard, and does not lock the pointer', JSON.stringify(tapped) === JSON.stringify({ touches: ['touchBegan', 'touchEnded'], locks: [], keyboard: 'roomScreens' }), JSON.stringify(tapped));
  for (const button of buttons) {
    await touch.tap(middleOfBox(button));
  }
  const pressed = await page.evaluate(() => window.interimTouches.slice(-6));
  report.check('room: on a phone the buttons RED, YELLOW and BLUE press and release those of the focused Alto',
        pressed.join(', ') === 'mouseDown 0, mouseUp 0, mouseDown 1, mouseUp 1, mouseDown 2, mouseUp 2', JSON.stringify(pressed));
  await touch.tap(middleOfBox(boxes[0]));
  const moved = await page.waitForFunction(() => Module.roomFocused() === 0, null, { timeout: STATUS_TIMEOUT_MILLIS }).then(() => true, () => false);
  report.check('room: on a phone a tap on the thumbnail of the other Alto moves the focus to it', moved, moved);
  report.check('room: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testRoomPageRunsEachAltoInAWebWorkerOfItsOwn(report, browser, origin) {
  if (!roomResourcesPresent()) {
    report.log('SKIP room: each Alto of the music-xmsmall room runs in a Web Worker of its own (no Alto I or Alto II PROMs, music.dsk or xmsmall.dsk in ' + RESOURCES + '/restricted)');
    return;
  }
  const { context, page, log } = await openRoom(browser, origin);
  const status  = await roomStatusOnceSettled(page);
  const workers = page.workers().map(worker => new URL(worker.url()).pathname);
  report.check('room: the page runs each Alto of a room with no cable in a Web Worker of its own, two for music-xmsmall, and starts them', status === 'Running.' && workers.length === 2 && workers.every(worker => worker.endsWith('/room-worker.js')),
        JSON.stringify({ status, workers }));
  const before = await roomCycles(page);
  await page.waitForTimeout(ROOM_RUNNING_MILLIS);
  const after  = await roomCycles(page);
  const drawn  = await page.evaluate(() => Array.from(document.querySelectorAll('#roomScreens canvas')).map(canvas => !canvas.classList.contains('splash')));
  report.check('room: the page draws the frames its Workers send on each Alto\'s canvas, and counts the cycles they run', after[0] > before[0] && after[1] > before[1] && drawn.every(Boolean), JSON.stringify({ before, after, drawn }));
  report.check('room: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function blackPointsOf(page, id, rows) {
  return page.evaluate(([id, top, bottom]) => {
    const data = document.getElementById(id).getContext('2d').getImageData(0, top, 606, bottom - top).data;
    let black = 0;
    for (let i = 0; i < data.length; i += 4) {
      black += data[i] === 0 ? 1 : 0;
    }
    return black;
  }, [id, rows.top, rows.bottom]);
}

async function testRoomPageTypesOnTheFocusedAlto(report, browser, origin) {
  if (!roomResourcesPresent()) {
    report.log('SKIP room: a ? typed on the focused Alto reaches it (no Alto I or Alto II PROMs, music.dsk or xmsmall.dsk in ' + RESOURCES + '/restricted)');
    return;
  }
  const { context, page, log } = await openRoom(browser, origin);
  await roomStatusOnceSettled(page);
  await page.waitForFunction(cycles => Module.roomCycles(1) > cycles || window.interimHalts.length > 0, EXECUTIVE_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS }).catch(() => null);
  const second = middleOfBox((await roomScreenBoxes(page))[1]);
  await page.mouse.click(second.x, second.y);
  const before = await blackPointsOf(page, 'altoScreen1', ABOVE_PROMPT);
  await typeShifted(page, 'Slash');
  await page.waitForTimeout(ANSWER_MILLIS);
  const after = await blackPointsOf(page, 'altoScreen1', ABOVE_PROMPT);
  report.check('room: a ? typed on the focused Alto II of the room reaches its Executive, which answers on its screen', before === 0 && after > 0, JSON.stringify({ before, after }));
  report.check('room: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function shownRoomRun() {
  const panel  = document.getElementById('roomCommands');
  const select = document.getElementById('roomCommand');
  const button = document.getElementById('roomTypeCommand');
  const help   = document.getElementById('roomHelp');
  return {
    description: document.getElementById('roomDescription') === null ? null : document.getElementById('roomDescription').textContent,
    help:        help === null ? null : help.textContent,
    helpCodes:   help === null ? [] : Array.from(help.querySelectorAll('code')).map(code => code.textContent),
    commands:    panel !== null && !panel.hidden,
    label:       panel === null || document.getElementById('roomCommandLabel').hidden ? null : document.getElementById('roomCommandLabel').textContent,
    choices:     select === null || select.hidden ? null : Array.from(select.options).map(option => option.textContent),
    button:      button === null ? null : button.textContent,
    disabled:    button === null ? null : button.disabled
  };
}

function committedRun(file) {
  return JSON.parse(fs.readFileSync(path.join(buildDir, 'app', 'runs', file), 'utf8'));
}

function roomRunShown(run) {
  return { description: run.description, help: run.help.replace(/`/g, ''), helpCodes: (run.help.match(/`[^`]*`/g) || []).map(code => code.slice(1, -1)),
           commands: true, label: null, choices: run.commands.map(command => command.label), button: 'Type ' + run.commands[0].text, disabled: false };
}

async function testRoomPageOffersTheRunOfTheFocusedAlto(report, browser, origin) {
  if (!roomResourcesPresent()) {
    report.log('SKIP room: the page offers the description, help and commands of the focused Alto\'s run (no Alto I or Alto II PROMs, music.dsk or xmsmall.dsk in ' + RESOURCES + '/restricted)');
    return;
  }
  const { context, page, log } = await openRoom(browser, origin);
  await roomStatusOnceSettled(page);
  const overview = await page.evaluate(shownRoomRun);
  report.check('room: the overview offers no run\'s description, help or commands', overview.commands === false && overview.description === '' && overview.help === '', JSON.stringify(overview));
  const boxes = await roomScreenBoxes(page);
  const second = middleOfBox(boxes[1]);
  await page.mouse.click(second.x, second.y);
  const xmsmall = await page.evaluate(shownRoomRun);
  report.check('room: the focused Alto II offers its run\'s description, its help with the commands in monospace, and its commands to choose from by label with a button Type showing the text of the first, enabled as the room runs, as alto.html does',
        JSON.stringify(xmsmall) === JSON.stringify(roomRunShown(committedRun('xmsmall.json'))), JSON.stringify(xmsmall));
  const thumbnail = middleOfBox((await roomScreenBoxes(page))[0]);
  await page.mouse.click(thumbnail.x, thumbnail.y);
  const music = await page.evaluate(shownRoomRun);
  report.check('room: focusing the other Alto offers its run\'s instead', JSON.stringify(music) === JSON.stringify(roomRunShown(committedRun('music.json'))), JSON.stringify(music));
  await page.selectOption('#roomCommand', { index: 1 });
  const chosen = await page.evaluate(shownRoomRun);
  report.check('room: choosing another command shows its text in the button Type', chosen.button === 'Type ' + committedRun('music.json').commands[1].text, JSON.stringify(chosen));
  await page.click('#roomOverview');
  const back = await page.evaluate(shownRoomRun);
  report.check('room: back in the overview the page offers no run\'s commands again', back.commands === false && back.description === '' && back.help === '', JSON.stringify(back));
  report.check('room: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function recordPastesToTheWorkers() {
  window.interimPastes = [];
  const NativeWorker = window.Worker;
  let made = 0;
  window.Worker = class extends NativeWorker {
    constructor(...options) {
      super(...options);
      this.interimIndex = made++;
    }
    postMessage(message, ...transfer) {
      if (message && message.kind === 'paste') {
        window.interimPastes.push({ worker: this.interimIndex, text: message.text });
      }
      return super.postMessage(message, ...transfer);
    }
  };
}

async function testRoomPageTypesTheCommandOnTheFocusedAltoOnly(report, browser, origin) {
  if (!roomResourcesPresent()) {
    report.log('SKIP room: the button Type types the command on the focused Alto only (no Alto I or Alto II PROMs, music.dsk or xmsmall.dsk in ' + RESOURCES + '/restricted)');
    return;
  }
  const listing = Object.assign(committedRun('xmsmall.json'), { commands: [{ label: 'List the files', text: '?' }] });
  const { context, page, log } = await openRoom(browser, origin, MUSIC_XMSMALL_ROOM, [['**/runs/xmsmall.json', servedRun(listing)]], [recordPastesToTheWorkers]);
  await roomStatusOnceSettled(page);
  await page.waitForFunction(cycles => Module.roomCycles(1) > cycles || window.interimHalts.length > 0, EXECUTIVE_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS }).catch(() => null);
  const second = middleOfBox((await roomScreenBoxes(page))[1]);
  await page.mouse.click(second.x, second.y);
  const before = await blackPointsOf(page, 'altoScreen1', ABOVE_PROMPT);
  await page.click('#roomTypeCommand');
  await page.waitForTimeout(ANSWER_MILLIS);
  const after   = await blackPointsOf(page, 'altoScreen1', ABOVE_PROMPT);
  const pastes  = await page.evaluate(() => window.interimPastes);
  const focused = await page.evaluate(() => document.activeElement.id);
  report.check('room: the button Type types the command and RETURN on the focused Alto II only, through its Worker, as a paste, and gives the room back the keyboard: its Executive answers ?',
        before === 0 && after > 0 && JSON.stringify(pastes) === JSON.stringify([{ worker: 1, text: '?\r' }]) && focused === 'roomScreens', JSON.stringify({ before, after, pastes, focused }));
  report.check('room: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testRoomPageHearsTheFocusedAltoOnly(report, browser, origin) {
  if (!roomResourcesPresent()) {
    report.log('SKIP room: the page hears the focused Alto only (no Alto I or Alto II PROMs, music.dsk or xmsmall.dsk in ' + RESOURCES + '/restricted)');
    return;
  }
  const { context, page, log } = await openRoom(browser, origin);
  await roomStatusOnceSettled(page);
  const music = middleOfBox((await roomScreenBoxes(page))[0]);
  await page.mouse.click(music.x, music.y);
  await page.mouse.click(music.x, music.y);
  for (const step of MUSIC_STEPS) {
    await page.waitForFunction(cycles => Module.roomCycles(0) > cycles || window.interimHalts.length > 0, step.cycle, { timeout: ST80_TIMEOUT_MILLIS }).catch(() => null);
    if (step.shifted) {
      await typeShifted(page, step.shifted);
    }
    await typeOnTheAlto(page, step.keys);
  }
  await page.waitForFunction(cycles => (window.interimSoundSamples[0] || 0) > 0 || Module.roomCycles(0) > cycles || window.interimHalts.length > 0, MUSIC_SILENCE_CYCLE, { timeout: ST80_TIMEOUT_MILLIS }).catch(() => null);
  const heard = await page.evaluate(() => ({ samples: window.interimSoundSamples, cycles: Module.roomCycles(0), halts: window.interimHalts }));
  report.check('room: the music Alto I focused plays what its help says, and the page hears its samples, sent by its Worker, and none of the other Alto\'s',
        (heard.samples[0] || 0) > 0 && heard.samples[1] === undefined && heard.halts.length === 0, JSON.stringify(heard));
  report.check('room: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const SMALLTALKS_ROOM = '?room=rooms/smalltalks.json';

const ROOM_WARM_UP_MILLIS = 10000;

const ROOM_SPEED_MILLIS = 10000;

function roomRunsPresent(file) {
  const room = JSON.parse(fs.readFileSync(path.join(buildDir, 'app', 'rooms', file), 'utf8'));
  return room.machines.every(machine => {
    const run = JSON.parse(fs.readFileSync(path.join(buildDir, 'app', 'runs', machine.run + '.json'), 'utf8'));
    return fs.existsSync(path.join(RESOURCES, 'restricted', run.drive0));
  }) && altoIResourcesPresent() && resourcesPresent();
}

async function testRoomPageRunsEveryAltoAtRealTime(report, browser, origin) {
  if (!roomRunsPresent('smalltalks.json')) {
    report.log('SKIP room: every Alto of the smalltalks room runs at real time (a pack or PROM of its runs is missing in ' + RESOURCES + '/restricted)');
    return;
  }
  const { context, page, log } = await openRoom(browser, origin, SMALLTALKS_ROOM);
  await roomStatusOnceSettled(page);
  await page.waitForTimeout(ROOM_WARM_UP_MILLIS);
  const before = { at: Date.now(), cycles: await roomCycles(page) };
  await page.waitForTimeout(ROOM_SPEED_MILLIS);
  const after  = { at: Date.now(), cycles: await roomCycles(page) };
  const speeds = after.cycles.map((cycles, machine) => Math.round((cycles - before.cycles[machine]) / ((after.at - before.at) / 1000) / REAL_CYCLES_PER_SECOND * 100) / 100);
  report.check('room: each of the three Altos of the smalltalks room, each in its Worker, runs ' + REAL_TIME_RATIOS.pace + ', ' + REAL_TIME_RATIOS.lowest + '..' + REAL_TIME_RATIOS.highest + '× an Alto\'s 5.88 M cycles/s, as one Alto alone does',
        speeds.length === 3 && speeds.every(speed => speed >= REAL_TIME_RATIOS.lowest && speed <= REAL_TIME_RATIOS.highest), JSON.stringify(speeds));
  report.check('room: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const TWO_STATIONS_ROOM = '?room=rooms/two-stations.json';

const CABLE_EXECUTIVE_CYCLE = 80000000;

const CABLE_TIMEOUT_MILLIS = 600000;

const CABLE_STEPS = { deleted: 30000000, ftp: 90000000, connected: 100000000, asked: 50000000, retrieved: 100000000 };

const TYPE_TEXT_LINES = { user: 270, server: 144, rows: 12 };

function pasteOnTheFocusedAlto(page, text) {
  return page.evaluate(text => {
    const data = new DataTransfer();
    data.setData('text/plain', text);
    document.getElementById('roomScreens').dispatchEvent(new ClipboardEvent('paste', { clipboardData: data, bubbles: true, cancelable: true }));
  }, text);
}

async function runOnFor(page, machine, cycles) {
  const from = (await roomCycles(page))[machine];
  await page.waitForFunction(([machine, until]) => Module.roomCycles(machine) >= until || window.interimHalts.length > 0, [machine, from + cycles], { timeout: CABLE_TIMEOUT_MILLIS });
}

async function focusTheRoomAlto(page, machine) {
  const box = (await roomScreenBoxes(page))[machine];
  const middle = middleOfBox(box);
  await page.mouse.click(middle.x, middle.y);
  await page.waitForTimeout(ANSWER_MILLIS);
}

function inkOfLine(page, id, top, rows) {
  return page.evaluate(([id, top, rows]) => Array.from(document.getElementById(id).getContext('2d').getImageData(0, top, 606, rows).data).filter((value, index) => index % 4 === 0).map(value => value === 0 ? 1 : 0).join(''),
                       [id, top, rows]);
}

async function testRoomPageRunsTheAltosOnItsCableInOneWorker(report, browser, origin) {
  if (!roomRunsPresent('two-stations.json')) {
    report.log('SKIP room: the Altos on the cable of the two-stations room run in one Worker in turns of one cycle (no PROMs or diag.dsk in ' + RESOURCES + '/restricted)');
    return;
  }
  const { context, page, log } = await openRoom(browser, origin, TWO_STATIONS_ROOM);
  const status  = await roomStatusOnceSettled(page);
  const workers = page.workers().map(worker => new URL(worker.url()).pathname);
  const before  = await roomCycles(page);
  const inStep  = await page.waitForFunction(cycles => Module.roomCycles(0) > cycles && Module.roomCycles(0) === Module.roomCycles(1), before[0], { timeout: STATUS_TIMEOUT_MILLIS }).then(() => true, () => false);
  const after   = await roomCycles(page);
  report.check('room: the page runs the two Altos on the cable of the two-stations room in one Web Worker, their lane, which steps them in turns of one cycle: the Worker posts the same cycles for both',
        status === 'Running.' && workers.length === 1 && inStep && after[0] > before[0], JSON.stringify({ status, workers, before, after, inStep }));
  report.check('room: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testRoomPageMovesAFileOverTheRoomsCable(report, browser, origin) {
  if (!roomRunsPresent('two-stations.json')) {
    report.log('SKIP room: FTP moves DIAG.CM over the cable of the two-stations room (no PROMs or diag.dsk in ' + RESOURCES + '/restricted)');
    return;
  }
  const { context, page, log } = await openRoom(browser, origin, TWO_STATIONS_ROOM);
  await roomStatusOnceSettled(page);
  await page.waitForFunction(cycles => Module.roomCycles(0) > cycles || window.interimHalts.length > 0, CABLE_EXECUTIVE_CYCLE, { timeout: CABLE_TIMEOUT_MILLIS });
  await focusTheRoomAlto(page, 0);
  await pasteOnTheFocusedAlto(page, 'Delete DIAG.CM\r');
  await runOnFor(page, 0, CABLE_STEPS.deleted);
  await pasteOnTheFocusedAlto(page, 'Ftp\r');
  await focusTheRoomAlto(page, 1);
  await pasteOnTheFocusedAlto(page, 'Ftp\r');
  await runOnFor(page, 0, CABLE_STEPS.ftp);
  await focusTheRoomAlto(page, 0);
  await pasteOnTheFocusedAlto(page, '102#\r');
  await runOnFor(page, 0, CABLE_STEPS.connected);
  await pasteOnTheFocusedAlto(page, 'Retrieve DIAG.CM\r');
  await runOnFor(page, 0, CABLE_STEPS.asked);
  await pasteOnTheFocusedAlto(page, '\r');
  await runOnFor(page, 0, CABLE_STEPS.retrieved);
  const user   = await inkOfLine(page, 'altoScreen0', TYPE_TEXT_LINES.user, TYPE_TEXT_LINES.rows);
  const server = await inkOfLine(page, 'altoScreen1', TYPE_TEXT_LINES.server, TYPE_TEXT_LINES.rows);
  await page.locator('#altoScreen0').screenshot({ path: path.join(buildDir, 'room-two-stations-101.png') });
  await page.locator('#altoScreen1').screenshot({ path: path.join(buildDir, 'room-two-stations-102.png') });
  await page.screenshot({ path: path.join(buildDir, 'room-two-stations.png') });
  const halts = await page.evaluate(() => window.interimHalts);
  report.check('room: on the two-stations room, with DIAG.CM deleted on station 101, Ftp on both, 102# and Retrieve DIAG.CM on 101, station 102 sends DIAG.CM over the room\'s cable: the line 101\'s FTP User counts it with is the line 102\'s FTP Server counts it with, ink for ink (Type Text...2659 bytes; screenshots room-two-stations-101.png, -102.png)',
        user.includes('1') && user === server && halts.length === 0, JSON.stringify({ userInk: user.split('1').length - 1, serverInk: server.split('1').length - 1, same: user === server, halts }));
  report.check('room: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testRoomPageRunsItsCableLaneAsOne(report, browser, origin) {
  if (!roomRunsPresent('two-stations.json')) {
    report.log('SKIP room: the speed of the two Altos on the cable of the two-stations room (no PROMs or diag.dsk in ' + RESOURCES + '/restricted)');
    return;
  }
  const { context, page, log } = await openRoom(browser, origin, TWO_STATIONS_ROOM);
  await roomStatusOnceSettled(page);
  await page.waitForTimeout(ROOM_WARM_UP_MILLIS);
  const before = { at: Date.now(), cycles: await roomCycles(page) };
  await page.waitForTimeout(ROOM_SPEED_MILLIS);
  const after  = { at: Date.now(), cycles: await roomCycles(page) };
  const speeds = after.cycles.map((cycles, machine) => Math.round((cycles - before.cycles[machine]) / ((after.at - before.at) / 1000) / REAL_CYCLES_PER_SECOND * 100) / 100);
  report.log('INFO room: the two Altos on the cable of the two-stations room, one Worker, turns of one cycle, run ' + speeds.join('× and ') + '× real time');
  report.check('room: the two Altos on the cable of the two-stations room run as one lane, at one speed', speeds.length === 2 && speeds[0] > 0 && speeds[0] === speeds[1], JSON.stringify(speeds));
  report.check('room: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

const NO_SUCH_RUN_ROOM = { name: 'Nowhere', machines: [{ run: 'xmsmall', label: 'Here' }, { run: 'nope', label: 'Nowhere' }] };

const TRIDENT_ROOM = { name: 'Trident room', machines: [{ run: 'trident', label: 'Trident' }] };

async function testRoomPageFetchesTheTridentPacksThatAreNotBlank(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP room: fetches the Trident packs of a run that are not blank (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const run    = { name: 'Trident', drive0: null, trident0: 'blank T-80', trident1: 'disks/trident/test.dsk80' };
  const routes = [['**/rooms/trident.json', servedRun(TRIDENT_ROOM)], ['**/runs/trident.json', servedRun(run)],
                  ['**/restricted/disks/trident/test.dsk80.gz', servedGzip(Buffer.alloc(T80_IMAGE_BYTES))]];
  const { context, page, log } = await openRoom(browser, origin, '?room=rooms/trident.json', routes);
  const status = await roomStatusOnceSettled(page);
  const packs  = log.requests.filter(request => request.includes('trident') && !request.endsWith('.json'));
  report.check('room: a room starts a run with Trident drives with the compressed image it fetches of each pack that is not blank', status === 'Running.' && JSON.stringify(packs) === '["/app/restricted/disks/trident/test.dsk80.gz"]', JSON.stringify({ status, packs }));
  report.check('room: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function testRoomPageSaysWhatIsWrongWithTheRoom(report, browser, origin) {
  const { context, page, log } = await openRoom(browser, origin, '?room=rooms/nowhere.json', [['**/rooms/nowhere.json', servedRun(NO_SUCH_RUN_ROOM)], WITHOUT_PROMS]);
  const status = await roomStatusOnceSettled(page);
  report.check('room: the page says why it cannot start a room that names a run with no run file, as Room refuses it',
        status !== null && status.startsWith('Not started: cannot fetch the run runs/nope.json'), JSON.stringify(status));
  const unreadable = await openRoom(browser, origin, '?room=rooms/broken.json', [['**/rooms/broken.json', route => route.fulfill({ status: 200, contentType: 'application/json', body: '{"name": "Broken", "machines": []}' })]]);
  const said = await roomStatusOnceSettled(unreadable.page);
  report.check('room: the page says what RoomJSON refuses in a room file', said !== null && said.startsWith('Not started: ') && said.includes('rooms/broken.json'), JSON.stringify(said));
  const none = await openRoom(browser, origin, '');
  const noRoom = await roomStatusOnceSettled(none.page);
  report.check('room: the page with no room says so', noRoom === 'No room: choose one in Runs….', JSON.stringify(noRoom));
  report.check('room: no page errors', log.errors.length === 0 && unreadable.log.errors.length === 0 && none.log.errors.length === 0, JSON.stringify(log.errors.concat(unreadable.log.errors, none.log.errors)));
  await Promise.all([context.close(), unreadable.context.close(), none.context.close()]);
}

function altoIResourcesPresent() {
  return ALTO_I_PROMS.every(prom => fs.existsSync(path.join(ALTO_I_PROMS_FOLDER, prom))) && fs.existsSync(path.join(ROM_FOLDER, 'ACSOURCE.NEW')) && fs.existsSync(MUSIC);
}

function resourcesPresent() {
  return promFiles().every(file => fs.existsSync(file)) && fs.existsSync(XMSMALL);
}

async function pointAt(page, x, y) {
  return page.evaluate(([x, y]) => Array.from(document.getElementById('altoScreen').getContext('2d').getImageData(x, y, 1, 1).data).join(','), [x, y]);
}

async function blackPoints(page, rows) {
  return page.evaluate(([top, bottom]) => {
    const data = document.getElementById('altoScreen').getContext('2d').getImageData(0, top, 606, bottom - top).data;
    let black = 0;
    for (let i = 0; i < data.length; i += 4) {
      black += data[i] === 0 ? 1 : 0;
    }
    return black;
  }, [rows.top, rows.bottom]);
}

async function typeShifted(page, key) {
  await page.keyboard.down('Shift');
  await page.keyboard.down(key);
  await page.waitForTimeout(KEY_HOLD_MILLIS);
  await page.keyboard.up(key);
  await page.keyboard.up('Shift');
}

async function testAppBootsXMSMALL(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: boots xmsmall.dsk (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin, [recordAudioContexts, [recordActivityPanel, ACTIVITY_SAMPLE_MILLIS]]);
  const started = Date.now();
  const executive = await page.waitForFunction(cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined, EXECUTIVE_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS }).then(() => true, () => false);
  const seconds = (Date.now() - started) / 1000;
  const cycles = await page.evaluate(() => Module.altoCycles());
  const halt = await page.evaluate(() => window.interimHalt);
  report.check('app: boots xmsmall.dsk by itself, with run=runs/xmsmall.json, from the restricted/contralto2 served next to the page, and runs it past cycle ' + EXECUTIVE_CYCLE + ', the Alto Executive, with no halt', executive && halt === undefined, JSON.stringify({ cycles, halt }));
  report.log('INFO app: ' + cycles + ' cycles in ' + seconds.toFixed(1) + ' s, ' + (cycles / seconds / 1e6).toFixed(2) + ' M cycles/s (an Alto runs 5.88 M)');
  const status = await page.textContent('#altoStatus');
  report.check('app: says it is running', status.startsWith('Running'), JSON.stringify(status));
  const run = await page.textContent('#altoRun');
  report.check('app: run=runs/xmsmall.json runs the Executive, with Smalltalk-76 a resume away', run === 'Executive and Smalltalk-76, resume xmsmall.boot (xmsmall), Alto II XM, 1K control RAM' && log.requests.includes('/app/runs/xmsmall.json'), JSON.stringify(run));
  const speed = await page.waitForFunction(pattern => new RegExp(pattern).test(document.getElementById('altoSpeed').textContent), SPEED_TEXT.source, { timeout: SPEED_TIMEOUT_MILLIS }).then(() => true, () => false);
  const speedText = await page.evaluate(() => { const element = document.getElementById('altoSpeed'); return element === null ? null : element.textContent; });
  report.check('app: shows its speed under the canvas, as "7.1 Mcycles/s · 1.21× real time · 8.3 ms/frame"', speed, JSON.stringify(speedText));
  await checkSpeedColourAgreesWithItsRatio(report, page);
  await checkActivityPanel(report, page);
  const cursorTip = await pointAt(page, 0, CURSOR_TOP);
  const middle = await pointAt(page, 303, 404);
  report.check('app: shows the cursor arrow, at Y 0, on the top scanline, its tip at 0,' + CURSOR_TOP + ', as the Alto does (manual 4.4): DVT sets YPOS to BIAS-Y, BIAS 177700 (AltoIICode3.mu, AltoConsts23.mu), at the beginning of vertical retrace (manual 4.2), with VBLANKPULSE as the last visible scanline ends (216339G sheet 7 a19d), and MRT adds 2 once a scanline, 34 times before the even field\'s first visible scanline, so YPOS reaches 0, row 0 of the cursor, on its first scanline (Interim 685c2bc 4 scanlines down)', cursorTip === BLACK, JSON.stringify({ cursorTip }));
  report.check('app: shows the middle of the screen white', middle === WHITE, middle);
  const banner = await blackPoints(page, BANNER);
  report.check('app: shows the Executive\'s banner', banner > 0, banner);
  await page.locator('#altoScreen').screenshot({ path: path.join(buildDir, 'xmsmall-screen.png') });
  await page.screenshot({ path: path.join(buildDir, 'xmsmall-page.png'), fullPage: true });
  const before = await blackPoints(page, ABOVE_PROMPT);
  await page.focus('#altoChoose1');
  await page.click('#altoScreen');
  await typeShifted(page, 'Slash');
  await page.waitForTimeout(ANSWER_MILLIS);
  const after = await blackPoints(page, ABOVE_PROMPT);
  report.check('app: the Executive answers a ? typed after clicking back on the canvas: it scrolls up and lists its files above the new prompt', before === 0 && after > 0, JSON.stringify({ before, after }));
  await page.locator('#altoScreen').screenshot({ path: path.join(buildDir, 'xmsmall-question.png') });
  const compiled = await page.evaluate(() => window.interimCompiledFunctions.length);
  report.check('app: compiles no JavaScript at run time with new Function, embind and emval included', compiled === 0, compiled);
  await checkAudio(report, page);
  await checkScriptsParseInJavaScriptCore(report, page);
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function typeShiftedWithinOneTask(page, code) {
  await page.evaluate(code => {
    const canvas = document.getElementById('altoScreen');
    const dispatch = (type, keyCode) => canvas.dispatchEvent(new KeyboardEvent(type, { code: keyCode, bubbles: true, cancelable: true }));
    dispatch('keydown', 'ShiftLeft');
    dispatch('keydown', code);
    dispatch('keyup', code);
    dispatch('keyup', 'ShiftLeft');
  }, code);
}

async function testAppAnswersAKeyTypedBetweenTwoFrames(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: answers a key typed between two frames (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin);
  await page.waitForFunction(cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined, EXECUTIVE_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS });
  const before = await blackPoints(page, ABOVE_PROMPT);
  await page.click('#altoScreen');
  await typeShiftedWithinOneTask(page, 'Slash');
  await page.waitForTimeout(ANSWER_MILLIS);
  const after = await blackPoints(page, ABOVE_PROMPT);
  report.check('app: the Executive answers a ? whose shift and slash go down and up between two frames, in one JavaScript task', before === 0 && after > 0, JSON.stringify({ before, after }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function typeKeys(page, keys) {
  for (const [code, shifted] of keys) {
    if (shifted) {
      await typeShifted(page, code);
    }
    else {
      await page.keyboard.down(code);
      await page.waitForTimeout(KEY_HOLD_MILLIS);
      await page.keyboard.up(code);
    }
  }
}

async function differingPoints(page, rows, expectedRows) {
  return page.evaluate(([rows, expectedRows]) => {
    const context  = document.getElementById('altoScreen').getContext('2d');
    const height   = rows.bottom - rows.top;
    const data     = context.getImageData(0, rows.top, 606, height).data;
    const expected = context.getImageData(0, expectedRows.top, 606, height).data;
    let differing = 0;
    for (let i = 0; i < data.length; i += 4) {
      differing += data[i] === expected[i] ? 0 : 1;
    }
    return differing;
  }, [rows, expectedRows]);
}

async function differingPointsOnceSettled(page, rows, expectedRows, timeoutMillis) {
  const start = Date.now();
  let differing = await differingPoints(page, rows, expectedRows);
  while (differing !== 0 && Date.now() - start < timeoutMillis) {
    await page.waitForTimeout(KEY_HOLD_MILLIS);
    differing = await differingPoints(page, rows, expectedRows);
  }
  return differing;
}

async function testAppTypesTheTextPastedWithTheShortcut(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: types a text pasted with Ctrl+V or Cmd+V (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin);
  await context.grantPermissions(['clipboard-read', 'clipboard-write'], { origin });
  await page.waitForFunction(cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined, EXECUTIVE_CYCLE, { timeout: EXECUTIVE_TIMEOUT_MILLIS });
  await page.focus('#altoChoose1');
  await page.click('#altoScreen');
  await typeKeys(page, PASTED_TEXT_KEYS);
  await page.waitForTimeout(ANSWER_MILLIS);
  const typed = await blackPoints(page, PASTED_LINES);
  await page.evaluate(text => navigator.clipboard.writeText(text), PASTED_TEXT);
  await page.keyboard.press('ControlOrMeta+V');
  const differing = await differingPointsOnceSettled(page, PASTED_LINES, TYPED_LINES, PASTE_TIMEOUT_MILLIS);
  const pasted = await blackPoints(page, PASTED_LINES);
  await page.locator('#altoScreen').screenshot({ path: path.join(buildDir, 'xmsmall-pasted.png') });
  report.check('app: the Executive takes a line pasted with ' + (process.platform === 'darwin' ? 'Cmd+V' : 'Ctrl+V') + ' after clicking back on the canvas as it takes the line typed key by key before it: the two commands and answers show alike, shift, upper case, symbols and RETURN, no V and no CTRL', typed > 0 && pasted > 0 && differing === 0, JSON.stringify({ typed, pasted, differing }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

async function shownSpeed(page) {
  return page.evaluate(pattern => {
    const element = document.getElementById('altoSpeed');
    const ratio   = element.textContent.match(new RegExp(pattern));
    return { text: element.textContent, ratio: ratio === null ? null : Number(ratio[1]), colour: getComputedStyle(element).color };
  }, SHOWN_RATIO.source);
}

async function checkSpeedColourAgreesWithItsRatio(report, page) {
  const shown = await shownSpeed(page);
  report.check('app: shows its speed in red only when the ratio it shows is below 1.00× real time', shown.ratio !== null && (shown.colour === LIGHT_RED) === (shown.ratio < 1), JSON.stringify(shown));
}

async function testAppShowsItsSpeedInRedBelowRealTime(report, browser, origin) {
  if (!resourcesPresent()) {
    report.log('SKIP app: shows its speed in red below real time (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin, [[refreshAt, SLOW_DISPLAY_HERTZ]]);
  await page.waitForFunction(pattern => new RegExp(pattern).test(document.getElementById('altoSpeed').textContent), SPEED_TEXT.source, { timeout: SLOW_SPEED_TIMEOUT_MILLIS }).catch(() => null);
  const shown = await shownSpeed(page);
  report.check('app: shows its speed in red when it runs below real time, as on a ' + SLOW_DISPLAY_HERTZ + ' Hz display, where a frame runs at most 50 ms of cycles', shown.ratio !== null && shown.ratio < 1 && shown.colour === LIGHT_RED, JSON.stringify(shown));
  await page.screenshot({ path: path.join(buildDir, 'speed-red.png'), fullPage: true });
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function refreshAt(hertz) {
  const refreshMillis = 1000 / hertz;
  window.requestAnimationFrame = callback => {
    const nowMillis = performance.now();
    setTimeout(() => callback(performance.now()), (Math.floor(nowMillis / refreshMillis) + 1) * refreshMillis - nowMillis);
  };
}

async function cyclesPerSecond(page, millis) {
  return page.evaluate(async millis => {
    const startCycles = Module.altoCycles();
    const startMillis = performance.now();
    await new Promise(resolve => setTimeout(resolve, millis));
    return (Module.altoCycles() - startCycles) * 1000 / (performance.now() - startMillis);
  }, millis);
}

async function testAppRunsAtRealTime(report, browser, origin, hertz) {
  if (!resourcesPresent()) {
    report.log('SKIP app: runs xmsmall.dsk ' + REAL_TIME_RATIOS.pace + ' on a ' + hertz + ' Hz display (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
    return;
  }
  const { context, page, log } = await openApp(browser, origin, hertz === BROWSER_REFRESH_RATE ? [] : [[refreshAt, hertz]]);
  await page.waitForTimeout(REAL_TIME_WARM_UP_MILLIS);
  const ratio = await cyclesPerSecond(page, REAL_TIME_MEASURE_MILLIS) / REAL_CYCLES_PER_SECOND;
  const halt = await page.evaluate(() => window.interimHalt);
  report.check('app: runs xmsmall.dsk ' + REAL_TIME_RATIOS.pace + ' on a ' + hertz + ' Hz display, ' + REAL_TIME_RATIOS.lowest + '..' + REAL_TIME_RATIOS.highest + '× an Alto\'s 5.88 M cycles/s, with no halt',
        ratio >= REAL_TIME_RATIOS.lowest && ratio <= REAL_TIME_RATIOS.highest && halt === undefined, JSON.stringify({ ratio: Number(ratio.toFixed(3)), halt }));
  report.check('app: no page errors', log.errors.length === 0, JSON.stringify(log.errors));
  await context.close();
}

function javaScriptCoreAvailable() {
  return spawnSync(JSC, ['-e', '0']).status === 0;
}

async function scriptsThePageCompiled(page) {
  return page.evaluate(() => {
    const inlineScripts = Array.from(document.querySelectorAll('script:not([src])')).map(script => script.textContent);
    const handlers = Array.from(document.querySelectorAll('*')).flatMap(element => Array.from(element.attributes))
      .filter(attribute => attribute.name.startsWith('on')).map(attribute => '(function (event) {\n' + attribute.value + '\n})');
    const functions = window.interimCompiledFunctions.map(compiled => '(function anonymous(' + compiled.parameters + '\n) {\n' + compiled.body + '\n})');
    return inlineScripts.concat(handlers, functions);
  });
}

function javaScriptCoreSyntaxErrors(scripts) {
  const folder = fs.mkdtempSync(path.join(os.tmpdir(), 'interim-jsc-'));
  const errors = scripts.map((script, index) => {
    const file = path.join(folder, index + '.js');
    fs.writeFileSync(file, script);
    const result = spawnSync(JSC, ['-e', 'checkSyntax(' + JSON.stringify(file) + ')'], { encoding: 'utf8' });
    return result.status === 0 ? null : (result.stdout + result.stderr).split('\n')[0] + ' in ' + JSON.stringify(script.substring(0, 200));
  }).filter(error => error !== null);
  fs.rmSync(folder, { recursive: true });
  return errors;
}

async function checkScriptsParseInJavaScriptCore(report, page) {
  if (!javaScriptCoreAvailable()) {
    report.log('SKIP app: every script the page compiled parses in JavaScriptCore, Safari\'s engine (no ' + JSC + '; set JSC_EXECUTABLE)');
    return;
  }
  const scripts = (await scriptsThePageCompiled(page)).concat([fs.readFileSync(path.join(buildDir, 'app', 'InterimAppEmscripten.js'), 'utf8')]);
  const errors = javaScriptCoreSyntaxErrors(scripts);
  report.check('app: every script the page compiled (' + scripts.length + ') parses in JavaScriptCore, Safari\'s engine', errors.length === 0, JSON.stringify(errors));
}

async function waitInWebKit(webKit, expression, timeoutMillis) {
  const start = Date.now();
  while (!(await webKit.evaluate(expression))) {
    if (Date.now() - start > timeoutMillis) {
      return false;
    }
    await new Promise(resolve => setTimeout(resolve, 100));
  }
  return true;
}

async function testAppInWebKit(report, origin) {
  const missing = WebKitDriver.missing();
  if (missing !== null) {
    report.log('SKIP webkit: the page runs in WebKit, Safari\'s engine, with no errors and no JavaScript compiled at run time (' + missing + ')');
    return;
  }
  const webKit = await WebKitDriver.start();
  try {
    await checkAppInWebKit(report, webKit, origin);
  }
  finally {
    await webKit.quit();
  }
}

async function checkAppInWebKit(report, webKit, origin) {
  const boots = resourcesPresent();
  await webKit.goTo(origin + WEBKIT_PAGE + XMSMALL_RUN);
  const started = await waitInWebKit(webKit, 'window.interimReady === true', PROGRAM_TIMEOUT_MILLIS);
  report.check('webkit: the page starts in WebKit, Safari\'s engine', started, started);
  if (boots && started) {
    const past      = 'Module.altoCycles() > ' + EXECUTIVE_CYCLE + ' || window.interimHalt !== undefined';
    const executive = await waitInWebKit(webKit, past, EXECUTIVE_TIMEOUT_MILLIS);
    const state     = await webKit.evaluate('{ cycles: Module.altoCycles(), halt: window.interimHalt === undefined ? null : window.interimHalt }');
    report.check('webkit: runs xmsmall.dsk past cycle ' + EXECUTIVE_CYCLE + ', the Alto Executive, with no halt', executive && state.halt === null, JSON.stringify(state));
  }
  if (!boots) {
    report.log('SKIP webkit: boots xmsmall.dsk (no PROMs or xmsmall.dsk in ' + RESOURCES + '/restricted/contralto2)');
  }
  const errors = await webKit.evaluate('window.interimErrors');
  report.check('webkit: no page errors', errors.length === 0, JSON.stringify(errors));
  const compiled = await webKit.evaluate('window.interimCompiled');
  report.check('webkit: the page compiles no JavaScript at run time, with new Function, eval or a string timer: all of it is in its files', compiled.length === 0, JSON.stringify(compiled));
}

function launchOptions() {
  return process.env.CHROMIUM_EXECUTABLE ? { executablePath: process.env.CHROMIUM_EXECUTABLE } : {};
}

function longChecks(browser, origin) {
  return [
    report => testAppRunsSmalltalk80WithThe3KControlRAM(report, browser, origin),
    ...SMALLTALK_80_RUNS.concat([ST80SRC_SNAPSHOT]).map(smalltalk80 => report => testAppRunsSmalltalk80OfTheRun(report, browser, origin, smalltalk80)),
    report => testAppPlaysTheMusicRunAsItsHelpSays(report, browser, origin),
    report => testRoomPageHearsTheFocusedAltoOnly(report, browser, origin),
    report => testRoomPageMovesAFileOverTheRoomsCable(report, browser, origin),
    report => testAppRunsSpruceWithItsTridentPack(report, browser, origin)
  ];
}

function independentChecks(browser, origin, long) {
  return [
    report => testUnitTests(report, browser, origin),
    ...PROGRAM_TESTS.map(name => report => runProgramTest(report, browser, origin, name)),
    report => testAppShowsTheScreenAndTheBanner(report, browser, origin),
    report => testAppSaysItCannotFetchThePROMs(report, browser, origin),
    report => testAppShowsTheSplashWhileItLoads(report, browser, origin),
    report => testAppHidesTheSplashOnTheFirstFrame(report, browser, origin),
    report => testAppSaysItCannotFetchTheDispatchPROM(report, browser, origin),
    report => testAppSaysItCannotFetchTheAltoIPROMs(report, browser, origin),
    report => testAppBootsARunOfTheAltoI(report, browser, origin),
    report => testTheMusicRunIsAnAltoIAndSaysWhatToType(report),
    report => testTheAnimationRunIsAnAltoIAndSaysWhatToType(report),
    report => testAppShowsThePackOfEachDrive(report, browser, origin),
    report => testAppGroupsItsControls(report, browser, origin),
    report => testAppFitsTheScreenInAPhoneWindow(report, browser, origin),
    report => testAppShowsTheScreenAtItsFullSizeOnTheDesktop(report, browser, origin),
    report => testAppKeepsTheMastheadInViewWhenTheAltoTakesTheKeyboard(report, browser, origin),
    report => testAppShowsAOneLineMastheadOnAPhone(report, browser, origin),
    report => testAppShowsTheWholeRunNameOnTheDesktop(report, browser, origin),
    report => testAppFoldsTheHelpOfTheRunOnAPhone(report, browser, origin),
    report => testAppShowsTheHelpOfTheRunUnfoldedOnTheDesktop(report, browser, origin),
    report => testEveryPageGivesAPhoneTouchSizedControls(report, browser, origin),
    report => testAppAlwaysShowsTheMouseHelp(report, browser, origin),
    report => testAppShowsATouchScreenHowAFingerIsTheMouse(report, browser, origin),
    report => testAppTakesAFingerAsATrackpad(report, browser, origin),
    report => testAppShowsTheMouseButtonsOnATouchScreen(report, browser, origin),
    report => testAppShowsNoMouseButtonsOnTheDesktop(report, browser, origin),
    report => testAppHoldsAMouseButtonWhileAnotherFingerDrags(report, browser, origin),
    report => testAppDisablesTheDrivesUntilTheRuntimeIsReady(report, browser, origin),
    report => testAppLocksThePointerOnTheCanvas(report, browser, origin),
    report => testAppShowsAnIdleActivityPanel(report, browser, origin),
    report => testAppCannotDownloadAPackWithNoAltoRunning(report, browser, origin),
    report => testAppCannotTakeAScreenshotWithNoAltoRunning(report, browser, origin),
    report => testAppBootsXMSMALL(report, browser, origin),
    report => testAppAnswersAKeyTypedBetweenTwoFrames(report, browser, origin),
    report => testAppTypesTheTextPastedWithTheShortcut(report, browser, origin),
    report => testAppWithNoRunBootsNothing(report, browser, origin),
    report => testAppSaysItCannotFetchTheRun(report, browser, origin),
    report => testCommittedRunsSayWhatTheyAreAndWhatToDo(report),
    report => testCommittedRunsNameTheirScreenshots(report),
    report => testCommittedRunsFeatureAFew(report),
    report => testCommittedRunsMarkTheirCommands(report),
    report => testCommittedRunsGiveTheCommandsTheirHelpNames(report),
    report => testLauncherListsTheRuns(report, browser, origin),
    report => testLauncherListsTheRoomsBeforeTheRuns(report, browser, origin),
    report => testLauncherSaysWhatIsWrongWithARoom(report, browser, origin),
    report => testLauncherShowsTheDescriptionButNotTheHelpOfARun(report, browser, origin),
    report => testLauncherClampsTheTitleAndDescriptionOfACardToTwoLines(report, browser, origin),
    report => testLauncherShowsTheFeaturedRunsThenAll(report, browser, origin),
    report => testLauncherShowsEveryRunWhenNoneIsFeatured(report, browser, origin),
    report => testLauncherSaysWhatIsWrongWithAFeatured(report, browser, origin),
    report => testLauncherLeavesOutTheRunsOnTheUDPCable(report, browser, origin),
    report => testLauncherSaysWhatIsWrongWithARun(report, browser, origin),
    report => testLauncherShowsTheScreenshotOfARun(report, browser, origin),
    report => testLauncherShowsTheRunsAsAGridOfCards(report, browser, origin),
    report => testLauncherShowsTheCommandsOfARunInMonospace(report, browser, origin),
    report => testAppShowsTheCommandsOfTheRunInMonospace(report, browser, origin),
    report => testLauncherLinksToOpenRun(report, browser, origin),
    report => testLauncherShowsTheCredits(report, browser, origin),
    report => testLauncherShowsTheCreditsOnAPhone(report, browser, origin),
    report => testAppLinksToTheLauncher(report, browser, origin),
    report => testEveryPageLinksTheInterimIcons(report, browser, origin),
    report => testLauncherShowsTheSmalltalkDesktopDither(report, browser, origin),
    report => testAppShowsPlainBlackAroundTheAltoScreen(report, browser, origin),
    report => testEveryPageSmoothsItsImagesOnTheDesktop(report, browser, origin),
    report => testEveryPageKeepsItsTextsOffTheDesktop(report, browser, origin),
    report => testAppSaysWhatIsWrongWithARunFromTheUsersComputer(report, browser, origin),
    report => testAppSaysWhatIsWrongWithTheHostAddressOfARun(report, browser, origin),
    report => testAppShowsTheBackgroundColorOfARun(report, browser, origin),
    report => testAppShowsTheBackgroundImageOfARun(report, browser, origin),
    report => testAppSetsThePanelsApartFromABackgroundImage(report, browser, origin),
    report => testLauncherShowsTheBackgroundColorOfARunOnItsCard(report, browser, origin),
    report => testAppRefusesARunOnTheUDPCable(report, browser, origin),
    report => testAppStartsTheAltoWithItsWholeRun(report, browser, origin),
    report => testAppSaysWhatIsWrongWithARun(report, browser, origin),
    report => testAppShowsThePrinterOnlyForARunThatPrintsOnTheDover(report, browser, origin),
    report => testAppShowsEachPagePrintedInThePrinterPanel(report, browser, origin),
    report => testAppBootsTheRunOfTheURL(report, browser, origin),
    report => testAppShowsTheDescriptionAndHelpOfTheRun(report, browser, origin),
    report => testAppShowsTheCommandsOfTheRun(report, browser, origin),
    report => testAppTypesTheTextOfTheCommandChosen(report, browser, origin),
    report => testAppWrapsTheLongCommandsOfARun(report, browser, origin),
    report => testAppTypesTheCommandOnTheAlto(report, browser, origin),
    report => testAppIgnoresTheOldDiskParameters(report, browser, origin),
    report => testAppBootsARunWithAPackInDrive1(report, browser, origin),
    report => testAppSaysItBootsNothingWithNoPackInDrive0(report, browser, origin),
    report => testAppSaysItCannotFetchThePack(report, browser, origin),
    report => testAppConnectsATridentBoardForARunWithTridentDrives(report, browser, origin),
    report => testAppReadsWhichTridentPacksOfARunAreBlank(report, browser, origin),
    report => testAppSaysItCannotFetchATridentPack(report, browser, origin),
    report => testRoomPageFetchesTheTridentPacksThatAreNotBlank(report, browser, origin),
    report => testAppResetsTheAltoWhenADriveChanges(report, browser, origin),
    report => testAppBootsAPackFromTheUsersComputer(report, browser, origin),
    report => testAppDownloadsThePackOfADrive(report, browser, origin),
    report => testAppDownloadsAScreenshotNamedAfterTheRun(report, browser, origin),
    report => testAppOpensARunFromTheUsersComputer(report, browser, origin),
    ...long,
    report => testRoomPageStartsEveryAltoOfTheRoomInTheOverview(report, browser, origin),
    report => testRoomPageFocusesTheAltoClickedAndGoesBackToTheOverview(report, browser, origin),
    report => testRoomPageFocusingClickOnlyFocuses(report, browser, origin),
    report => testRoomPageTakesAFingerAsATrackpad(report, browser, origin),
    report => testRoomPageShowsTheScreensAtWholePixelsWhenTheirFramesAreLessThanATenthAboveThem(report, browser, origin),
    report => testRoomPageSaysWhatIsWrongWithTheRoom(report, browser, origin),
    report => testRoomPageRunsEachAltoInAWebWorkerOfItsOwn(report, browser, origin),
    report => testRoomPageTypesOnTheFocusedAlto(report, browser, origin),
    report => testRoomPageOffersTheRunOfTheFocusedAlto(report, browser, origin),
    report => testRoomPageTypesTheCommandOnTheFocusedAltoOnly(report, browser, origin),
    report => testRoomPageRunsTheAltosOnItsCableInOneWorker(report, browser, origin),
    report => testAppInWebKit(report, origin)
  ];
}

function speedChecks(browser, origin) {
  return [
    ...DISPLAY_REFRESH_RATES.map(hertz => report => testAppRunsAtRealTime(report, browser, origin, hertz)),
    report => testAppShowsItsSpeedInRedBelowRealTime(report, browser, origin),
    report => testRoomPageRunsEveryAltoAtRealTime(report, browser, origin),
    report => testRoomPageRunsItsCableLaneAsOne(report, browser, origin)
  ];
}

(async () => {
  const server   = await startServer();
  const origin   = 'http://127.0.0.1:' + server.address().port;
  const browser  = await chromium.launch(launchOptions());
  const write    = line => console.log(line);
  const long     = longChecks(browser, origin);
  const failures = await new ParallelChecks(CONCURRENT_CHECKS, write).run(independentChecks(browser, origin, long), long)
                 + await new ParallelChecks(1, write).run(speedChecks(browser, origin));
  await browser.close();
  server.close();
  console.log(failures === 0 ? 'ALL PASSED' : failures + ' FAILED');
  process.exit(failures === 0 ? 0 : 1);
})();
