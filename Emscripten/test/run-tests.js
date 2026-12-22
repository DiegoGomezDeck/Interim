const { chromium } = require('playwright-core');
const http = require('http');
const fs = require('fs');
const path = require('path');
const { spawnSync } = require('child_process');
const { WebKitDriver } = require('./WebKitDriver');
const { ParallelChecks } = require('./ParallelChecks');

const buildDir = process.argv[2];
if (!buildDir) {
  console.error('usage: node test/run-tests.js <build dir>');
  process.exit(2);
}

const CONTENT_TYPES = { '.html': 'text/html', '.js': 'text/javascript', '.wasm': 'application/wasm', '.css': 'text/css' };

const RESOURCES_PATH = '/resources/';

const PAGE_RESOURCES_PATH = '/app/restricted/';

const WEBKIT_PAGE = '/app/webkit.html';

const CONCURRENT_CHECKS = Number(process.env.INTERIM_CONCURRENT_CHECKS) || 4;

const RESOURCES = process.env.INTERIM_RESOURCES || path.join(__dirname, '..', '..', 'resources');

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

function launchOptions() {
  return process.env.CHROMIUM_EXECUTABLE ? { executablePath: process.env.CHROMIUM_EXECUTABLE } : {};
}

function longChecks(browser, origin) {
  return [
  ];
}

function independentChecks(browser, origin, long) {
  return [
    ...long,
  ];
}

function speedChecks(browser, origin) {
  return [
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
