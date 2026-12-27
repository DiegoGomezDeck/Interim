function RoomNotice(element) {
  var PASSING_MILLIS = 5000;
  var text           = element.querySelector("#roomStatus");
  var passing        = 0;

  function say(words, className) {
    clearTimeout(passing);
    text.textContent  = words;
    element.className = className;
  }

  function show(words) {
    say(words, "");
  }

  function pass(words) {
    show(words);
    passing = setTimeout(function() { element.className = "gone"; }, PASSING_MILLIS);
  }

  function sendToTheLobby(words) {
    say(words, "atTheLobbyDoor");
  }

  function says(words) {
    return text.textContent === words;
  }

  return { show: show, pass: pass, sendToTheLobby: sendToTheLobby, says: says };
}
