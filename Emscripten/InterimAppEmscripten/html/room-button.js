function RoomButton(page, choice, hint, isPanelOpen, takeFromTheAlto, moveTheRoom, giveTheAltoTheKeyboard) {
  var RETURN = "Enter";
  var hiding = 0;

  function isShown() {
    return choice.checked;
  }

  function isMissed() {
    return !isShown() && !isPanelOpen();
  }

  function tellHowToBringItBack() {
    var texts        = Module.roomButton();
    hint.textContent = texts.howToBringBack;
    hint.hidden      = false;
    hiding           = setTimeout(function() { hint.hidden = true; }, texts.noticeMillis);
  }

  function tellWhenItIsMissed() {
    clearTimeout(hiding);
    hint.hidden = true;
    if (isMissed()) {
      tellHowToBringItBack();
    }
  }

  function showWhatIsChosen() {
    page.classList.toggle("withoutRoomButton", !isShown());
    tellWhenItIsMissed();
    moveTheRoom();
  }

  function choose(shown) {
    choice.checked = shown;
    showWhatIsChosen();
    giveTheAltoTheKeyboard();
  }

  function bringBackHeld(event) {
    if (event.changedTouches) {
      takeFromTheAlto(Array.from(event.changedTouches), event.timeStamp);
    }
    choose(true);
  }

  function changeWithTheKeyboard(event) {
    if (event.metaKey && event.key === RETURN && !choice.disabled) {
      event.preventDefault();
      event.stopPropagation();
      choose(!isShown());
    }
  }

  choice.addEventListener("change", showWhatIsChosen);
  window.addEventListener("keydown", changeWithTheKeyboard, true);
  HoldStill(page, isMissed, function(element) { return element.closest("#roomScreens > canvas") !== null; }, bringBackHeld);
  return { isShown: isShown, tellWhenItIsMissed: tellWhenItIsMissed };
}
