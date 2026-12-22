function mouseButtonsOfThePage() {
  return Array.from(document.querySelectorAll(".mouseButtons button"));
}

function enableMouseButtons(enabled) {
  mouseButtonsOfThePage().forEach(function(button) { button.disabled = !enabled; });
}

function listenToTheMouseButtons(press, release) {
  mouseButtonsOfThePage().forEach(function(button) { holdWhileTouched(button, press, release); });
}

function holdWhileTouched(button, press, release) {
  var number = Number(button.dataset.button);

  function isHeld() {
    return button.classList.contains("held");
  }

  function touched(event) {
    event.preventDefault();
    if (!button.disabled && !isHeld()) {
      button.classList.add("held");
      press(number);
    }
  }

  function lifted(event) {
    event.preventDefault();
    if (event.targetTouches.length === 0 && isHeld()) {
      button.classList.remove("held");
      release(number);
    }
  }

  button.addEventListener("touchstart", touched, { passive: false });
  button.addEventListener("touchend", lifted, { passive: false });
  button.addEventListener("touchcancel", lifted);
}
