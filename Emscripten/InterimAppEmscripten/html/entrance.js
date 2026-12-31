var Entrance = (function() {
  var IS_PUBLIC   = document.documentElement.hasAttribute("data-public");
  var REMEMBERED  = "interimEntered";
  var TEXT        = "entrance.html";
  var ENTER       = "enter";
  var NOT_FETCHED = "This page did not load whole. Reload it to try again.";

  function hasEntered() {
    try {
      return localStorage.getItem(REMEMBERED) !== null;
    }
    catch (blocked) {
      return false;
    }
  }

  function remember() {
    try {
      localStorage.setItem(REMEMBERED, "yes");
    }
    catch (blocked) {
      return;
    }
  }

  function fetchText() {
    return fetch(TEXT).then(function(response) {
      if (!response.ok) {
        throw new Error(TEXT + ": " + response.status);
      }
      return response.text();
    });
  }

  function open() {
    var screen = document.createElement("dialog");
    screen.id  = "entrance";
    screen.setAttribute("aria-label", "Before you enter");
    document.body.append(screen);
    screen.showModal();
    return screen;
  }

  function show(screen, text) {
    screen.innerHTML = text;
    screen.querySelector("button").focus();
  }

  function untilTheVisitorEnters(screen) {
    return new Promise(function(resolve) {
      screen.addEventListener("close", function() {
        if (screen.returnValue !== ENTER) {
          screen.showModal();
          return;
        }
        remember();
        screen.remove();
        resolve();
      });
    });
  }

  function ask() {
    var screen = open();
    fetchText().then(function(text) { show(screen, text); }).catch(function() { screen.textContent = NOT_FETCHED; });
    return untilTheVisitorEnters(screen);
  }

  return { entered: IS_PUBLIC && !hasEntered() ? ask() : Promise.resolve() };
})();
