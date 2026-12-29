#ifndef RASTERFILLSHAPE_H
#define RASTERFILLSHAPE_H

#include "shape.h"
#include <vector>
#include <QPoint>

// 保存扫描线上的闭区间，避免为大面积填充逐像素存储坐标。
class RasterFillShape : public Shape
{
public:
    struct Span { int y, left, right; };
    std::vector<Span> spans;

    void draw(DrawEngine* engine) override;
    bool contains(const QPoint&) const override { return false; }
};

#endif // RASTERFILLSHAPE_H
