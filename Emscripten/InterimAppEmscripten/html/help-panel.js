function HelpPanel(element, typeOnTheAlto, goToTheTurn) {
  var HELP_FOLDER   = "help/";
  var SHARED        = "shared/";
  var USING_INTERIM = "using-interim";
  var ABOUT_INTERIM = "about-interim";
  var DEMO_FILE     = /^(rooms|runs)\/([^\/]+)\.json$/;
  var running       = false;
  var hasAltos      = false;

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

  function buttons(kind) {
    return Array.from(element.querySelectorAll("button." + kind));
  }

  function enableButtons() {
    buttons("type").forEach(function(button) { button.disabled = !running; });
    buttons("turn").forEach(function(button) { button.disabled = !hasAltos; });
  }

  function showHTML(html) {
    element.innerHTML = html;
    enableButtons();
  }

  function fetchHelpOf(demo) {
    return demo === null ? Promise.resolve("") : fetchHelp(demo[1] + "/" + demo[2]).catch(function() { return ""; });
  }

  function showTurns(fragment, sections, labels, commands, snapshotFile) {
    var guide = new Module.TurnGuide(fragment, sections, labels, commands, snapshotFile);
    if (fragment !== "") {
      element.innerHTML = guide.room();
    }
    if (labels.length === 1) {
      element.insertAdjacentHTML("beforeend", guide.moreCommands(0));
    }
    enableButtons();
    return guide;
  }

  function show(url, labels, ownHelp, commands, snapshotFile, description) {
    Module.showMarkedText(element, ownHelp);
    return fetchHelpOf(DEMO_FILE.exec(url)).then(function(fragment) {
      return fetchSections(Module.helpSections(fragment)).then(function(sections) {
        description.innerHTML = Module.helpDescription(fragment, sections);
        return showTurns(fragment, sections, labels, commands, snapshotFile);
      });
    }).catch(function() { return new Module.TurnGuide(); });
  }

  function markTheTurn(turn) {
    buttons("turn").forEach(function(button) {
      if (Number(button.dataset.turn) === turn) {
        button.setAttribute("aria-current", "step");
      }
      else {
        button.removeAttribute("aria-current");
      }
    });
  }

  function showUsingInterim() {
    return showText(USING_INTERIM);
  }

  function showAboutInterim() {
    return showText(ABOUT_INTERIM);
  }

  function showText(name) {
    return fetchHelp(name).then(function(fragment) {
      return fetchSections(Module.helpSections(fragment)).then(function(sections) { showHTML(Module.helpHTML(fragment, sections, [])); });
    }).catch(function() {});
  }

  function openSection(name) {
    var sections = Array.from(element.querySelectorAll("details[data-section]"));
    sections.forEach(function(section) { section.open = section.dataset.section === name; });
    sections.filter(function(section) { return section.open && section.offsetParent !== null; })[0].scrollIntoView();
  }

  function enable(isRunning) {
    running = isRunning;
    enableButtons();
  }

  function offerTurns() {
    hasAltos = true;
    enableButtons();
  }

  element.addEventListener("click", function(event) {
    var button = event.target.closest("button.type");
    var turn   = event.target.closest("button.turn");
    if (button !== null) {
      typeOnTheAlto(Number(button.dataset.machine), button.dataset.typed);
    }
    if (turn !== null) {
      goToTheTurn(Number(turn.dataset.turn));
    }
  });
  return { show: show, showHTML: showHTML, markTheTurn: markTheTurn, offerTurns: offerTurns, showUsingInterim: showUsingInterim, showAboutInterim: showAboutInterim, openSection: openSection, enable: enable };
}
