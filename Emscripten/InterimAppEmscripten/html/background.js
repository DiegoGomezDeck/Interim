function showBackground(element, shown) {
  document.documentElement.style.setProperty("--room-color", shown.backgroundColor);
  document.documentElement.classList.toggle("onImage", shown.backgroundImage !== "");
  element.className                              = "background " + shown.backgroundFit;
  element.style.backgroundImage                  = shown.backgroundImage ? "url(" + JSON.stringify(shown.backgroundImage) + ")" : "none";
}
