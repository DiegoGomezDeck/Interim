#include "SplashPainter.hpp"

#include "room/BoxShadow.hpp"
#include "room/DrawingColors.hpp"


static const int SAMPLES = 8;

SplashPainter::SplashPainter(double scale, int width, int top, int height) :
  _scale(scale),
  _canvas(width, top, height)
{
}

PageRect SplashPainter::scaled(const PageRect& rect) const {
  return PageRect(rect.minX() * _scale, rect.minY() * _scale, rect.width() * _scale, rect.height() * _scale);
}

void SplashPainter::fill(const RoundedShape& shape, int color) {
  for (int y = _canvas.firstRowOf(shape.rect()); y <= _canvas.lastRowOf(shape.rect()); y++) {
    for (int x = _canvas.firstColumnOf(shape.rect()); x <= _canvas.lastColumnOf(shape.rect()); x++) {
      _canvas.blend(x, y, color, shape.coverageOf(x, y));
    }
  }
}

void SplashPainter::paintShadow(const DrawnBox& box) {
  const BoxShadow&   shadow = box.shadow();
  const double       blur   = shadow.blur() * _scale;
  const PageRect     rect   = scaled(PageRect(box.rect().minX() + shadow.x(), box.rect().minY() + shadow.y(), box.rect().width(), box.rect().height()));
  const RoundedShape shape(rect, box.corner() * _scale);
  const PageRect     reached = shape.reachedBlurred(blur);
  for (int y = _canvas.firstRowOf(reached); y <= _canvas.lastRowOf(reached); y++) {
    for (int x = _canvas.firstColumnOf(reached); x <= _canvas.lastColumnOf(reached); x++) {
      _canvas.blend(x, y, box.color(), BoxShadow::OPACITY * shape.blurredAt(x, y, blur));
    }
  }
}

void SplashPainter::paintBox(const DrawnBox& box) {
  if (box.isAShadow()) {
    paintShadow(box);
    return;
  }
  const RoundedShape shape(scaled(box.rect()), box.corner() * _scale);
  if (box.edge() > 0) {
    fill(shape, DrawingColors::INK);
  }
  fill(shape.insetBy(box.edge() * _scale), box.color());
}

void SplashPainter::paint(const std::vector<DrawnBox>& boxes) {
  for (const DrawnBox& box : boxes) {
    paintBox(box);
  }
}

void SplashPainter::stamp(const PNGPicture& picture, const PageRect& place, int color) {
  const PageRect rect  = scaled(place);
  const double   width = picture.width() / rect.width();
  for (int y = _canvas.firstRowOf(rect); y <= _canvas.lastRowOf(rect); y++) {
    for (int x = _canvas.firstColumnOf(rect); x <= _canvas.lastColumnOf(rect); x++) {
      int inked = 0;
      for (int sample = 0; sample < SAMPLES * SAMPLES; sample++) {
        const double column = x - rect.minX() + (sample % SAMPLES + 0.5) / SAMPLES;
        const double row    = y - rect.minY() + (sample / SAMPLES + 0.5) / SAMPLES;
        inked += picture.colorAt((int) (column * width), (int) (row * width)) == 0 ? 1 : 0;
      }
      _canvas.blend(x, y, color, (double) inked / (SAMPLES * SAMPLES));
    }
  }
}

const ColorCanvas& SplashPainter::canvas() const {
  return _canvas;
}
