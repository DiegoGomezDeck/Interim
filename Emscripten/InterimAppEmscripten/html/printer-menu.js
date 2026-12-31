function PrinterMenu(menu, giveTheAltoTheKeyboard) {
  var MARGIN = 8;

  function choiceOf(title, choose) {
    var button         = document.createElement("button");
    button.type        = "button";
    button.textContent = title;
    button.addEventListener("click", function() {
      menu.hidePopover();
      choose();
    });
    return button;
  }

  function within(start, length, whole) {
    return Math.max(MARGIN, Math.min(start, whole - length - MARGIN)) + "px";
  }

  function placeBy(touched) {
    var printer     = touched.getBoundingClientRect();
    var box         = menu.getBoundingClientRect();
    menu.style.left = within(printer.x + (printer.width - box.width) / 2, box.width, innerWidth);
    menu.style.top  = within(printer.y + (printer.height - box.height) / 2, box.height, innerHeight);
  }

  function show(touched, choices) {
    menu.replaceChildren.apply(menu, choices.map(function(choice) { return choiceOf(choice.title, choice.choose); }));
    menu.firstChild.autofocus = true;
    menu.showPopover();
    placeBy(touched);
  }

  menu.addEventListener("beforetoggle", function(event) {
    if (event.newState === "closed") {
      giveTheAltoTheKeyboard();
    }
  });
  return { show: show };
}
