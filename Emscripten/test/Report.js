class Report {
  constructor(write) {
    this.write    = write;
    this.failures = 0;
  }

  check(name, ok, got) {
    if (!ok) {
      this.failures++;
    }
    this.write((ok ? 'PASS ' : 'FAIL ') + name + ' (got ' + got + ')');
  }

  log(line) {
    this.write(line);
  }
}

module.exports = { Report };
