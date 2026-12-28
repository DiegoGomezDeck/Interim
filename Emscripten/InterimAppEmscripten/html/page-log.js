function PageLog() {
  var version = fetch("help/shared/version.html").then(function(response) { return response.ok ? response.text() : ""; });

  function start() {
    var log = new Module.PageLog();
    version.then(function(text) {
      if (text !== "") {
        log.version(text);
      }
    }).catch(function() {});
    return log;
  }

  return { start: start };
}
