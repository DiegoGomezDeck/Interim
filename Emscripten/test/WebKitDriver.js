const http = require('http');
const fs = require('fs');
const net = require('net');
const { spawn, spawnSync } = require('child_process');

const WEBDRIVER   = process.env.WEBKIT_WEBDRIVER || 'WebKitWebDriver';
const MINIBROWSER = process.env.WEBKIT_MINIBROWSER || ['/usr/lib/x86_64-linux-gnu/webkit2gtk-4.1/MiniBrowser',
                                                       '/usr/lib/aarch64-linux-gnu/webkit2gtk-4.1/MiniBrowser',
                                                       '/usr/libexec/webkit2gtk-4.1/MiniBrowser'].find(file => fs.existsSync(file));
const XVFB        = 'Xvfb';

const STARTUP_TIMEOUT_MILLIS = 10000;

function runs(command, args) {
  return spawnSync(command, args).status === 0;
}

function freePort() {
  return new Promise(resolve => {
    const server = net.createServer();
    server.listen(0, '127.0.0.1', () => {
      const port = server.address().port;
      server.close(() => resolve(port));
    });
  });
}

function startDisplay() {
  return new Promise((resolve, reject) => {
    const xvfb = spawn(XVFB, ['-displayfd', '1', '-screen', '0', '1280x1024x24'], { stdio: ['ignore', 'pipe', 'ignore'] });
    xvfb.stdout.once('data', data => resolve({ process: xvfb, display: ':' + String(data).trim() }));
    xvfb.once('error', reject);
  });
}

class WebKitDriver {
  static missing() {
    if (MINIBROWSER === undefined) {
      return 'no MiniBrowser of WebKitGTK; set WEBKIT_MINIBROWSER';
    }
    if (!runs(WEBDRIVER, ['--help'])) {
      return 'no ' + WEBDRIVER + '; set WEBKIT_WEBDRIVER';
    }
    if (!process.env.DISPLAY && !runs('sh', ['-c', 'command -v ' + XVFB])) {
      return 'no DISPLAY and no ' + XVFB;
    }
    return null;
  }

  static async start() {
    const driver   = new WebKitDriver();
    const xvfb     = process.env.DISPLAY ? null : await startDisplay();
    const display  = xvfb === null ? process.env.DISPLAY : xvfb.display;
    driver._xvfb   = xvfb;
    driver._port   = await freePort();
    driver._server = spawn(WEBDRIVER, ['--port=' + driver._port], { stdio: 'ignore', env: { ...process.env, DISPLAY: display } });
    await driver._waitForTheServer();
    const options   = { binary: MINIBROWSER, args: ['--automation'] };
    const session   = await driver._request('POST', '/session', { capabilities: { alwaysMatch: { 'webkitgtk:browserOptions': options } } });
    driver._session = session.sessionId;
    return driver;
  }

  async _waitForTheServer() {
    const start = Date.now();
    while (Date.now() - start < STARTUP_TIMEOUT_MILLIS) {
      const ready = await this._request('GET', '/status').then(status => status.ready, () => false);
      if (ready) {
        return;
      }
      await new Promise(resolve => setTimeout(resolve, 100));
    }
    throw new Error(WEBDRIVER + ' did not start in ' + STARTUP_TIMEOUT_MILLIS + ' ms');
  }

  _request(method, path, body) {
    return new Promise((resolve, reject) => {
      const json    = body === undefined ? undefined : JSON.stringify(body);
      const headers = json === undefined ? {} : { 'Content-Type': 'application/json', 'Content-Length': Buffer.byteLength(json) };
      const request = http.request({ host: '127.0.0.1', port: this._port, method, path, headers }, response => {
        let text = '';
        response.setEncoding('utf8');
        response.on('data', chunk => text += chunk);
        response.on('end', () => {
          const value = JSON.parse(text).value;
          response.statusCode === 200 ? resolve(value) : reject(new Error(value.error + ': ' + value.message));
        });
      });
      request.on('error', reject);
      request.end(json);
    });
  }

  goTo(url) {
    return this._request('POST', '/session/' + this._session + '/url', { url });
  }

  evaluate(expression) {
    return this._request('POST', '/session/' + this._session + '/execute/sync', { script: 'return ' + expression, args: [] });
  }

  async quit() {
    await this._request('DELETE', '/session/' + this._session).catch(() => null);
    this._server.kill();
    if (this._xvfb !== null) {
      this._xvfb.process.kill();
    }
  }
}

module.exports = { WebKitDriver };
