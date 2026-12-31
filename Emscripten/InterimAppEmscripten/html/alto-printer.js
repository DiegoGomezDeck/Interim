function AltoPrinter(run, name, ask) {
  var NO_SHEETS = "Printed sheets";

  var content = document.createElement("div");
  var part    = FoldingPart("printer", NO_SHEETS, "printer", content);
  var empty   = document.createElement("p");
  var sheets  = document.createElement("div");
  var pdf     = document.createElement("button");
  var readers = [];
  var opened  = "";

  function addSheet(png) {
    var sheet = sheetFigure(png, openPDF, fileNameOf);
    if (run.lastSheetOnTop) {
      sheets.prepend(sheet);
    }
    else {
      sheets.append(sheet);
    }
    numberThePages();
    part.rename(sheets.children.length === 1 ? "1 sheet" : sheets.children.length + " sheets");
    empty.hidden = true;
    pdf.disabled = false;
  }

  function pageOf(sheet) {
    return Array.from(sheets.children).indexOf(sheet) + 1;
  }

  function numberThePages() {
    Array.from(sheets.children).forEach(function(sheet) { sheet.querySelector("img").alt = "Page " + pageOf(sheet); });
  }

  function fileNameOf(sheet) {
    return name + "-page-" + pageOf(sheet) + ".png";
  }

  function clear() {
    sheets.replaceChildren();
    part.rename(NO_SHEETS);
    empty.hidden = false;
    pdf.disabled = true;
    readers      = [];
  }

  function askForThePDF(reader) {
    readers.push(reader);
    ask({ kind: "printedPagesPDF" });
  }

  function takePDF(bytes) {
    readers.shift()(new Blob([bytes], { type: "application/pdf" }));
  }

  function savePDF(blob) {
    download(blob, name + ".pdf");
  }

  function showIn(tab, blob) {
    URL.revokeObjectURL(opened);
    opened       = URL.createObjectURL(blob);
    tab.location = opened;
  }

  function sheetCount() {
    return sheets.children.length;
  }

  function openPDF() {
    var tab = window.open("", "_blank");
    askForThePDF(tab ? function(blob) { showIn(tab, blob); } : savePDF);
  }

  empty.textContent   = "No pages yet: the printer's sheets show here as they come out.";
  sheets.className    = "printedSheets";
  pdf.type            = "button";
  pdf.className       = "downloadPDF";
  pdf.disabled        = true;
  pdf.append(Icon("share"), "Download PDF");
  pdf.addEventListener("click", function() { askForThePDF(savePDF); });
  part.element.hidden = !run.prints;
  content.append(empty, sheets, pdf);
  return { element: part.element, addSheet: addSheet, clear: clear, sheetCount: sheetCount, openPDF: openPDF, takePDF: takePDF };
}
