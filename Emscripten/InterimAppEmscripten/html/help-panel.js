function HelpPanel(element, typeOnTheAlto) {
  var HELP_FOLDER   = "help/";
  var SHARED        = "shared/";
  var USING_INTERIM = "using-interim";
  var ABOUT         = "about";
  var ABOUT_INTERIM = "about-interim";
  var DEMO_FILE     = /^(rooms|runs)\/([^\/]+)\.json$/;
  var running       = false;

  function fetchHelp(name) {
    return fetch(HELP_FOLDER + name + ".html").then(function(response) {
      if (!response.ok) {
        throw new Error("no help " + name);
      }
      return response.text();
    });
  }

  function fetchSections(names) {
    return Promise.all(names.map(function(name) { return fetchHelp(SHARED + name); })).then(function(texts) {
      return Object.fromEntries(names.map(function(name, index) { return [name, texts[index]]; }));
    });
  }

  function buttons() {
    return Array.from(element.querySelectorAll("button.type"));
  }

  function enableButtons() {
    buttons().forEach(function(button) { button.disabled = !running; });
  }

  function showSteps(fragment, labels) {
    return fetchSections(Module.helpSections(fragment)).then(function(sections) {
      element.innerHTML = Module.helpHTML(fragment, sections, labels);
      enableButtons();
    });
  }

  function show(url, labels, ownHelp) {
    var demo = DEMO_FILE.exec(url);
    Module.showMarkedText(element, ownHelp);
    return demo === null ? Promise.resolve() : fetchHelp(demo[1] + "/" + demo[2]).then(function(fragment) { return showSteps(fragment, labels); }).catch(function() {});
  }

  function showUsingInterim() {
    return showText(USING_INTERIM);
  }

  function showAbout() {
    return showText(ABOUT);
  }

  function showAboutInterim() {
    return showText(ABOUT_INTERIM);
  }

  function showText(name) {
    return fetchHelp(name).then(function(fragment) { return showSteps(fragment, []); }).catch(function() {});
  }

  function enable(isRunning) {
    running = isRunning;
    enableButtons();
  }

  element.addEventListener("click", function(event) {
    var button = event.target.closest("button.type");
    if (button !== null) {
      typeOnTheAlto(Number(button.dataset.machine), button.dataset.typed);
    }
  });
  return { show: show, showUsingInterim: showUsingInterim, showAbout: showAbout, showAboutInterim: showAboutInterim, enable: enable };
}
