function RoomButton(page, choice, hint, isPanelOpen, isOnTheBackground, takeFromTheAlto, moveTheRoom, giveTheAltoTheKeyboard) {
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

  function isBehindAQuestion() {
    return document.querySelector("dialog[open]") !== null;
  }

  function changeWithTheKeyboard(event) {
    if (event.metaKey && event.key === RETURN && !choice.disabled && !isBehindAQuestion()) {
      event.preventDefault();
      event.stopPropagation();
      if (!event.repeat) {
        choose(!isShown());
      }
    }
  }

  choice.addEventListener("change", showWhatIsChosen);
  window.addEventListener("keydown", changeWithTheKeyboard, true);
  HoldStill(page, isMissed, isOnTheBackground, bringBackHeld);
  return { isShown: isShown, tellWhenItIsMissed: tellWhenItIsMissed };
}
