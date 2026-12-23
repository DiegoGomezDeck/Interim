function AltoPrinter(run, ask) {
  var element = document.createElement("section");
  var heading = document.createElement("h3");
  var empty   = document.createElement("p");
  var sheets  = document.createElement("div");
  var pdf     = document.createElement("button");
  var name    = run.file.split("/").pop().replace(/\.json$/, "");

  function addSheet(pages, png) {
    sheets.append(sheetFigure(pages, png, name + "-page-" + pages + ".png"));
    empty.hidden = true;
    pdf.disabled = false;
  }

  function clear() {
    sheets.replaceChildren();
    empty.hidden = false;
    pdf.disabled = true;
  }

  function savePDF(bytes) {
    download(new Blob([bytes], { type: "application/pdf" }), name + ".pdf");
  }

  heading.textContent = "Printer";
  empty.textContent   = "No pages yet: the Dover's sheets show here as they come out.";
  sheets.className    = "printedSheets";
  pdf.type            = "button";
  pdf.className       = "downloadPDF";
  pdf.disabled        = true;
  pdf.textContent     = "Download PDF";
  pdf.addEventListener("click", function() { ask({ kind: "printedPagesPDF" }); });
  element.className   = "printer";
  element.hidden      = !run.printsOnDover;
  element.append(heading, empty, sheets, pdf);
  return { element: element, addSheet: addSheet, clear: clear, savePDF: savePDF };
}
