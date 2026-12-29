#include "rasterfillshape.h"
#include "drawengine.h"

void RasterFillShape::draw(DrawEngine* engine)
{
    if (!engine) return;
    for (const auto& span : spans)
        engine->fillSpan(span.y, span.left, span.right, color);
}
