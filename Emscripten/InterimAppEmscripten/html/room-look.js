function RoomLook(panel, screens, moveTheScreens) {
  var root = document.documentElement;

  function nameTheChoice(choices) {
    choices.querySelector(".chosen").textContent = choices.querySelector("input:checked").getAttribute("aria-label");
  }

  function listenTo(choices, take) {
    choices.addEventListener("change", function(event) {
      take(event.target.value);
      nameTheChoice(choices);
    });
    nameTheChoice(choices);
  }

  panel.querySelector("#roomTitles").addEventListener("change", function(event) {
    screens.classList.toggle("withoutTitles", !event.target.checked);
    moveTheScreens();
  });
  listenTo(panel.querySelector("#roomGrounds"), function(ground) { root.dataset.ground = ground; });
  listenTo(panel.querySelector("#roomBorders"), function(border) { root.dataset.border = border; });
}
