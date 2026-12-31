var Isolation = (function() {
  var WORKER    = "isolation-worker.js";
  var IS_PUBLIC = document.documentElement.hasAttribute("data-public");
  var IS_WEBKIT = navigator.vendor === "Apple Computer, Inc.";
  var IS_NEEDED = IS_PUBLIC && !IS_WEBKIT && !window.crossOriginIsolated && "serviceWorker" in navigator;

  function isReloaded() {
    return performance.getEntriesByType("navigation")[0].type === "reload";
  }

  function isSetByTheWorker() {
    return navigator.serviceWorker.controller !== null;
  }

  function prepare() {
    return navigator.serviceWorker.register(WORKER).then(function() { return navigator.serviceWorker.ready; });
  }

  function reload() {
    location.reload();
    return new Promise(function() {});
  }

  var prepared = IS_NEEDED ? prepare() : Promise.resolve();
  prepared.catch(function() {});

  function settle() {
    if (!IS_NEEDED || isSetByTheWorker() || isReloaded()) {
      return Promise.resolve();
    }
    return prepared.then(reload, function() {});
  }

  return { settle: settle };
})();
