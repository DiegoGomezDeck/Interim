#include "LauncherChecks.hpp"

#include "Base64.hpp"
#include "HTTPClient.hpp"
#include "Route.hpp"
#include "TemporaryFolder.hpp"
#include "TestSite.hpp"

#include <algorithm>
#include <cmath>
#include <sstream>


const std::vector<std::string> LauncherChecks::SITE_PAGES          = { "/app/", "/app/room.html", "/app/encyclopedia.html" };
const std::vector<double>      LauncherChecks::DEVICE_PIXEL_RATIOS = { 1, 1.25, 2 };
const JSON                     LauncherChecks::DESKTOP_CORNER      = JSON::object({ { "x", 0 }, { "y", 792 }, { "width", 8 }, { "height", 8 } });
const std::string              LauncherChecks::LONG_NAME           = "A run with a name long enough to take more than two lines in a card of the launcher";
const std::string              LauncherChecks::MARKED_HELP         = "Type `?` for the files. Type `resume xmsmall.boot` to start. <b>not bold</b>";
const std::string              LauncherChecks::PNG                 = "iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR42mNkYPhfDwAChwGA60e6kgAAAABJRU5ErkJggg==";
const std::string              LauncherChecks::NO_SCREENSHOT_CARD  = R"json({"thumbnailFirst":true,"images":[],"text":"No screenshot"})json";
const std::string              LauncherChecks::ICON_LINKS          = R"json([{"rel":"icon","sizes":"16x16 32x32 48x48","href":"favicon.ico"},{"rel":"icon","sizes":"16x16","href":"icons/favicon-16.png"},{"rel":"icon","sizes":"32x32","href":"icons/favicon-32.png"},{"rel":"icon","sizes":"48x48","href":"icons/favicon-48.png"},{"rel":"icon","sizes":"192x192","href":"icons/icon-192.png"},{"rel":"icon","sizes":"512x512","href":"icons/icon-512.png"},{"rel":"apple-touch-icon","sizes":"180x180","href":"icons/apple-touch-icon.png"}])json";
const std::string LauncherChecks::LAUNCHER_CARDS = R"js(() => Array.from(document.querySelectorAll('#runs > li')).map(card => {
  const shown = selector => card.querySelector(selector) === null ? null : card.querySelector(selector).textContent;
  return { href: card.querySelector('h2 a').getAttribute('href'), name: shown('h2 a'), details: Array.from(card.querySelectorAll('.details li')).map(detail => ({ text: detail.textContent, title: detail.getAttribute('title') })), description: shown('.description') };
}))js";
const std::string LauncherChecks::EXPECTED_LAUNCHER_CARDS = R"js(runs => {
  const packDetail = (unit, path) => ({ text: 'drive ' + unit + ': ' + (path ? path.split('/').pop() : 'none'), title: path || null });
  const read       = runs.map(({ file, text }) => Module.readRoom('runs/' + file, text).runs[0]);
  const cards      = runs.map(({ file, text }, index) => {
    const run    = JSON.parse(text);
    const drives = [packDetail(0, run.drive0)].concat(run.drive1 ? [packDetail(1, run.drive1)] : []);
    return { href: 'room.html?room=runs/' + file, name: run.name, details: [{ text: read[index].system, title: null }, { text: read[index].controlRAM + ' control RAM', title: null }].concat(drives), description: run.description ? run.description.replace(/`/g, '') : null };
  });
  return { read: read.map(({ system, controlRAM }) => ({ system, controlRAM })), cards };
})js";
const std::string LauncherChecks::FILTERS            = R"js(() => {
  const texts = selector => Array.from(document.querySelectorAll(selector)).map(button => button.textContent);
  return { offered: texts('#filters button'), chosen: texts('#filters button[aria-pressed=true]'), drawn: Array.from(document.querySelectorAll('#filters button')).every(button => getComputedStyle(button.querySelector('[role=img]'), '::before').maskImage.startsWith('url(')) };
})js";
const std::string LauncherChecks::FOUND              = R"js(() => ({
  rooms:  Array.from(document.querySelectorAll('#rooms > li h2')).map(title => title.textContent),
  runs:   Array.from(document.querySelectorAll('#runs > li h2')).map(title => title.textContent),
  titles: ['roomsTitle', 'runsTitle'].map(id => document.getElementById(id).offsetParent !== null),
  found:  Array.from(document.querySelectorAll('.cards .found')).filter(found => found.offsetParent !== null).map(found => found.textContent),
  chosen: document.querySelector('#filters button[aria-pressed=true]').textContent,
  text:   document.getElementById('search').value,
  none:   document.getElementById('noneFound').offsetParent !== null
}))js";
const std::string LauncherChecks::SEARCH             = "text => { const search = document.getElementById('search'); search.value = text; search.dispatchEvent(new Event('input')); }";
const std::string LauncherChecks::ALL                = "#filters button[data-filter=all]";
const std::string LauncherChecks::LAUNCHER_ROOM_CARDS = R"js(() => Array.from(document.querySelectorAll('#rooms > li')).map(card => {
  const shown = selector => card.querySelector(selector) === null ? null : card.querySelector(selector).textContent;
  return { href: card.querySelector('h2 a').getAttribute('href'), name: shown('h2 a'), details: Array.from(card.querySelectorAll('.details li')).map(detail => detail.textContent), description: shown('.description') };
}))js";
const std::string LauncherChecks::ALTO_COUNTS = R"js(() => Array.from(document.querySelectorAll('#rooms > li, #runs > li')).map(card => {
  const count = card.querySelector('.altoCount');
  if (count === null) {
    return null;
  }
  const box = count.getBoundingClientRect();
  return {
    text:   count.textContent,
    title:  count.title,
    label:  count.getAttribute('aria-label'),
    circle: box.width + 'x' + box.height + ' ' + (parseFloat(getComputedStyle(count).borderTopLeftRadius) >= box.width / 2),
    first:  count === card.querySelector('.traits').firstElementChild
  };
}))js";
const std::string LauncherChecks::LAUNCHER_SECTION_TITLES = R"js(() => {
  const shown = id => {
    const title = document.getElementById(id);
    if (title === null) {
      return null;
    }
    const part = selector => title.querySelector(selector) === null ? null : title.querySelector(selector).textContent;
    return { title: part('.title'), help: part('.help'), visible: title.offsetParent !== null };
  };
  const follows = (first, second) => document.getElementById(first) !== null && document.getElementById(second) !== null
    && (document.getElementById(first).compareDocumentPosition(document.getElementById(second)) & Node.DOCUMENT_POSITION_FOLLOWING) !== 0;
  return { rooms: shown('roomsTitle'), runs: shown('runsTitle'), inOrder: follows('roomsTitle', 'rooms') && follows('rooms', 'runsTitle') && follows('runsTitle', 'runs') };
})js";
const std::string LauncherChecks::SHOWN_LINES_OF_THE_FIRST_CARD = R"js(() => {
  const card  = document.querySelector('#runs > li');
  const lines = element => ({ lines: Math.round(element.clientHeight / parseFloat(getComputedStyle(element).lineHeight)), clipped: element.scrollHeight > element.clientHeight });
  return { title: lines(card.querySelector('h2')), description: lines(card.querySelector('.description')), tooltip: card.querySelector('h2 a').title };
})js";
const std::string LauncherChecks::SHOWN_MARKED_TEXT = R"js((selector) => {
  const element = document.querySelector(selector);
  return element === null ? null : {
    text:      element.textContent,
    commands:  Array.from(element.querySelectorAll('code')).map(code => code.textContent),
    monospace: Array.from(element.querySelectorAll('code')).every(code => getComputedStyle(code).fontFamily.includes('monospace')),
    elements:  Array.from(element.querySelectorAll('*')).map(child => child.tagName)
  };
})js";
const std::string LauncherChecks::EXPECTED_MARKED_TEXT = R"json({"text":"Type ? for the files. Type resume xmsmall.boot to start. <b>not bold</b>","commands":["?","resume xmsmall.boot"],"monospace":true,"elements":["CODE","CODE"]})json";
const std::string LauncherChecks::LAUNCHER_THUMBNAILS  = R"js(() => Array.from(document.querySelectorAll('#runs > li')).map(card => {
  const thumbnail = card.firstElementChild;
  return { thumbnailFirst: thumbnail.classList.contains('thumbnail'), images: Array.from(card.querySelectorAll('img')).map(image => ({ src: image.getAttribute('src'), loaded: image.complete && image.naturalWidth > 0, inThumbnail: image.parentElement === thumbnail })), text: thumbnail.textContent };
}))js";
const std::string LauncherChecks::LAUNCHER_ROOM_THUMBNAILS = R"js(() => Array.from(document.querySelectorAll('#rooms > li')).map(card => {
  const thumbnail = card.firstElementChild;
  return { thumbnailFirst: thumbnail.classList.contains('thumbnail'), images: Array.from(card.querySelectorAll('img')).map(image => ({ src: image.getAttribute('src'), loaded: image.complete && image.naturalWidth > 0, inThumbnail: image.parentElement === thumbnail })), text: thumbnail.textContent };
}))js";
const std::string LauncherChecks::ROOM_AND_RUN_THUMBNAIL_SIZES = R"js(() => {
  const size = selector => { const rectangle = document.querySelector(selector).getBoundingClientRect(); return { width: Math.round(rectangle.width), height: Math.round(rectangle.height) }; };
  return { room: size('#rooms > li .thumbnail'), run: size('#runs > li .thumbnail') };
})js";
const std::string LauncherChecks::CARD_BOXES = R"js(() => {
  const box = element => { const rectangle = element.getBoundingClientRect(); return { left: Math.round(rectangle.left), top: Math.round(rectangle.top), right: Math.round(rectangle.right), bottom: Math.round(rectangle.bottom), width: Math.round(rectangle.width), height: Math.round(rectangle.height) }; };
  return { cards: Array.from(document.querySelectorAll('#runs > li')).map(card => ({ card: box(card), thumbnail: box(card.querySelector('.thumbnail')), title: box(card.querySelector('h2')), body: box(card.querySelector('.body')), detailsShown: card.querySelector('.details li').checkVisibility() })), overflows: document.documentElement.scrollWidth > window.innerWidth };
})js";
const std::string LauncherChecks::GRID_OF_CARDS = R"js(([boxes]) => {
  const cards = boxes.cards;
  const sameSize = boxes => boxes.every(box => box.width === boxes[0].width && box.height === boxes[0].height);
  const border = 1;
  const thumbnailsFillTheirCards = cards => cards.every(({ card, thumbnail }) => thumbnail.left - card.left <= border && thumbnail.top - card.top <= border && card.right - thumbnail.right <= border && card.bottom - thumbnail.bottom <= border);
  const textsAtTheBottomOfTheirCards = cards => cards.every(({ card, title, body }) => title.top >= body.top && body.top > card.top + card.height / 2 && card.bottom - body.bottom <= border);
  const altoScreen = box => Math.abs(box.width * 808 - box.height * 606) <= 808;
  return cards.length === 5 && cards[0].card.top === cards[1].card.top && cards[1].card.top === cards[2].card.top && cards[1].card.left > cards[0].card.right
    && sameSize(cards.map(card => card.card)) && altoScreen(cards[0].card)
    && thumbnailsFillTheirCards(cards) && textsAtTheBottomOfTheirCards(cards) && cards.every(card => !card.detailsShown) && !boxes.overflows;
})js";
const std::string LauncherChecks::LIST_OF_ROWS = R"js(([boxes, smallThumbnailPixels]) => {
  const rows = boxes.cards;
  const sameSize = boxes => boxes.every(box => box.width === boxes[0].width && box.height === boxes[0].height);
  const thumbnailsBesideTheirTitles = rows => {
    const border = 1;
    return rows.every(({ card, thumbnail, title }) => thumbnail.left - card.left <= border && thumbnail.top - card.top <= border && title.left >= thumbnail.right && title.top < thumbnail.bottom);
  };
  const threeByFour = box => Math.abs(box.width * 4 - box.height * 3) <= 4;
  return rows.length === 5 && rows.every((row, index) => row.card.left === rows[0].card.left && (index === 0 || row.card.top >= rows[index - 1].card.bottom))
    && thumbnailsBesideTheirTitles(rows) && sameSize(rows.map(row => row.thumbnail)) && threeByFour(rows[0].thumbnail) && rows[0].thumbnail.width <= smallThumbnailPixels && rows.every(row => row.detailsShown) && !boxes.overflows;
})js";
const std::string LauncherChecks::PANEL_OVER_THE_SCREENSHOT = R"js(() => {
  const card    = document.querySelector('#runs > li');
  const picture = card.querySelector('.thumbnail img');
  const panel   = getComputedStyle(card, '::after');
  card.scrollIntoView({ block: 'end' });
  const { left, top, right, bottom } = card.getBoundingClientRect();
  const center = (left + right) / 2;
  return {
    wholePicture:   Math.abs(picture.clientHeight * picture.naturalWidth - picture.clientWidth * picture.naturalHeight) <= picture.naturalWidth && picture.clientWidth === card.clientWidth,
    color:          panel.backgroundColor,
    blur:           panel.backdropFilter,
    behindTheTexts: Math.abs(parseFloat(panel.height) - card.querySelector('.body').getBoundingClientRect().height) < 1,
    opensAnywhere:  [top + 10, bottom - 10].every(height => document.elementFromPoint(center, height) === card.querySelector('h2 a'))
  };
})js";
const std::string LauncherChecks::CREDITS = R"js(() => ({
  introduction: document.getElementById('creditsIntroduction').textContent,
  credits:      Array.from(document.querySelectorAll('#creditsList > li')).map(credit => {
    const link = credit.querySelector('a');
    return { name: link.textContent, href: link.getAttribute('href'), target: link.target, rel: link.rel, contribution: credit.querySelector('.contribution').textContent };
  }),
  inView: document.getElementById('credits').getBoundingClientRect().top < innerHeight,
  path:   location.pathname + location.hash
}))js";
const std::string LauncherChecks::FOLLOW_ANOTHER_LINK_TO_THE_CREDITS = R"js(() => {
  const link = document.createElement('a');
  link.href  = '#credits';
  document.body.append(link);
  link.click();
})js";
const std::string LauncherChecks::FOLDS = R"js(() => {
  const foldOf = (summary, list) => ({
    title: document.querySelector(summary).textContent,
    shown: document.querySelector(list).checkVisibility()
  });
  return { credits: foldOf('#credits > summary', '#creditsList'), origins: foldOf('#origins > summary', '#originsList') };
})js";
const std::string LauncherChecks::ORIGINS = R"js(() => ({
  title:        document.querySelector('#origins > summary').textContent,
  introduction: document.getElementById('originsIntroduction').textContent,
  origins:      Array.from(document.querySelectorAll('#originsList > li')).map(origin => {
    const link = origin.querySelector('a');
    return { name: origin.querySelector('.name').textContent, site: link.textContent, href: link.getAttribute('href'), target: link.target, rel: link.rel, account: origin.querySelector('.account').textContent };
  })
}))js";
const std::string LauncherChecks::CREDITS_AND_HEADER_LINKS = R"js(() => ({
  credits:     document.querySelectorAll('#creditsList > li').length,
  overflows:   document.documentElement.scrollWidth > innerWidth,
  linkHeights: Array.from(document.querySelectorAll('.masthead .button')).filter(link => link.checkVisibility()).map(link => link.offsetHeight)
}))js";
const std::string LauncherChecks::HELP_IS_SHOWN = "() => document.querySelector('#lobbyUsingInterim svg') !== null";
const std::string LauncherChecks::HELP_PANEL = R"js(() => {
  const clickedAtTheTopLeftOf = (panelId, buttonId) => {
    const panel  = document.getElementById(panelId).getBoundingClientRect();
    const button = document.getElementById(buttonId).getBoundingClientRect();
    const hit    = document.elementFromPoint(button.x + button.width / 2, button.y + button.height / 2);
    return hit !== null && hit.id === buttonId && button.left - panel.left <= 8;
  };
  const demo = document.querySelector('#lobbyUsingInterim a.demo');
  return {
    name:     document.getElementById('openHelp').textContent,
    title:    document.querySelector('#lobbyHelp h2').textContent,
    ground:   getComputedStyle(document.getElementById('lobbyHelp')).backgroundColor,
    width:    document.getElementById('lobbyHelp').offsetWidth,
    shown:    document.getElementById('lobbyHelp').checkVisibility(),
    expanded: document.getElementById('openHelp').getAttribute('aria-expanded'),
    drawing:  document.querySelector('#lobbyUsingInterim svg').checkVisibility(),
    close:    clickedAtTheTopLeftOf('lobbyHelp', 'closeLobbyHelp'),
    demo:     { href: demo.getAttribute('href'), target: demo.target }
  };
})js";
const std::string LauncherChecks::ABOUT_INTERIM_IS_READY = "() => document.querySelector('#interimText h2') !== null";
const std::string LauncherChecks::ABOUT_INTERIM          = R"js(() => {
  const icon   = document.querySelector('#openInterim img');
  const dialog = document.getElementById('aboutInterim');
  const button = document.getElementById('closeInterim');
  const place  = dialog.getBoundingClientRect();
  const title  = document.querySelector('.brand').getBoundingClientRect();
  return {
    drawn:       icon.complete && icon.naturalWidth > 0,
    name:        document.getElementById('openInterim').getAttribute('aria-label'),
    beforeTitle: icon.getBoundingClientRect().right <= title.left,
    titleHeight: title.height,
    open:        dialog.open,
    close:       { name: button.getAttribute('aria-label'), atTheTopLeft: button.getBoundingClientRect().left - place.left <= 8 && button.getBoundingClientRect().top - place.top <= 8 },
    focused:     document.activeElement.id,
    picture:     dialog.querySelector('img').naturalWidth > 0,
    version:     dialog.querySelector('.version').textContent.trim(),
    help:        document.getElementById('lobbyHelp').checkVisibility(),
    path:        location.pathname + location.hash,
    overflows:   document.documentElement.scrollWidth > innerWidth
  };
})js";
const std::string LauncherChecks::ABOUT_IS_SHOWN = "() => document.querySelector('#about h2') !== null";
const std::string LauncherChecks::ABOUT = R"js(() => {
  const about = document.getElementById('about');
  const links = Array.from(about.querySelectorAll('a'));
  return {
    title:      about.querySelector('h2').textContent,
    lead:       about.querySelector('p').checkVisibility(),
    rest:       about.querySelector('details li').checkVisibility(),
    alto:       links[0].href,
    ownTabs:    links.every(link => link.matches('.entry') || link.target === '_blank'),
    aboveRooms: Boolean(about.compareDocumentPosition(document.getElementById('roomsTitle')) & Node.DOCUMENT_POSITION_FOLLOWING),
    overflows:  document.documentElement.scrollWidth > innerWidth
  };
})js";
const std::string LauncherChecks::ICON_LINKS_OF = R"js(() => Array.from(document.querySelectorAll('link[rel~="icon"], link[rel="apple-touch-icon"]'))
  .map(link => ({ rel: link.rel, sizes: link.getAttribute('sizes'), href: link.getAttribute('href'), url: link.href })))js";
const std::string LauncherChecks::PIXELS_OF_ANOTHER_GRAY = R"js(async ([base64, gray]) => {
  const bitmap = await createImageBitmap(await (await fetch('data:image/png;base64,' + base64)).blob());
  const canvas = new OffscreenCanvas(bitmap.width, bitmap.height);
  canvas.getContext('2d').drawImage(bitmap, 0, 0);
  const data  = canvas.getContext('2d').getImageData(0, 0, bitmap.width, bitmap.height).data;
  const wrong = [];
  for (let at = 0; at < data.length; at += 4) {
    if (data[at] !== gray || data[at + 1] !== gray || data[at + 2] !== gray) {
      wrong.push((at / 4) % bitmap.width + ',' + Math.floor(at / 4 / bitmap.width) + '=' + Array.from(data.subarray(at, at + 3)).join('/'));
    }
  }
  return { size: bitmap.width + 'x' + bitmap.height, wrong: wrong.slice(0, 4) };
})js";
const std::string LauncherChecks::COLORS_OF_A_PICTURE = R"js(async base64 => {
  const bitmap  = await createImageBitmap(await (await fetch('data:image/png;base64,' + base64)).blob());
  const context = new OffscreenCanvas(bitmap.width, bitmap.height).getContext('2d');
  context.drawImage(bitmap, 0, 0);
  const data   = context.getImageData(0, 0, bitmap.width, bitmap.height).data;
  const colors = new Set();
  for (let at = 0; at < data.length; at += 4) {
    colors.add(Array.from(data.subarray(at, at + 3)).join('/'));
  }
  return Array.from(colors);
})js";
const std::string LauncherChecks::SECTION_TITLE_LOOK = R"js(([title, cards]) => {
  const heading = document.querySelector(title);
  heading.scrollIntoView({ block: 'center' });
  const style = getComputedStyle(heading);
  const box   = heading.getBoundingClientRect();
  const grid  = document.querySelector(cards).getBoundingClientRect();
  const text  = document.createRange();
  text.selectNodeContents(heading.querySelector('.title'));
  return {
    y:      box.top + window.scrollY,
    height: box.height,
    look:   {
      font:      style.fontSize,
      help:      getComputedStyle(heading.querySelector('.help')).fontSize,
      padding:   style.paddingTop + ' ' + style.paddingBottom,
      sides:     [box.left - grid.left, grid.right - box.right],
      textInset: Math.round(text.getBoundingClientRect().left - box.left),
      color:     style.backgroundColor,
      scrolls:   document.documentElement.scrollWidth > window.innerWidth
    }
  };
})js";
const std::string LauncherChecks::TEXTS_ON_THE_DESKTOP = R"js(() => {
  const opaque = element => !/^(transparent|rgba\(.*, 0\))$/.test(getComputedStyle(element).backgroundColor);
  const texts  = Array.from(document.body.querySelectorAll('*')).filter(element =>
    element.getClientRects().length > 0 && Array.from(element.childNodes).some(node => node.nodeType === Node.TEXT_NODE && node.textContent.trim() !== ''));
  return texts.filter(element => {
    let backing = element;
    while (backing !== document.body && !opaque(backing)) {
      backing = backing.parentElement;
    }
    return backing === document.body;
  }).map(element => (element.id || element.className || element.tagName) + ': ' + element.textContent.trim().slice(0, 30));
})js";
const std::string LauncherChecks::GROUNDS_OF_THE_ICONS = R"js(() => Promise.all(Array.from(document.querySelectorAll('link[rel~="icon"], link[rel="apple-touch-icon"]')).map(async link => {
  const icon = new Image();
  icon.src   = link.href;
  await icon.decode();
  const context = new OffscreenCanvas(icon.width, icon.height).getContext('2d');
  context.drawImage(icon, 0, 0);
  return Array.from(context.getImageData(icon.width / 16, icon.height / 2, 1, 1).data.subarray(0, 3)).join('/');
})))js";
const std::string LauncherChecks::BEIGE       = "230/219/192";
const std::string LauncherChecks::WHITE       = "255/255/255";
const std::string LauncherChecks::LIGHT_BLUE  = "138/180/255";
const std::string LauncherChecks::CARD_COLORS = R"js(cards => Array.from(document.querySelectorAll(cards)).map(card => ({
  card: getComputedStyle(card).backgroundColor,
  title: getComputedStyle(card.querySelector('h2 a')).color,
  description: getComputedStyle(card.querySelector('.description')).color,
  code: getComputedStyle(card.querySelector('.description code')).color
})))js";
const std::string LauncherChecks::CARD_ICONS = R"js(cards => Array.from(document.querySelectorAll(cards)).map(card => ({
  icons: Array.from(card.querySelectorAll('.icons [role=img]')).map(icon => {
    const box = icon.getBoundingClientRect();
    return { title: icon.title, label: icon.getAttribute('aria-label'), drawn: getComputedStyle(icon, '::before').maskImage.startsWith('url('), square: box.width > 0 && box.width === box.height };
  }),
  beforeTheDetails: card.querySelector('.icons') === null || card.querySelector('.icons').nextElementSibling === card.querySelector('.details')
})))js";
const std::string LauncherChecks::CARD_ICON_DRAWINGS = R"js(card =>
  new Set(Array.from(document.querySelectorAll(card + ' .icons [role=img]')).map(icon => getComputedStyle(icon, '::before').maskImage)).size)js";
const std::string LauncherChecks::CARD_BACKPORT_LABELS = R"js(() => Array.from(document.querySelectorAll('#rooms > li, #runs > li')).map(card =>
  Array.from(card.querySelectorAll('.traits > .backport:first-child')).map(label => label.textContent)))js";

LauncherChecks::LauncherChecks(const BrowserTests& tests) :
  _tests(tests),
  _runs(tests.build().app("runs")),
  _rooms(tests.build().app("rooms"))
{
}

void LauncherChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testLauncherListsTheRuns(report); });
  checks.add([this](Report& report) { testLauncherListsTheRoomsBeforeTheRuns(report); });
  checks.add([this](Report& report) { testLauncherTitlesTheRoomsAndTheRunsWithAShortHelp(report); });
  checks.add([this](Report& report) { testLauncherPutsTheTitlesOfAWideWindowOnStripsAsWideAsTheCards(report); });
  checks.add([this](Report& report) { testLauncherSaysWhatIsWrongWithARoom(report); });
  checks.add([this](Report& report) { testLauncherShowsTheDescriptionButNotTheHelpOfARun(report); });
  checks.add([this](Report& report) { testLauncherClampsTheTitleAndDescriptionOfACardToTwoLines(report); });
  checks.add([this](Report& report) { testLauncherStartsOnTheHighlightsAndFiltersByIcon(report); });
  checks.add([this](Report& report) { testLauncherFindsATextInTheCommandsToo(report); });
  checks.add([this](Report& report) { testLauncherKeepsItsFiltersInThePhone(report); });
  checks.add([this](Report& report) { testLauncherShowsTheBackgroundColorOfARunOnItsCard(report); });
  checks.add([this](Report& report) { testLauncherShowsTheBackgroundColorOfARoomOnItsCard(report); });
  checks.add([this](Report& report) { testLauncherShowsTheNumberOfAltosOfARoomInACircle(report); });
  checks.add([this](Report& report) { testLauncherShowsWhatADemoHasAsIconsOnItsCard(report); });
  checks.add([this](Report& report) { testLauncherLabelsTheBackports(report); });
  checks.add([this](Report& report) { testLauncherSaysWhatIsWrongWithAFeatured(report); });
  checks.add([this](Report& report) { testLauncherLeavesOutTheRunsOnTheUDPCable(report); });
  checks.add([this](Report& report) { testLauncherShowsTheScreenshotOfARun(report); });
  checks.add([this](Report& report) { testLauncherShowsOnARoomTheScreenshotOfItsFirstAlto(report); });
  checks.add([this](Report& report) { testLauncherShowsOnARoomTheScreenshotTheRoomSays(report); });
  checks.add([this](Report& report) { testLauncherShowsTheRunsAsAGridOfCards(report); });
  checks.add([this](Report& report) { testLauncherShowsTheCommandsOfARunInMonospace(report); });
  checks.add([this](Report& report) { testAppShowsTheCommandsOfTheRunInMonospace(report); });
  checks.add([this](Report& report) { testLauncherOpensAFileFromTheComputer(report); });
  checks.add([this](Report& report) { testAltoPageGoesToTheRunInTheRoomPage(report); });
  checks.add([this](Report& report) { testLauncherFoldsTheCreditsAndTheOrigins(report); });
  checks.add([this](Report& report) { testLauncherUnfoldsTheCreditsItIsLinkedTo(report); });
  checks.add([this](Report& report) { testLauncherShowsTheCredits(report); });
  checks.add([this](Report& report) { testLauncherShowsWhereEachPackAndPROMComesFrom(report); });
  checks.add([this](Report& report) { testLauncherShowsTheCreditsOnAPhone(report); });
  checks.add([this](Report& report) { testLauncherShowsTheGeneralHelp(report); });
  checks.add([this](Report& report) { testLauncherTellsWhatInterimIsFromItsIcon(report); });
  checks.add([this](Report& report) { testTheDoorsOfTheTextAboutInterimLeadToTheMuseumTheHelpAndTheCredits(report); });
  checks.add([this](Report& report) { testLauncherTellsWhatTheAltoWas(report); });
  checks.add([this](Report& report) { testAppLinksToTheLauncher(report); });
  checks.add([this](Report& report) { testEveryPageLinksTheInterimIcons(report); });
  checks.add([this](Report& report) { testTheIconHasNoLightBlue(report); });
  checks.add([this](Report& report) { testTheSplashHasTheBeigeOfTheAlto(report); });
  checks.add([this](Report& report) { testLauncherShowsTheBeigeOfTheAlto(report); });
  checks.add([this](Report& report) { testAppShowsPlainGrayAroundTheAltoScreen(report); });
  checks.add([this](Report& report) { testEveryPageKeepsItsTextsOffTheDesktop(report); });
}

std::shared_ptr<Route> LauncherChecks::servedJSON(const std::string& json) {
  return Route::fulfill(200, "application/json", json);
}

std::shared_ptr<Route> LauncherChecks::servedPNG() {
  return Route::fulfill(200, "image/png", Base64::decoded(PNG));
}

void LauncherChecks::checkNoPageErrors(Report& report, const std::vector<std::string>& errors) {
  report.check("app: no page errors", errors.empty(), BrowserTests::json(errors));
}

std::unique_ptr<Page> LauncherChecks::openLauncher(const App::Routes& routes, const Device& device) const {
  auto page = _tests.newPage(device);
  for (const auto& [glob, route] : routes) {
    page->route(glob, route);
  }
  page->goTo("/app/");
  return page;
}

std::vector<CommittedFiles::File> LauncherChecks::webRunsOf(const std::vector<CommittedFiles::File>& runs) {
  std::vector<CommittedFiles::File> web;
  for (const CommittedFiles::File& run : runs) {
    if (run.json["ethernet"] != JSON("udp")) {
      web.push_back(run);
    }
  }
  return web;
}

void LauncherChecks::showAll(const Page& page) {
  page.waitedForFunction("all => document.querySelector(all) !== null", JSON(ALL), App::STATUS_TIMEOUT_MILLIS);
  page.click(ALL);
}

void LauncherChecks::testLauncherListsTheRuns(Report& report) const {
  const std::vector<CommittedFiles::File> runs = webRunsOf(_runs.all());
  size_t                                  featured = 0;
  for (const CommittedFiles::File& run : runs) {
    featured += run.json["featured"] == JSON(true) ? 1 : 0;
  }
  const auto page = openLauncher(App::withoutPROMs());
  page->waitedForFunction("count => document.querySelectorAll('#runs > li').length >= count", JSON(featured > 0 ? featured : runs.size()), App::STATUS_TIMEOUT_MILLIS);
  const JSON shownFirst = page->evaluate(LAUNCHER_CARDS);
  JSON       files      = JSON::array({});
  for (const CommittedFiles::File& run : runs) {
    files.add(JSON::object({ { "file", run.file }, { "text", run.text } }));
  }
  const JSON expected = page->evaluate(EXPECTED_LAUNCHER_CARDS, files);
  JSON       first    = JSON::array({});
  for (size_t index = 0; index < runs.size(); index++) {
    if (featured == 0 || runs[index].json["featured"] == JSON(true)) {
      first.add(expected["cards"][index]);
    }
  }
  JSON hrefs = JSON::array({});
  for (const JSON& card : shownFirst.items()) {
    hrefs.add(card["href"]);
  }
  report.check("app: the launcher, the root page of the site, shows first the committed runs that say featured, in order, or every run when none does",
               shownFirst == first, hrefs.stringify());
  showAll(*page);
  const JSON shown = page->evaluate(LAUNCHER_CARDS);
  report.check("app: the launcher, once it shows all the runs, shows a card for each run file of runs/, in order, titled with its name linked to room.html with room=runs/<file>, its description, and small details: its Alto, its control RAM and the file name of each pack, the path relative to restricted/ as its title, drive 1 only when it holds one",
               shown == expected["cards"], shown.stringify());
  const JSON thumbnail = page->evaluate("() => { const thumbnail = document.querySelector('#runs > li .thumbnail'); thumbnail.scrollIntoView({ block: 'nearest', inline: 'nearest' }); const box = thumbnail.getBoundingClientRect(); return { x: box.x, y: box.y, width: box.width, height: box.height }; }");
  page->mouseClick(thumbnail["x"].asNumber() + thumbnail["width"].asNumber() / 2, thumbnail["y"].asNumber() + thumbnail["height"].asNumber() / 2);
  page->waitedForFunction("() => document.getElementById('roomName') !== null && document.getElementById('roomName').textContent !== 'Interim'", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON  opened = page->evaluate("() => ({ search: location.search, run: document.getElementById('roomName') === null ? null : document.getElementById('roomName').textContent })");
  report.check("app: a click anywhere on a card of the launcher, its thumbnail too, opens the page with its run", opened["search"] == JSON("?room=runs/" + runs[0].file) && opened["run"] == JSON(runs[0].json["name"].asString()), opened.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherListsTheRoomsBeforeTheRuns(Report& report) const {
  const std::vector<CommittedFiles::File> rooms = _rooms.all();
  const auto                              page  = openLauncher(App::withoutPROMs());
  showAll(*page);
  const JSON shown    = page->evaluate(LAUNCHER_ROOM_CARDS);
  const JSON before   = page->evaluate("() => document.getElementById('rooms') !== null && (document.getElementById('rooms').compareDocumentPosition(document.getElementById('runs')) & Node.DOCUMENT_POSITION_FOLLOWING) !== 0");
  JSON       expected = JSON::array({});
  for (const CommittedFiles::File& room : rooms) {
    JSON details = JSON::array({});
    for (const JSON& machine : room.json["machines"].items()) {
      details.add(machine["label"]);
    }
    const JSON& description = room.json["description"];
    std::string unmarked    = description.kind() == JSON::Kind::STRING ? description.asString() : "";
    unmarked.erase(std::remove(unmarked.begin(), unmarked.end(), '`'), unmarked.end());
    JSON card = JSON::object({ { "href", "room.html?room=rooms/" + room.file }, { "name", room.json["name"] } });
    card.set("details", details);
    card.set("description", unmarked.empty() ? JSON() : JSON(unmarked));
    expected.add(card);
  }
  JSON got = JSON::object({ { "before", before } });
  got.set("shown", shown);
  report.check("app: the launcher shows a card for each room file of rooms/, in order, before the runs, the network-battleship room first, titled with its name linked to room.html with room=rooms/<file>, its description, and the labels of its Altos as details",
               !rooms.empty() && rooms[0].file == "network-battleship.json" && before.asBoolean() && shown == expected, got.stringify());
  report.check("app: the launcher's room cards are cards as the runs' are, of the same width",
               page->evaluate("() => document.querySelector('#rooms > li') !== null && document.querySelector('#rooms > li').getBoundingClientRect().width === document.querySelector('#runs > li').getBoundingClientRect().width").asBoolean(), "widths differ");
  page->click("#rooms > li h2 a");
  page->waitedForFunction("() => document.getElementById('roomName') !== null", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON opened = page->evaluate("() => location.pathname.split('/').pop() + location.search");
  report.check("app: a click on a room card opens the room page with its room", rooms.size() > 0 && opened == JSON("room.html?room=rooms/" + rooms[0].file), opened.stringify());
  checkNoPageErrors(report, page->errors());
}

JSON LauncherChecks::launcherTitlesWith(const App::Routes& routes, std::vector<std::string>& errors) const {
  const auto page = openLauncher(App::withoutPROMs(routes));
  page->waitedForFunction("() => document.querySelectorAll('#runs > li').length > 0", JSON(), App::STATUS_TIMEOUT_MILLIS);
  page->waitForNetworkIdle();
  const JSON                     titles     = page->evaluate(LAUNCHER_SECTION_TITLES);
  const std::vector<std::string> pageErrors = page->errors();
  errors.insert(errors.end(), pageErrors.begin(), pageErrors.end());
  return titles;
}

void LauncherChecks::testLauncherTitlesTheRoomsAndTheRunsWithAShortHelp(Report& report) const {
  std::vector<std::string> errors;
  const JSON               withRooms = launcherTitlesWith({}, errors);
  report.check("app: the launcher titles its rooms Rooms, with the short help Spaces with several Altos connected over Ethernet beside the title, and its runs Runs, with One Alto, each title over its cards, as the iOS app titles its sections",
               withRooms.stringify() == R"json({"rooms":{"title":"Rooms","help":"Spaces with several Altos connected over Ethernet","visible":true},"runs":{"title":"Runs","help":"One Alto","visible":true},"inOrder":true})json", withRooms.stringify());
  const JSON withoutRooms = launcherTitlesWith({ { "**/rooms/index.json", servedJSON("[]") } }, errors);
  report.check("app: with no room the launcher shows neither title, as the iOS app shows no section titles without rooms",
               !withoutRooms["rooms"].isNull() && !withoutRooms["rooms"]["visible"].asBoolean() && !withoutRooms["runs"]["visible"].asBoolean(), withoutRooms.stringify());
  checkNoPageErrors(report, errors);
}

JSON LauncherChecks::colorsOfTheEdgesBeside(const JSON& title, const Page& page, int width) {
  const auto edgeAt = [&title, &page](double x) {
    const JSON edge = JSON::object({ { "x", x }, { "y", std::ceil(title["y"].asNumber()) + 1 }, { "width", 4 }, { "height", std::floor(title["height"].asNumber()) - 2 } });
    return page.evaluate(COLORS_OF_A_PICTURE, Base64::encoded(page.screenshot(edge)));
  };
  return JSON::array({ edgeAt(0), edgeAt(width - 4) });
}

void LauncherChecks::testLauncherPutsTheTitlesOfAWideWindowOnStripsAsWideAsTheCards(Report& report) const {
  const int  width = 1600;
  const JSON look  = JSON::parse(R"json({"font":"20px","help":"15px","padding":"10px 10px","sides":[0,0],"textInset":16,"color":"rgb(18, 20, 23)","scrolls":false})json");
  const JSON beige = JSON::array({ JSON::array({ BEIGE }), JSON::array({ BEIGE }) });
  const auto page  = openLauncher(App::withoutPROMs({}), Device::window(width, 900));
  page->waitedForFunction("() => document.querySelectorAll('#runs > li').length > 0", JSON(), App::STATUS_TIMEOUT_MILLIS);
  page->waitForNetworkIdle();
  for (const std::string kind : { "rooms", "runs" }) {
    const JSON title = page->evaluate(SECTION_TITLE_LOOK, JSON::array({ "#" + kind + "Title", "#" + kind }));
    const JSON edges = colorsOfTheEdgesBeside(title, *page, width);
    report.check("app: on a wide window the title of the " + kind + " is, as on the iPad, on a strip with the side margins of the cards, taller and with a larger font, its text as far inside as the texts of a card",
                 title["look"] == look && edges == beige, title.stringify() + edges.stringify());
  }
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherSaysWhatIsWrongWithARoom(Report& report) const {
  const auto page = openLauncher(App::withoutPROMs({ { "**/rooms/index.json", servedJSON(R"json(["two-stations.json","nowhere.json"])json") }, { "**/rooms/nowhere.json", servedJSON(R"json({"name":"Nowhere","machines":[{"label":"Nope"}]})json") } }));
  page->waitedForFunction("() => document.getElementById('runsStatus').textContent !== ''", JSON(), App::STATUS_TIMEOUT_MILLIS);
  showAll(*page);
  JSON names = JSON::array({});
  const JSON cards = page->evaluate(LAUNCHER_ROOM_CARDS);
  for (const JSON& card : cards.items()) {
    names.add(card["name"]);
  }
  const std::string status = page->textContent("#runsStatus");
  JSON              shown  = JSON::object({ { "names", names } });
  shown.set("status", status);
  report.check("app: the launcher leaves out a room whose Alto is not a run and says why, as RoomCatalogue does",
               names.items().size() == 1 && status.find("machine 1 of the room nowhere.json has no drive0: it names the pack of drive 0, or null") != std::string::npos, shown.stringify());
  checkNoPageErrors(report, page->errors());
}

std::unique_ptr<Page> LauncherChecks::openLauncherWithRuns(const std::vector<std::pair<std::string, JSON>>& runs, const Device& device) const {
  JSON        files  = JSON::array({});
  App::Routes routes = { { "**/rooms/index.json", servedJSON("[]") } };
  for (const auto& [file, run] : runs) {
    files.add(file);
    routes.push_back({ "**/runs/" + file, App::servedRun(run) });
  }
  routes.insert(routes.begin(), { "**/runs/index.json", servedJSON(files.stringify()) });
  auto page = openLauncher(routes, device);
  page->waitedForFunction("() => document.querySelectorAll('#runs > li').length > 0 || document.getElementById('runsStatus').textContent !== ''", JSON(), App::STATUS_TIMEOUT_MILLIS);
  return page;
}

JSON LauncherChecks::launcherNames(const Page& page) {
  JSON names = JSON::array({});
  const JSON cards = page.evaluate(LAUNCHER_CARDS);
  for (const JSON& card : cards.items()) {
    names.add(card["name"]);
  }
  return names;
}

JSON LauncherChecks::namesAndFilters(const Page& page) {
  JSON shown = JSON::object({ { "names", launcherNames(page) } });
  shown.set("filters", page.evaluate(FILTERS));
  return shown;
}

std::unique_ptr<Page> LauncherChecks::openLauncherWithAMailRoomAndTwoRuns(const Device& device) const {
  auto page = openLauncher(App::withoutPROMs({
    { "**/runs/index.json", servedJSON(R"json(["games.json","xmsmall.json"])json") },
    { "**/runs/games.json", App::servedRun(JSON::parse(R"json({"name":"Games","description":"Alto games disk","topics":["games"],"commands":[{"label":"Maze War","text":"MazeWar"},{"label":"pinball","text":"pinball"}],"drive0":null})json")) },
    { "**/runs/xmsmall.json", App::servedRun(JSON::parse(R"json({"name":"Smalltalk-76","featured":true,"topics":["smalltalk","programming"],"drive0":null})json")) },
    { "**/rooms/index.json", servedJSON(R"json(["mail.json"])json") },
    { "**/rooms/mail.json", servedJSON(R"json({"name":"Mail","featured":true,"topics":["network"],"machines":[{"label":"One","drive0":null}]})json") }
  }), device);
  page->waitedForFunction("() => document.querySelectorAll('#rooms > li').length > 0", JSON(), App::STATUS_TIMEOUT_MILLIS);
  return page;
}

void LauncherChecks::testLauncherStartsOnTheHighlightsAndFiltersByIcon(Report& report) const {
  const auto page  = openLauncherWithAMailRoomAndTwoRuns();
  const JSON offered = page->evaluate(FILTERS);
  report.check("app: the launcher offers above its cards Highlights, chosen, All, and each icon that some card has, a button with its drawing and its name",
               offered.stringify() == R"json({"offered":["Highlights","All","Smalltalk","Games","Network","Programming"],"chosen":["Highlights"],"drawn":true})json", offered.stringify());
  const JSON first = page->evaluate(FOUND);
  report.check("app: the launcher shows first only the rooms and runs that say featured true",
               first.stringify() == R"json({"rooms":["Mail"],"runs":["Smalltalk-76"],"titles":[true,true],"found":[],"chosen":"Highlights","text":"","none":false})json", first.stringify());
  page->click("#filters button[data-filter=games]");
  const JSON games = page->evaluate(FOUND);
  report.check("app: a click on the button of an icon shows only the cards that have it, and the title of the rooms or of the runs only over some card",
               games.stringify() == R"json({"rooms":[],"runs":["Games"],"titles":[false,true],"found":[],"chosen":"Games","text":"","none":false})json", games.stringify());
  page->click(ALL);
  const JSON all = page->evaluate(FOUND);
  report.check("app: All shows every room and every run",
               all.stringify() == R"json({"rooms":["Mail"],"runs":["Games","Smalltalk-76"],"titles":[true,true],"found":[],"chosen":"All","text":"","none":false})json", all.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherFindsATextInTheCommandsToo(Report& report) const {
  const auto page = openLauncherWithAMailRoomAndTwoRuns();
  page->evaluate(SEARCH, "Pinball");
  const JSON pinball = page->evaluate(FOUND);
  report.check("app: a text searched in the launcher leaves the Highlights and finds the run with a command that has it, and its card says which",
               pinball.stringify() == R"json({"rooms":[],"runs":["Games"],"titles":[false,true],"found":["Command: pinball"],"chosen":"All","text":"Pinball","none":false})json", pinball.stringify());
  page->evaluate(SEARCH, "small");
  const JSON small = page->evaluate(FOUND);
  report.check("app: a text searched in the launcher finds the card whose name has it, with no command said",
               small.stringify() == R"json({"rooms":[],"runs":["Smalltalk-76"],"titles":[false,true],"found":[],"chosen":"All","text":"small","none":false})json", small.stringify());
  page->evaluate(SEARCH, "chess");
  const JSON chess = page->evaluate(FOUND);
  report.check("app: the launcher says that nothing is found when no card has the text",
               chess.stringify() == R"json({"rooms":[],"runs":[],"titles":[false,false],"found":[],"chosen":"All","text":"chess","none":true})json", chess.stringify());
  page->click("#filters button[data-filter=highlights]");
  const JSON highlights = page->evaluate(FOUND);
  report.check("app: a click on Highlights empties the text and shows them again",
               highlights.stringify() == R"json({"rooms":["Mail"],"runs":["Smalltalk-76"],"titles":[true,true],"found":[],"chosen":"Highlights","text":"","none":false})json", highlights.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherKeepsItsFiltersInThePhone(Report& report) const {
  const auto page = openLauncherWithAMailRoomAndTwoRuns(Device::IPHONE_15_PORTRAIT);
  const JSON fits = page->evaluate("() => { const button = document.querySelector('#filters button').getBoundingClientRect(); return { page: document.documentElement.scrollWidth <= window.innerWidth, tall: button.height >= 44, large: parseFloat(getComputedStyle(document.getElementById('search')).fontSize) >= 16 }; }");
  report.check("app: on a phone the filters scroll in their line and do not widen the page, their buttons are tall enough for a finger, and the text is large enough for iOS not to zoom in",
               fits.stringify() == R"json({"page":true,"tall":true,"large":true})json", fits.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherShowsTheBackgroundColorOfARunOnItsCard(Report& report) const {
  const std::vector<std::pair<std::string, JSON>> runs = {
    { "green.json", JSON::parse(R"json({"name":"Green","description":"Dark, type `?`","backgroundColor":"#24483e","drive0":null})json") },
    { "paper.json", JSON::parse(R"json({"name":"Paper","description":"Light, type `?`","backgroundColor":"#f3ead2","drive0":null})json") },
    { "plain.json", JSON::parse(R"json({"name":"Plain","description":"No color, type `?`","drive0":null})json") }
  };
  const Device      phone  = Device::window(390, 900);
  const std::string light  = "rgb(230, 232, 235)";
  const std::string dark   = "rgb(18, 20, 23)";
  const JSON        green  = JSON::object({ { "card", "rgb(36, 72, 62)" }, { "title", light }, { "description", light }, { "code", light } });
  const JSON        paper  = JSON::object({ { "card", "rgb(243, 234, 210)" }, { "title", dark }, { "description", dark }, { "code", light } });
  const JSON        plain  = JSON::object({ { "card", "rgb(27, 30, 35)" }, { "title", light }, { "description", light }, { "code", light } });
  const auto        page   = openLauncherWithRuns(runs);
  const JSON        wide   = page->evaluate(CARD_COLORS, "#runs > li");
  report.check("app: on a wide window the texts of the card of a run are light, on the dark panel, whatever its backgroundColor",
               wide.size() >= 3 && wide[0] == green && wide[1] == JSON::object({ { "card", "rgb(243, 234, 210)" }, { "title", light }, { "description", light }, { "code", light } }) && wide[2] == plain, wide.stringify());
  const auto        narrow = openLauncherWithRuns(runs, phone);
  const JSON        colors = narrow->evaluate(CARD_COLORS, "#runs > li");
  report.check("app: on a phone-wide window the launcher paints the card of a run with its backgroundColor, its texts dark on a light color and light on a dark one, its commands as always",
               colors.size() >= 2 && colors[0] == green && colors[1] == paper, colors.stringify());
  report.check("app: the launcher leaves the card of a run with no backgroundColor as it was", colors.size() >= 3 && colors[2] == plain, colors.stringify());
  checkNoPageErrors(report, page->errors());
  checkNoPageErrors(report, narrow->errors());
}

void LauncherChecks::testLauncherShowsTheNumberOfAltosOfARoomInACircle(Report& report) const {
  const JSON expected = JSON::parse(R"json([{"text":"3","title":"3 Altos","label":"3 Altos","circle":"24x24 true","first":true},null])json");
  for (const int width : { 1280, 390 }) {
    const auto page = openLauncher(App::withoutPROMs({
      { "**/rooms/index.json", servedJSON(R"json(["three.json"])json") },
      { "**/rooms/three.json", servedJSON(R"json({"name":"Three","topics":["games"],"machines":[{"label":"One","drive0":null},{"label":"Two","drive0":null},{"label":"Four","drive0":null}]})json") },
      { "**/runs/index.json", servedJSON(R"json(["alone.json"])json") },
      { "**/runs/alone.json", App::servedRun(JSON::parse(R"json({"name":"Alone","topics":["games"],"drive0":null})json")) }
    }), Device::window(width, 900));
    showAll(*page);
    page->waitedForFunction("() => document.querySelectorAll('#rooms > li, #runs > li').length >= 2", JSON(), App::STATUS_TIMEOUT_MILLIS);
    const JSON counts = page->evaluate(ALTO_COUNTS);
    report.check("app: in a window " + std::to_string(width) + " wide the launcher shows on the card of a room, first of its icons and in a circle as theirs, how many Altos it has, and nothing of it on the card of a run",
                 counts == expected, counts.stringify());
    checkNoPageErrors(report, page->errors());
  }
}

void LauncherChecks::testLauncherShowsTheBackgroundColorOfARoomOnItsCard(Report& report) const {
  const auto page = openLauncher(App::withoutPROMs({
    { "**/rooms/index.json", servedJSON(R"json(["paper.json","plain.json"])json") },
    { "**/rooms/paper.json", servedJSON(R"json({"name":"Paper","description":"Light, type `?`","backgroundColor":"#f3ead2","machines":[{"label":"One","drive0":null}]})json") },
    { "**/rooms/plain.json", servedJSON(R"json({"name":"Plain","description":"No color, type `?`","machines":[{"label":"One","drive0":null}]})json") }
  }), Device::window(390, 900));
  showAll(*page);
  page->waitedForFunction("() => document.querySelectorAll('#rooms > li').length >= 2", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const std::string light  = "rgb(230, 232, 235)";
  const std::string dark   = "rgb(18, 20, 23)";
  const JSON        paper  = JSON::object({ { "card", "rgb(243, 234, 210)" }, { "title", dark }, { "description", dark }, { "code", light } });
  const JSON        plain  = JSON::object({ { "card", "rgb(27, 30, 35)" }, { "title", light }, { "description", light }, { "code", light } });
  const JSON        colors = page->evaluate(CARD_COLORS, "#rooms > li");
  report.check("app: on a phone-wide window the launcher paints the card of a room with its backgroundColor, as a run's, and leaves the card of a room with none as it was",
               colors.size() == 2 && colors[0] == paper && colors[1] == plain, colors.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherShowsWhatADemoHasAsIconsOnItsCard(Report& report) const {
  const auto page = openLauncher(App::withoutPROMs({
    { "**/runs/index.json", servedJSON(R"json(["clock.json","games.json","music.json","plain.json","spruce.json"])json") },
    { "**/runs/clock.json", App::servedRun(JSON::parse(R"json({"name":"Clock","topics":["demos"],"snapshots":[{"label":"Ready","file":"snapshots/ready.snapshot"}],"drive0":null})json")) },
    { "**/runs/games.json", App::servedRun(JSON::parse(R"json({"name":"Games","topics":["games"],"utilityPort":"loudspeaker","drive0":null})json")) },
    { "**/runs/music.json", App::servedRun(JSON::parse(R"json({"name":"Music","topics":["smalltalk","programming"],"playsAudioDAC":true,"drive0":null})json")) },
    { "**/runs/plain.json", App::servedRun(JSON::parse(R"json({"name":"Plain","snapshots":[{"label":"Lost","file":"snapshots/lost.snapshot"}],"drive0":null})json")) },
    { "**/runs/spruce.json", App::servedRun(JSON::parse(R"json({"name":"Spruce","printer":"dover","drive0":null})json")) },
    { "**/app/snapshots.json", servedJSON(R"json(["snapshots/ready.snapshot"])json") },
    { "**/rooms/index.json", servedJSON(R"json(["both.json","lost.json"])json") },
    { "**/rooms/both.json", servedJSON(R"json({"name":"Both","topics":["system","tests","chips","network","office"],"snapshots":[{"label":"Ready","file":"snapshots/ready.snapshot"}],"machines":[{"label":"One","printer":"dover","drive0":null},{"label":"Two","playsAudioDAC":true,"drive0":null}]})json") },
    { "**/rooms/lost.json", servedJSON(R"json({"name":"Lost","snapshots":[{"label":"Lost","file":"snapshots/lost.snapshot"}],"machines":[{"label":"One","drive0":null}]})json") }
  }));
  page->waitedForFunction("() => document.querySelectorAll('#rooms > li').length >= 2 && document.querySelectorAll('#runs > li').length >= 5", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const auto icon = [](const std::string& title) { return R"json({"title":")json" + title + R"json(","label":")json" + title + R"json(","drawn":true,"square":true})json"; };
  const auto card = [](const std::string& icons) { return R"json({"icons":[)json" + icons + R"json(],"beforeTheDetails":true})json"; };
  const JSON runs = page->evaluate(CARD_ICONS, "#runs > li");
  report.check("app: the launcher draws on the card of a run, before its details, its topics, one or several, a loudspeaker when it has sound, through the audio DAC or the utility port, and a printer when it has a Dover, each with its name as tooltip and label, Ready to use only when snapshots.json lists one of its snapshots as saved, and nothing when it has none of them",
               runs.stringify() == "[" + card(icon("Ready to use") + "," + icon("Demos")) + "," + card(icon("Games") + "," + icon("Sound")) + "," + card(icon("Smalltalk") + "," + icon("Programming") + "," + icon("Sound")) + "," + card("") + "," + card(icon("Printer")) + "]", runs.stringify());
  const JSON rooms = page->evaluate(CARD_ICONS, "#rooms > li");
  report.check("app: the launcher draws on the card of a room its topics, in their order however its file lists them, the icons of all its Altos, and Ready to use only when snapshots.json lists one of its snapshots as saved",
               rooms.stringify() == "[" + card(icon("Ready to use") + "," + icon("Office") + "," + icon("Network") + "," + icon("Chips") + "," + icon("Tests") + "," + icon("System") + "," + icon("Sound") + "," + icon("Printer")) + "," + card("") + "]", rooms.stringify());
  const JSON drawings = page->evaluate(CARD_ICON_DRAWINGS, "#rooms > li:first-child");
  report.check("app: the launcher draws each icon of a card with a drawing of its own", drawings.stringify() == "8", drawings.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherLabelsTheBackports(Report& report) const {
  const auto page = openLauncher(App::withoutPROMs({
    { "**/runs/index.json", servedJSON(R"json(["full.json","native.json","partial.json"])json") },
    { "**/runs/full.json", App::servedRun(JSON::parse(R"json({"name":"Full","backport":"full","drive0":null})json")) },
    { "**/runs/native.json", App::servedRun(JSON::parse(R"json({"name":"Native","drive0":null})json")) },
    { "**/runs/partial.json", App::servedRun(JSON::parse(R"json({"name":"Partial","backport":"partial","drive0":null})json")) },
    { "**/rooms/index.json", servedJSON(R"json(["room.json"])json") },
    { "**/rooms/room.json", servedJSON(R"json({"name":"Room","backport":"partial","machines":[{"label":"One","drive0":null}]})json") }
  }));
  page->waitedForFunction("() => document.querySelectorAll('#rooms > li').length >= 1 && document.querySelectorAll('#runs > li').length >= 3", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON labels = page->evaluate(CARD_BACKPORT_LABELS);
  report.check("app: the launcher labels first, before the icons and the details, the card of a room or of a run that says a backport, Backport or Partial backport, and no other card",
               labels.stringify() == R"json([["Partial backport"],["Backport"],[],["Partial backport"]])json", labels.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherSaysWhatIsWrongWithAFeatured(Report& report) const {
  const auto page = openLauncherWithRuns({
    { "games.json", JSON::parse(R"json({"name":"Games","featured":true,"drive0":null})json") },
    { "josh.json", JSON::parse(R"json({"name":"Josh","drive0":null})json") },
    { "nulled.json", JSON::parse(R"json({"name":"Nulled","featured":null,"drive0":null})json") },
    { "said.json", JSON::parse(R"json({"name":"Said","featured":"yes","drive0":null})json") }
  });
  JSON shown = namesAndFilters(*page);
  shown.set("status", page->textContent("#runsStatus"));
  report.check("app: the launcher leaves out a run whose featured is not true or false and says why, as room.html says what is wrong with a run, one line a run",
               shown.stringify() == R"json({"names":["Games"],"filters":{"offered":["Highlights","All"],"chosen":["Highlights"],"drawn":true},"status":"the run runs/nulled.json says featured null: it is true or false\nthe run runs/said.json says featured \"yes\": it is true or false"})json", shown.stringify());
  const JSON lines = page->evaluate("() => getComputedStyle(document.getElementById('runsStatus')).whiteSpace");
  report.check("app: the launcher shows each problem on a line of its own", lines == JSON("pre-line"), lines.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherLeavesOutTheRunsOnTheUDPCable(Report& report) const {
  const auto page = openLauncherWithRuns({
    { "cabled.json", JSON::parse(R"json({"name":"Cabled","featured":true,"ethernet":"udp","drive0":null})json") },
    { "games.json", JSON::parse(R"json({"name":"Games","featured":true,"drive0":null})json") },
    { "josh.json", JSON::parse(R"json({"name":"Josh","ethernet":"none","drive0":null})json") }
  });
  JSON featured = namesAndFilters(*page);
  featured.set("status", page->textContent("#runsStatus"));
  report.check("app: the launcher leaves out a run whose Alto is plugged into the UDP cable, which room.html refuses and says nothing about it: the iOS app runs it",
               featured.stringify() == R"json({"names":["Games"],"filters":{"offered":["Highlights","All"],"chosen":["Highlights"],"drawn":true},"status":""})json", featured.stringify());
  page->click(ALL);
  const JSON all = launcherNames(*page);
  report.check("app: All leaves out the runs on the UDP cable too", all.stringify() == R"json(["Games","Josh"])json", all.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherShowsTheDescriptionButNotTheHelpOfARun(Report& report) const {
  const JSON described = JSON::parse(R"json({"name":"Described","description":"What this run is","help":"Type ? at the Executive.","drive0":null})json");
  const auto page      = openLauncher({ { "**/runs/index.json", servedJSON(R"json(["described.json","plain.json"])json") }, { "**/runs/described.json", App::servedRun(described) }, { "**/runs/plain.json", App::servedRun(JSON::parse(R"json({"name":"Plain","drive0":null})json")) } });
  showAll(*page);
  page->waitedForFunction("() => document.querySelectorAll('#runs > li').length >= 2", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON shown = page->evaluate("help => Array.from(document.querySelectorAll('#runs > li')).map(card => ({ description: card.querySelector('.description') === null ? null : card.querySelector('.description').textContent, help: card.textContent.includes(help) }))", described["help"]);
  report.check("app: the launcher shows the description of a run under its link, and nothing for a run with none, but not its help, which only the page of the run shows",
               shown.stringify() == R"json([{"description":"What this run is","help":false},{"description":null,"help":false}])json", shown.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherClampsTheTitleAndDescriptionOfACardToTwoLines(Report& report) const {
  const std::string description = _runs.named("animation.json")["description"].asString();
  const auto        page        = openLauncher({ { "**/runs/index.json", servedJSON(R"json(["long.json"])json") }, { "**/runs/long.json", App::servedRun(JSON::object({ { "name", LONG_NAME }, { "description", description }, { "drive0", JSON() } })) } }, Device::window(1440, 900));
  showAll(*page);
  page->waitedForFunction("() => document.querySelector('#runs .description') !== null", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON  shown    = page->evaluate(SHOWN_LINES_OF_THE_FIRST_CARD);
  std::string unmarked = description;
  unmarked.erase(std::remove(unmarked.begin(), unmarked.end(), '`'), unmarked.end());
  JSON expected = JSON::parse(R"json({"title":{"lines":2,"clipped":true},"description":{"lines":2,"clipped":true}})json");
  expected.set("tooltip", LONG_NAME + "\n" + unmarked);
  report.check("app: the launcher clamps the title and the description of a card to two lines, so the cards of a row are about as tall, and gives the whole title and description as the tooltip of its link",
               shown == expected, shown.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherShowsTheCommandsOfARunInMonospace(Report& report) const {
  const auto page = openLauncher({ { "**/runs/index.json", servedJSON(R"json(["marked.json"])json") }, { "**/runs/marked.json", App::servedRun(JSON::object({ { "name", "Marked" }, { "description", MARKED_HELP }, { "drive0", JSON() } })) } });
  showAll(*page);
  page->waitedForFunction("() => document.querySelector('#runs .description') !== null", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON shown = page->evaluate(SHOWN_MARKED_TEXT, "#runs .description");
  report.check("app: the launcher shows each command of a description, between backticks in the run, in monospace with no backticks, and the rest as plain text, never as HTML",
               shown == JSON::parse(EXPECTED_MARKED_TEXT), shown.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testAppShowsTheCommandsOfTheRunInMonospace(Report& report) const {
  const App app(_tests, "?room=runs/marked.json", App::withoutPROMs({ { "**/runs/marked.json", App::servedRun(JSON::object({ { "name", "Marked" }, { "description", MARKED_HELP }, { "help", MARKED_HELP }, { "drive0", JSON() } })) } }));
  app.statusOnceSettled();
  const JSON shown    = JSON::array({ app.page().evaluate(SHOWN_MARKED_TEXT, "#roomPanelDescription"), app.page().evaluate(SHOWN_MARKED_TEXT, "#roomGuide") });
  const JSON expected = JSON::array({ JSON::parse(EXPECTED_MARKED_TEXT), JSON::parse(EXPECTED_MARKED_TEXT) });
  report.check("app: shows each command of the run's description or help, between backticks in the run, in monospace with no backticks, and the rest as plain text, never as HTML",
               shown == expected, shown.stringify());
  app.checkNoPageErrors(report);
}

LauncherChecks::Thumbnails LauncherChecks::launcherThumbnails(const std::vector<JSON>& runs, const App::Routes& routes) const {
  JSON        files     = JSON::array({});
  App::Routes allRoutes;
  for (const JSON& run : runs) {
    files.add(run["name"].asString() + ".json");
  }
  allRoutes.push_back({ "**/runs/index.json", servedJSON(files.stringify()) });
  for (const JSON& run : runs) {
    allRoutes.push_back({ "**/runs/" + run["name"].asString() + ".json", App::servedRun(run) });
  }
  allRoutes.insert(allRoutes.end(), routes.begin(), routes.end());
  const auto page = openLauncher(allRoutes);
  showAll(*page);
  page->waitedForFunction("count => document.querySelectorAll('#runs > li').length >= count", JSON(runs.size()), App::STATUS_TIMEOUT_MILLIS);
  page->waitForNetworkIdle();
  const JSON               shown = page->evaluate(LAUNCHER_THUMBNAILS);
  std::vector<std::string> fetched;
  for (const std::string& request : page->requests()) {
    if (request.find("/screenshots/") != std::string::npos) {
      fetched.push_back(request);
    }
  }
  std::sort(fetched.begin(), fetched.end());
  return { shown, fetched, page->errors() };
}

void LauncherChecks::testLauncherShowsTheScreenshotOfARun(Report& report) const {
  const JSON pictured = JSON::parse(R"json({"name":"pictured","screenshot":"screenshots/pictured.png","drive0":null})json");
  const JSON missing  = JSON::parse(R"json({"name":"missing","screenshot":"screenshots/missing.png","drive0":null})json");
  const JSON unsaved  = JSON::parse(R"json({"name":"unsaved","screenshot":"screenshots/unsaved.png","drive0":null})json");
  const JSON plain    = JSON::parse(R"json({"name":"plain","drive0":null})json");
  const Thumbnails listed = launcherThumbnails({ missing, pictured, plain, unsaved }, {
    { "**/app/screenshots.json", servedJSON(R"json(["screenshots/pictured.png","screenshots/missing.png"])json") },
    { "**/screenshots/pictured.png", servedPNG() },
    { "**/screenshots/missing.png", Route::notFound() }
  });
  const std::string expected = "[" + NO_SCREENSHOT_CARD + R"json(,{"thumbnailFirst":true,"images":[{"src":"screenshots/pictured.png","loaded":true,"inThumbnail":true}],"text":""},)json" + NO_SCREENSHOT_CARD + "," + NO_SCREENSHOT_CARD + "]";
  report.check("app: the launcher shows the screenshot of a run, as the thumbnail on top of its own card, and \"No screenshot\" there for a run with no screenshot, one not saved or one that cannot be fetched",
               listed.shown.stringify() == expected, listed.shown.stringify());
  report.check("app: the launcher asks only for the screenshots that the runs name and screenshots.json lists as saved, so a run whose screenshot is not saved asks for nothing",
               listed.fetched == std::vector<std::string>({ "/app/screenshots/missing.png", "/app/screenshots/pictured.png" }), BrowserTests::json(listed.fetched));
  const Thumbnails unlisted = launcherThumbnails({ pictured, plain }, { { "**/app/screenshots.json", Route::notFound() }, { "**/screenshots/pictured.png", servedPNG() } });
  JSON             got      = JSON::object({ { "shown", unlisted.shown } });
  got.set("fetched", JSON::parse(BrowserTests::json(unlisted.fetched)));
  got.set("errors", JSON::parse(BrowserTests::json(unlisted.errors)));
  report.check("app: with no screenshots.json, as from a server that is not serve-wasm.sh, the launcher asks for no screenshot and shows No screenshot on every card",
               unlisted.fetched.empty() && unlisted.shown.stringify() == "[" + NO_SCREENSHOT_CARD + "," + NO_SCREENSHOT_CARD + "]", got.stringify());
  std::vector<std::string> errors = listed.errors;
  errors.insert(errors.end(), unlisted.errors.begin(), unlisted.errors.end());
  checkNoPageErrors(report, errors);
}

LauncherChecks::RoomThumbnails LauncherChecks::launcherRoomThumbnails(const std::vector<JSON>& runs, const std::vector<std::pair<std::string, JSON>>& rooms, const App::Routes& routes) const {
  JSON runFiles  = JSON::array({});
  JSON roomFiles = JSON::array({});
  for (const JSON& run : runs) {
    runFiles.add(run["name"].asString() + ".json");
  }
  for (const auto& [file, room] : rooms) {
    roomFiles.add(file);
  }
  App::Routes allRoutes = App::withoutPROMs({ { "**/runs/index.json", servedJSON(runFiles.stringify()) } });
  for (const JSON& run : runs) {
    allRoutes.push_back({ "**/runs/" + run["name"].asString() + ".json", App::servedRun(run) });
  }
  allRoutes.push_back({ "**/rooms/index.json", servedJSON(roomFiles.stringify()) });
  for (const auto& [file, room] : rooms) {
    allRoutes.push_back({ "**/rooms/" + file, App::servedRun(room) });
  }
  allRoutes.insert(allRoutes.end(), routes.begin(), routes.end());
  const auto page = openLauncher(allRoutes);
  showAll(*page);
  page->waitedForFunction("count => document.querySelectorAll('#rooms > li').length >= count", JSON(rooms.size()), App::STATUS_TIMEOUT_MILLIS);
  page->waitForNetworkIdle();
  const JSON shown = page->evaluate(LAUNCHER_ROOM_THUMBNAILS);
  const JSON sizes = page->evaluate(ROOM_AND_RUN_THUMBNAIL_SIZES);
  return { shown, sizes, screenshotsAskedFor(*page), page->errors() };
}

std::vector<std::string> LauncherChecks::screenshotsAskedFor(const Page& page) {
  std::vector<std::string> fetched;
  for (const std::string& request : page.requests()) {
    if (request.find("/screenshots/") != std::string::npos && std::find(fetched.begin(), fetched.end(), request) == fetched.end()) {
      fetched.push_back(request);
    }
  }
  std::sort(fetched.begin(), fetched.end());
  return fetched;
}

std::pair<std::string, JSON> LauncherChecks::roomOf(const std::string& file, const std::vector<JSON>& runs) {
  JSON machines = JSON::array({});
  for (const JSON& run : runs) {
    JSON machine = run;
    machine.set("label", run["name"]);
    machines.add(machine);
  }
  JSON room = JSON::object({ { "name", file } });
  room.set("machines", machines);
  return { file + ".json", room };
}

void LauncherChecks::testLauncherShowsOnARoomTheScreenshotOfItsFirstAlto(Report& report) const {
  const JSON                                      pictured = JSON::parse(R"json({"name":"pictured","screenshot":"screenshots/pictured.png","drive0":null})json");
  const JSON                                      unsaved  = JSON::parse(R"json({"name":"unsaved","screenshot":"screenshots/unsaved.png","drive0":null})json");
  const JSON                                      plain    = JSON::parse(R"json({"name":"plain","drive0":null})json");
  const std::vector<JSON>                         runs     = { pictured, unsaved, plain };
  const std::vector<std::pair<std::string, JSON>> rooms    = { roomOf("pictured-first", { pictured, plain }), roomOf("plain-first", { plain, pictured }), roomOf("unsaved-first", { unsaved, pictured }) };
  const RoomThumbnails                            listed   = launcherRoomThumbnails(runs, rooms, { { "**/app/screenshots.json", servedJSON(R"json(["screenshots/pictured.png"])json") }, { "**/screenshots/pictured.png", servedPNG() } });
  const std::string                               expected = R"json([{"thumbnailFirst":true,"images":[{"src":"screenshots/pictured.png","loaded":true,"inThumbnail":true}],"text":""},)json" + NO_SCREENSHOT_CARD + "," + NO_SCREENSHOT_CARD + "]";
  report.check("app: the launcher shows on a room's card, as the iOS app does, the screenshot of its first Alto's run as the thumbnail on top of the card, and \"No screenshot\" there for a room whose first Alto's run has no screenshot or one not saved",
               listed.shown.stringify() == expected, listed.shown.stringify());
  report.check("app: the launcher asks for a room's screenshot only when screenshots.json lists it as saved",
               listed.fetched == std::vector<std::string>({ "/app/screenshots/pictured.png" }), BrowserTests::json(listed.fetched));
  report.check("app: a room's thumbnail is the size of a run's", listed.sizes["room"] == listed.sizes["run"], listed.sizes.stringify());
  const RoomThumbnails unlisted = launcherRoomThumbnails(runs, { rooms[0] }, { { "**/app/screenshots.json", Route::notFound() }, { "**/screenshots/pictured.png", servedPNG() } });
  JSON                 got      = JSON::object({ { "shown", unlisted.shown } });
  got.set("fetched", JSON::parse(BrowserTests::json(unlisted.fetched)));
  report.check("app: with no screenshots.json the launcher asks for no room screenshot and shows No screenshot on every room card",
               unlisted.fetched.empty() && unlisted.shown.stringify() == "[" + NO_SCREENSHOT_CARD + "]", got.stringify());
  std::vector<std::string> errors = listed.errors;
  errors.insert(errors.end(), unlisted.errors.begin(), unlisted.errors.end());
  checkNoPageErrors(report, errors);
}

std::pair<std::string, JSON> LauncherChecks::roomShownBy(const std::string& file, const std::string& screenshot, const std::vector<JSON>& runs) {
  std::pair<std::string, JSON> room = roomOf(file, runs);
  room.second.set("screenshot", screenshot);
  return room;
}

void LauncherChecks::testLauncherShowsOnARoomTheScreenshotTheRoomSays(Report& report) const {
  const JSON                                      pictured = JSON::parse(R"json({"name":"pictured","screenshot":"screenshots/pictured.png","drive0":null})json");
  const std::vector<std::pair<std::string, JSON>> rooms    = { roomShownBy("lost", "screenshots/lost.png", { pictured }), roomShownBy("maze", "screenshots/maze.png", { pictured }) };
  const RoomThumbnails                            listed   = launcherRoomThumbnails({ pictured }, rooms, { { "**/app/screenshots.json", servedJSON(R"json(["screenshots/pictured.png","screenshots/maze.png"])json") }, { "**/screenshots/*.png", servedPNG() } });
  const std::string                               expected = "[" + NO_SCREENSHOT_CARD + R"json(,{"thumbnailFirst":true,"images":[{"src":"screenshots/maze.png","loaded":true,"inThumbnail":true}],"text":""}])json";
  report.check("app: the launcher shows on the card of a room that says a screenshot that screenshot, instead of its first Alto's, and \"No screenshot\" when screenshots.json does not list it as saved",
               listed.shown.stringify() == expected, listed.shown.stringify());
  checkNoPageErrors(report, listed.errors);
}

LauncherChecks::Boxes LauncherChecks::launcherBoxesAt(int width, const App::Routes& routes, const std::string& layout) const {
  const auto page = openLauncher(routes, Device::window(width, 900));
  showAll(*page);
  page->waitedForFunction("() => document.querySelectorAll('#runs > li').length >= 5 && document.querySelector('#runs .thumbnail img') !== null", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON boxes = page->evaluate(CARD_BOXES);
  return { boxes, page->evaluate(layout, JSON::array({ boxes, SMALL_THUMBNAIL_PIXELS })).asBoolean(), page->errors() };
}

void LauncherChecks::testLauncherShowsTheRunsAsAGridOfCards(Report& report) const {
  const std::vector<std::string> files  = { "a.json", "b.json", "c.json", "d.json", "e.json" };
  App::Routes                    routes = { { "**/runs/index.json", servedJSON(R"json(["a.json","b.json","c.json","d.json","e.json"])json") }, { "**/app/screenshots.json", servedJSON(R"json(["screenshots/0.png","screenshots/2.png","screenshots/4.png"])json") }, { "**/screenshots/*.png", servedPNG() } };
  for (size_t index = 0; index < files.size(); index++) {
    JSON run = JSON::object({ { "name", "Run " + std::to_string(index) }, { "description", "A run" }, { "help", index == 0 ? "A longer help that takes more than one line in a card of the grid, to see that the cards stay aligned." : "Type `?`" } });
    if (index % 2 == 0) {
      run.set("screenshot", "screenshots/" + std::to_string(index) + ".png");
    }
    run.set("drive0", "contralto2/Disks/" + std::to_string(index) + ".dsk");
    routes.push_back({ "**/runs/" + files[index], App::servedRun(run) });
  }
  const Boxes wide = launcherBoxesAt(1280, routes, GRID_OF_CARDS);
  report.check("app: on a wide window the launcher lays out its cards as a grid, at least three a row, all of one width, each with the shape of the Alto screen, 606 x 808, filled by its thumbnail, with or without a screenshot, its texts over the bottom of it, without the details",
               wide.laidOut, wide.boxes.stringify());
  const Boxes tablet = launcherBoxesAt(834, routes, GRID_OF_CARDS);
  report.check("app: on a window as wide as an 11-inch iPad upright the launcher puts three of those cards a row, as the iOS app does",
               tablet.laidOut && tablet.boxes["cards"][3]["card"]["left"] == tablet.boxes["cards"][0]["card"]["left"], tablet.boxes.stringify());
  const auto page = openLauncher(routes, Device::window(1280, 900));
  showAll(*page);
  page->waitedForFunction("() => { const picture = document.querySelector('#runs .thumbnail img'); return picture !== null && picture.naturalWidth > 0; }", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON panel = page->evaluate(PANEL_OVER_THE_SCREENSHOT);
  report.check("app: on a wide window a card of the launcher shows its whole screenshot, its texts on a dark panel at 70 % that blurs it softly, and opens from the screenshot and from the panel",
               panel == JSON::parse(R"json({"wholePicture":true,"color":"rgba(18, 20, 23, 0.7)","blur":"blur(1.5px)","behindTheTexts":true,"opensAnywhere":true})json"), panel.stringify());
  const Boxes narrow = launcherBoxesAt(390, routes, LIST_OF_ROWS);
  report.check("app: on a phone-wide window the launcher shows its runs as a list of rows, one under the other, each with a small thumbnail in the 3:4 of the whole Alto screen beside its title and its details, with no sideways scrolling",
               narrow.laidOut, narrow.boxes.stringify());
  std::vector<std::string> errors = wide.errors;
  errors.insert(errors.end(), tablet.errors.begin(), tablet.errors.end());
  errors.insert(errors.end(), narrow.errors.begin(), narrow.errors.end());
  checkNoPageErrors(report, errors);
}

std::unique_ptr<Page> LauncherChecks::openLauncherWithARun(const Device& device) const {
  return openLauncherWithRuns({ { "games.json", JSON::parse(R"json({"name":"Games","featured":true,"drive0":null})json") } }, device);
}

bool LauncherChecks::saysWhatItGaveInATabOfItsOwn(const JSON& credit) {
  const std::string& href = credit["href"].asString();
  return credit["name"] != JSON("") && credit["contribution"] != JSON("") && (href.rfind("http:", 0) == 0 || href.rfind("https:", 0) == 0) && credit["target"] == JSON("_blank") && credit["rel"] == JSON("noopener");
}

JSON LauncherChecks::folds(bool creditsShown, bool originsShown) {
  return JSON::object({ { "credits", JSON::object({ { "title", "Credits" }, { "shown", creditsShown } }) },
                        { "origins", JSON::object({ { "title", "Where each pack and PROM comes from" }, { "shown", originsShown } }) } });
}

void LauncherChecks::testLauncherFoldsTheCreditsAndTheOrigins(Report& report) const {
  const auto page   = openLauncherWithARun();
  const JSON opened = page->evaluate(FOLDS);
  report.check("app: the launcher opens with the credits and where each pack and PROM comes from folded, only their titles in sight", opened == folds(false, false), opened.stringify());
  page->click("#origins > summary");
  const JSON origins = page->evaluate(FOLDS);
  report.check("app: a click on where each pack and PROM comes from unfolds it, and not the credits", origins == folds(false, true), origins.stringify());
  page->click("#origins > summary");
  page->click("#credits > summary");
  const JSON credits = page->evaluate(FOLDS);
  report.check("app: a second click folds it again, and a click on the credits unfolds only them", credits == folds(true, false), credits.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherUnfoldsTheCreditsItIsLinkedTo(Report& report) const {
  const auto page = openLauncherWithARun();
  page->click("#openCredits");
  page->click("#credits > summary");
  page->click("#openCredits");
  const JSON again = page->evaluate(FOLDS);
  report.check("app: Credits, in the header of the launcher, unfolds the credits, also once they were folded by hand", again == folds(true, false), again.stringify());
  page->click("#credits > summary");
  page->evaluate(FOLLOW_ANOTHER_LINK_TO_THE_CREDITS);
  const JSON followed = page->evaluate(FOLDS);
  report.check("app: any other link of the launcher to the credits unfolds them too", followed == folds(true, false), followed.stringify());
  checkNoPageErrors(report, page->errors());
  const auto linked = _tests.newPage();
  linked->goTo("/app/#credits");
  const JSON landed = linked->evaluate(FOLDS);
  report.check("app: a link to the credits of the launcher opens it with them unfolded", landed == folds(true, false), landed.stringify());
  checkNoPageErrors(report, linked->errors());
}

void LauncherChecks::testLauncherShowsTheCredits(Report& report) const {
  const auto page = openLauncherWithARun();
  page->click("#openCredits");
  const JSON shown = page->evaluate(CREDITS);
  report.check("app: Credits, in the header of the launcher, goes to the credits under the runs, which say where the PROMs and packs are downloaded from",
               shown["introduction"].asString().find("download") != std::string::npos && shown["inView"].asBoolean() && shown["path"] == JSON("/app/#credits"), shown.stringify());
  const std::vector<JSON>& credits   = shown["credits"].items();
  const auto               bitsavers = std::find_if(credits.begin(), credits.end(), [](const JSON& credit) { return credit["href"] == JSON("http://www.bitsavers.org/bits/Xerox/Alto/"); });
  report.check("app: each credit names its site, says what it gave and links to it in a tab of its own",
               bitsavers != credits.end() && (*bitsavers)["name"] == JSON("Bitsavers: PROMs and packs") && (*bitsavers)["contribution"].asString().find("PROM dumps") != std::string::npos &&
               std::all_of(credits.begin(), credits.end(), saysWhatItGaveInATabOfItsOwn), shown["credits"].stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherShowsWhereEachPackAndPROMComesFrom(Report& report) const {
  const auto page = openLauncherWithARun();
  page->click("#origins > summary");
  const JSON               shown   = page->evaluate(ORIGINS);
  const std::vector<JSON>& origins = shown["origins"].items();
  const JSON               gypsy   = JSON::parse(R"json({"name":"gypsy.dsk","site":"Computer History Museum: PARC archive","href":"https://xeroxparcarchive.computerhistory.org/ivy/fiala/bitblt/mott/.index.html","target":"_blank","rel":"noopener","account":"Assembled by Interim: the files of Gypsy, on a copy of ContrAlto 2's music.dsk, whose OS is of 1975."})json");
  report.check("app: under the credits the launcher says where each pack and PROM comes from: its name, the site, linked in a tab of its own, and what was done to it",
               shown["title"] == JSON("Where each pack and PROM comes from") && shown["introduction"].asString().find("Xerox PARC") != std::string::npos && std::find(origins.begin(), origins.end(), gypsy) != origins.end() &&
               std::any_of(origins.begin(), origins.end(), [](const JSON& origin) { return origin["name"] == JSON("PROMs of the Alto II XM"); }), shown.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherShowsTheCreditsOnAPhone(Report& report) const {
  const auto               page    = openLauncherWithARun(Device::window(375, 667));
  const JSON               shown   = page->evaluate(CREDITS_AND_HEADER_LINKS);
  const std::vector<JSON>& heights = shown["linkHeights"].items();
  report.check("app: on a phone-wide window the credits and the links of the header, each on one line, fit with no sideways scrolling",
               shown["credits"].asNumber() > 0 && !shown["overflows"].asBoolean() && std::all_of(heights.begin(), heights.end(), [](const JSON& height) { return height == JSON(Device::TAP_TARGET_PIXELS); }), shown.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherShowsTheGeneralHelp(Report& report) const {
  const auto page = openLauncherWithARun();
  page->waitedForFunction(HELP_IS_SHOWN, JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON before = page->evaluate(HELP_PANEL);
  page->click("#openHelp");
  const JSON opened = page->evaluate(HELP_PANEL);
  page->evaluate("() => { document.querySelector('#lobbyUsingInterim').lastElementChild.scrollIntoView({ block: 'end' }); }");
  const JSON scrolled = page->evaluate(HELP_PANEL);
  page->click("#closeLobbyHelp");
  const JSON closedByItsButton = page->evaluate(HELP_PANEL);
  const JSON shown             = JSON::object({ { "before", before }, { "opened", opened }, { "scrolled", scrolled }, { "closedByItsButton", closedByItsButton } });
  report.check("app: the × at the top left of the general help, always in sight, closes it",
               opened["close"] == JSON(true) && scrolled["close"] == JSON(true) && closedByItsButton["shown"] == JSON(false) && closedByItsButton["expanded"] == JSON("false"), shown.stringify());
  report.check("app: Using Interim, in the header of the launcher, shows the general help with the drawing of the Alto's keyboard, under the same name",
               before["shown"] == JSON(false) && before["expanded"] == JSON("false") && opened["shown"] == JSON(true) && opened["expanded"] == JSON("true") && opened["drawing"] == JSON(true) && opened["name"] == JSON("Using Interim") && opened["title"] == JSON("Using Interim"), shown.stringify());
  report.check("app: the general help is a panel as wide as the one of a room, with nothing seen through it",
               opened["ground"] == JSON("rgb(18, 20, 23)") && opened["width"] == JSON(417), shown.stringify());
  report.check("app: the general help opens the keyboard demo in a tab of its own, so a room keeps running",
               opened["demo"] == JSON::object({ { "href", "room.html?room=runs/keytest.json" }, { "target", "_blank" } }), shown.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherTellsWhatInterimIsFromItsIcon(Report& report) const {
  for (const Device& device : { Device::window(1280, 800), Device::window(375, 667) }) {
    const auto page = openLauncherWithARun(device);
    page->waitedForFunction(ABOUT_INTERIM_IS_READY, JSON(), App::STATUS_TIMEOUT_MILLIS);
    const JSON before = page->evaluate(ABOUT_INTERIM);
    page->click("#openInterim");
    const JSON opened = page->evaluate(ABOUT_INTERIM);
    page->click("#closeInterim");
    const JSON closed = page->evaluate(ABOUT_INTERIM);
    const JSON shown  = JSON::object({ { "before", before }, { "opened", opened }, { "closed", closed } });
    report.check("app: the launcher shows the icon of Interim before its title, a button called About Interim, with no sideways scrolling and the title no taller than a button for a finger",
                 before["drawn"] == JSON(true) && before["name"] == JSON("About Interim") && before["beforeTitle"] == JSON(true) && before["overflows"] == JSON(false) && before["titleHeight"].asNumber() <= Device::TAP_TARGET_PIXELS, shown.stringify());
    report.check("app: the icon opens the text about Interim, with its picture and its version, and the × at its top left, ready for the keyboard, closes it",
                 before["open"] == JSON(false) && opened["open"] == JSON(true) && opened["picture"] == JSON(true) && opened["focused"] == JSON("closeInterim") && opened["close"] == JSON::object({ { "name", "Close" }, { "atTheTopLeft", true } }) && opened["version"].asString().rfind("Version ", 0) == 0 && closed["open"] == JSON(false), shown.stringify());
    checkNoPageErrors(report, page->errors());
  }
}

void LauncherChecks::testTheDoorsOfTheTextAboutInterimLeadToTheMuseumTheHelpAndTheCredits(Report& report) const {
  const auto page = openLauncherWithARun();
  page->waitedForFunction(ABOUT_INTERIM_IS_READY, JSON(), App::STATUS_TIMEOUT_MILLIS);
  for (const std::string door : { "#about", "#credits", "#lobbyHelp" }) {
    page->click("#openInterim");
    page->click("#aboutInterim a.door[href='" + door + "']");
    const JSON shown  = page->evaluate(ABOUT_INTERIM);
    const bool isHelp = door == "#lobbyHelp";
    report.check("app: the door " + door + " of the text about Interim closes it and leads there",
                 shown["open"] == JSON(false) && shown["help"] == JSON(isHelp) && shown["path"] == JSON("/app/" + (isHelp ? "#credits" : door)), shown.stringify());
  }
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherTellsWhatTheAltoWas(Report& report) const {
  const auto page = openLauncherWithARun();
  page->waitedForFunction(ABOUT_IS_SHOWN, JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON folded = page->evaluate(ABOUT);
  page->click("#about summary");
  const JSON unfolded = page->evaluate(ABOUT);
  const JSON shown    = JSON::object({ { "folded", folded }, { "unfolded", unfolded } });
  report.check("app: the launcher tells above the rooms what the Alto was, its first paragraph in sight and the rest when the user unfolds it",
               folded["title"] == JSON("A museum you can use") && folded["aboveRooms"] == JSON(true) && folded["lead"] == JSON(true) && folded["rest"] == JSON(false) && unfolded["rest"] == JSON(true) && unfolded["overflows"] == JSON(false), shown.stringify());
  report.check("app: the text on the Alto links to its article in Wikipedia, and every link of it but the one to the Encyclopedia opens in a tab of its own",
               folded["alto"] == JSON("https://en.wikipedia.org/wiki/Xerox_Alto") && folded["ownTabs"] == JSON(true), shown.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testLauncherOpensAFileFromTheComputer(Report& report) const {
  const TemporaryFolder folder;
  const auto            page = openLauncher({});
  report.check("app: the launcher has a button, Open…, to open a room, a run or a snapshot from the computer", page->textContent("#openRun") == "Open…", page->textContent("#openRun"));
  page->chooseFile("#openRun", folder.write("mine.json", R"json({"drive0": null, "controlRAM": "2K"})json"));
  page->waitedForFunction("() => document.getElementById('roomStatus') !== null && document.getElementById('roomStatus').textContent.startsWith('Not started')", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON opened = page->evaluate("() => ({ path: location.pathname + location.search, status: document.getElementById('roomStatus').textContent })");
  report.check("app: the file chosen in the launcher opens in room.html", opened == JSON::object({ { "path", "/app/room.html?opened=mine.json" }, { "status", "Not started: the run mine.json says controlRAM \"2K\": it is \"1K\" or \"3K\"" } }), opened.stringify());
  checkNoPageErrors(report, page->errors());
}

void LauncherChecks::testAltoPageGoesToTheRunInTheRoomPage(Report& report) const {
  const std::vector<std::pair<std::string, std::string>> addresses = { { "/app/alto.html?run=runs/games.json", "/app/room.html?room=runs/games.json" }, { "/app/alto.html", "/app/room.html" } };
  for (const auto& [old, address] : addresses) {
    const auto page = _tests.newPage();
    page->route("**/ROM/AltoII/*", Route::notFound());
    page->goTo("/app/");
    const JSON launcher = page->evaluate("() => history.length");
    page->goTo(old);
    page->waitedForFunction("() => location.pathname === '/app/room.html' && window.interimReady === true", JSON(), App::STATUS_TIMEOUT_MILLIS);
    const JSON shown = page->evaluate("() => ({ address: location.pathname + location.search, history: history.length })");
    report.check("app: " + old + ", an address saved before the runs opened in room.html, goes to " + address + ", and Back does not return to it", shown["address"] == JSON(address) && shown["history"] == JSON(launcher.asNumber() + 1), shown.stringify());
    checkNoPageErrors(report, page->errors());
  }
}

void LauncherChecks::testAppLinksToTheLauncher(Report& report) const {
  const App  app(_tests, "", App::withoutPROMs());
  const JSON link = app.page().evaluate("() => { const lobby = document.getElementById('roomLobby'); return lobby === null ? null : { href: lobby.getAttribute('href'), text: lobby.textContent }; }");
  report.check("app: links to the lobby, the root page of the site", !link.isNull() && link["href"] == JSON("./") && link["text"] == JSON("Lobby"), link.stringify());
  if (!link.isNull()) {
    app.page().evaluate("() => openThePanel()");
    app.page().click("#roomLobby");
    app.page().waitedForFunction("() => location.pathname === '/app/'", JSON(), App::STATUS_TIMEOUT_MILLIS);
    app.page().waitForLoad();
  }
  const std::string title = app.page().title();
  report.check("app: the link opens the lobby", title == "Interim Alto Lobby", JSON(title).stringify());
  const JSON heading = app.page().evaluate("() => document.querySelector('h1').textContent");
  report.check("app: the lobby shows its name in its header", heading == JSON("Interim Alto Lobby"), heading.stringify());
  app.checkNoPageErrors(report);
}

std::string LauncherChecks::iconSizes(const std::string& bytes) {
  const auto byte     = [&bytes](size_t at) { return static_cast<unsigned>(static_cast<unsigned char>(bytes[at])); };
  const auto bigEnd32 = [&byte](size_t at) { return (byte(at) << 24) | (byte(at + 1) << 16) | (byte(at + 2) << 8) | byte(at + 3); };
  const auto little16 = [&byte](size_t at) { return byte(at) | (byte(at + 1) << 8); };
  if (bytes.size() >= 24 && bigEnd32(0) == 0x89504e47) {
    return std::to_string(bigEnd32(16)) + "x" + std::to_string(bigEnd32(20));
  }
  if (bytes.size() >= 6 && little16(0) == 0 && little16(2) == 1) {
    std::string sizes;
    for (unsigned index = 0; index < little16(4); index++) {
      const size_t   at     = 6 + 16 * index;
      const unsigned width  = at < bytes.size() && byte(at) != 0 ? byte(at) : 256;
      const unsigned height = at + 1 < bytes.size() && byte(at + 1) != 0 ? byte(at + 1) : 256;
      sizes += (sizes.empty() ? "" : " ") + std::to_string(width) + "x" + std::to_string(height);
    }
    return sizes;
  }
  return "not an icon";
}

JSON LauncherChecks::servedIcon(Page& page, const std::string& url) const {
  const std::string origin = page.origin();
  if (url.rfind("http", 0) != 0 || url.rfind(origin, 0) != 0) {
    return JSON::object({ { "url", url }, { "status", "not served" }, { "sizes", "not an icon" } });
  }
  const HTTPResponse response = HTTPClient("127.0.0.1", page.site().port()).request(HTTPRequest("GET", url.substr(origin.size()), "", ""));
  return JSON::object({ { "url", url }, { "status", response.status() }, { "sizes", iconSizes(response.body()) } });
}

void LauncherChecks::testEveryPageLinksTheInterimIcons(Report& report) const {
  for (const std::string& sitePage : SITE_PAGES) {
    auto page = _tests.newPage();
    page->route("**/ROM/AltoII/*", Route::notFound());
    page->goTo(sitePage);
    const JSON found = page->evaluate(ICON_LINKS_OF);
    JSON       links = JSON::array({});
    JSON       wrong = JSON::array({});
    for (const JSON& link : found.items()) {
      links.add(JSON::object({ { "rel", link["rel"] }, { "sizes", link["sizes"] }, { "href", link["href"] } }));
      const JSON icon = servedIcon(*page, link["url"].asString());
      if (icon["status"] != JSON(200) || icon["sizes"] != link["sizes"]) {
        wrong.add(icon);
      }
    }
    report.check("app: " + sitePage + " links the Interim icons: favicon.ico with 16, 32 and 48 pixels, PNGs of 16, 32, 48, 192 and 512 pixels, and the 180 pixel apple-touch-icon",
                 links.stringify() == ICON_LINKS, links.stringify());
    report.check("app: " + sitePage + " is served each icon it links, an image of the sizes its link says",
                 !links.items().empty() && wrong.items().empty(), wrong.stringify());
    const JSON grounds = page->evaluate(GROUNDS_OF_THE_ICONS);
    report.check("app: " + sitePage + " has its icons drawn on white", grounds == JSON::array(std::vector<JSON>(links.items().size(), WHITE)), grounds.stringify());
  }
}

void LauncherChecks::testTheIconHasNoLightBlue(Report& report) const {
  const auto page = openLauncher(App::withoutPROMs());
  for (const std::string& icon : { "favicon-16.png", "favicon-32.png", "icon-512.png" }) {
    const std::vector<JSON> all = page->evaluate(COLORS_OF_A_PICTURE, Base64::encoded(TestSite::readFile(_tests.build().app("icons/" + icon)))).items();
    report.check("app: " + icon + " has no light blue, neither round the Alto nor on its screen", std::find(all.begin(), all.end(), JSON(LIGHT_BLUE)) == all.end(), std::to_string(all.size()) + " colors");
  }
}

void LauncherChecks::testTheSplashHasTheBeigeOfTheAlto(Report& report) const {
  const auto              page   = openLauncher(App::withoutPROMs());
  const JSON              colors = page->evaluate(COLORS_OF_A_PICTURE, Base64::encoded(TestSite::readFile(_tests.build().app("splash.png"))));
  const std::vector<JSON> all    = colors.items();
  report.check("app: the splash draws the Alto in its beige", std::find(all.begin(), all.end(), JSON(BEIGE)) != all.end(), std::to_string(all.size()) + " colors");
  report.check("app: the splash has no light blue", std::find(all.begin(), all.end(), JSON(LIGHT_BLUE)) == all.end(), std::to_string(all.size()) + " colors");
}

void LauncherChecks::testLauncherShowsTheBeigeOfTheAlto(Report& report) const {
  const auto page   = openLauncher(App::withoutPROMs(), Device::window(1280, 800));
  const JSON colors = page->evaluate(COLORS_OF_A_PICTURE, Base64::encoded(page->screenshot(DESKTOP_CORNER)));
  report.check("app: the launcher shows around its panels the beige of the case of the Alto", colors == JSON::array({ BEIGE }), colors.stringify());
}

void LauncherChecks::testAppShowsPlainGrayAroundTheAltoScreen(Report& report) const {
  for (const double deviceScaleFactor : DEVICE_PIXEL_RATIOS) {
    auto page = _tests.newPage(Device::window(1280, 800, deviceScaleFactor));
    page->route("**/ROM/AltoII/*", Route::notFound());
    page->route("**/runs/plain.json", App::servedRun(JSON::parse(R"json({"name":"Plain","drive0":null})json")));
    page->goTo("/app/room.html?room=runs/plain.json");
    page->waitedForFunction("() => document.getElementById('altoScreen0') !== null", JSON(), App::STATUS_TIMEOUT_MILLIS);
    const JSON screen  = page->boundingBox("#altoScreen0");
    const JSON rightOf = page->evaluate(PIXELS_OF_ANOTHER_GRAY, JSON::array({ Base64::encoded(page->screenshot(JSON::object({ { "x", screen["x"].asNumber() + screen["width"].asNumber() + 8 }, { "y", screen["y"].asNumber() + 16 }, { "width", 8 }, { "height", 8 } }))), PLAIN_GRAY }));
    const JSON corner  = page->evaluate(PIXELS_OF_ANOTHER_GRAY, JSON::array({ Base64::encoded(page->screenshot(DESKTOP_CORNER)), PLAIN_GRAY }));
    JSON       got     = JSON::object({ { "rightOf", rightOf } });
    got.set("corner", corner);
    std::ostringstream ratio;
    ratio << deviceScaleFactor;
    report.check("app: a run in room.html at " + ratio.str() + "x shows plain gray around the Alto screen, not the Smalltalk desktop",
                 rightOf["wrong"].items().empty() && corner["wrong"].items().empty(), got.stringify());
  }
}

void LauncherChecks::testEveryPageKeepsItsTextsOffTheDesktop(Report& report) const {
  const std::vector<std::tuple<std::string, std::string, App::Routes>> pages = {
    { "the launcher", "/app/", App::withoutPROMs() },
    { "the launcher that cannot fetch the runs", "/app/", App::withoutPROMs({ { "**/runs/index.json", Route::notFound() } }) },
    { "the app showing a run and its speed", "/app/room.html?room=runs/described.json", App::withoutPROMs({ { "**/runs/described.json", App::servedRun(JSON::parse(R"json({"name":"Described","description":"What this run is","help":"Type ? at the Executive.","drive0":null})json")) } }) }
  };
  for (const auto& [name, sitePage, routes] : pages) {
    auto page = _tests.newPage();
    for (const auto& [glob, route] : routes) {
      page->route(glob, route);
    }
    page->goTo(sitePage);
    page->waitForNetworkIdle();
    page->evaluate("() => window.Module && Module.onAltoSpeed && Module.onAltoSpeed(0, '1.00x real time', false)");
    const JSON bare = page->evaluate(TEXTS_ON_THE_DESKTOP);
    report.check("app: " + name + " sets every text on a solid background, never on the ground of the page", bare.items().empty(), bare.stringify());
  }
}
