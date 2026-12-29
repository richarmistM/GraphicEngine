#include "basetool.h"
#include "canvaswidget.h"
#include "drawengine.h"
#include <QApplication>
#include <QEventLoop>
#include <QTimer>
#include <cstdio>

#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "Failed at line %d: %s\n", __LINE__, #expr); \
    return 1; } } while (false)

class ProbeTool : public BaseTool
{
public:
    int paints = 0;
    void drawOverlay(QPainter*, QWidget*) override { ++paints; }
};

static void waitForPaint()
{
    QEventLoop loop;
    QTimer::singleShot(80, &loop, &QEventLoop::quit);
    loop.exec();
}

int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    DrawEngine engine(800, 600);
    CHECK(!engine.floodFillAddShape(-1, 0, Qt::red));
    CHECK(!engine.floodFillAddShape(800, 599, Qt::red));
    CHECK(!engine.floodFillAddShape(0, 0, Qt::white));
    auto full = engine.floodFillAddShape(799, 599, Qt::red);
    CHECK(full && full->spans.size() == 600);
    CHECK(engine.getCanvas().pixelColor(0, 0) == Qt::white);
    engine.resizeCanvas(3, 3);
    full->draw(&engine);
    CHECK(engine.getCanvas().pixelColor(2, 2) == Qt::red);
    engine.resizeCanvas(801, 601);
    full->draw(&engine);
    CHECK(engine.getCanvas().pixelColor(799, 599) == Qt::red);
    CHECK(engine.getCanvas().pixelColor(800, 600) == Qt::white);

    // Check every 3x3 binary image against a simple four-neighbour traversal.
    for (int mask = 0; mask < 512; ++mask) {
        for (int seed = 0; seed < 9; ++seed) {
            engine.resizeCanvas(3, 3);
            for (int i = 0; i < 9; ++i)
                if (mask & (1 << i)) engine.setPixel(i % 3, i / 3);
            QImage expected = engine.getCanvas();
            const auto target = expected.pixel(seed % 3, seed / 3);
            std::vector<QPoint> pending{{seed % 3, seed / 3}};
            while (!pending.empty()) {
                const auto p = pending.back();
                pending.pop_back();
                if (!expected.valid(p) || expected.pixel(p) != target) continue;
                expected.setPixelColor(p, Qt::blue);
                for (QPoint delta : {QPoint(1,0), QPoint(-1,0), QPoint(0,1), QPoint(0,-1)})
                    pending.push_back(p + delta);
            }
            auto fill = engine.floodFillAddShape(seed % 3, seed / 3, Qt::blue);
            CHECK(fill);
            fill->draw(&engine);
            CHECK(engine.getCanvas() == expected);
        }
    }

    ProbeTool tool;
    CanvasWidget canvas(&engine);
    canvas.show();
    waitForPaint();
    canvas.setTool(&tool);
    waitForPaint();
    const int initial = tool.paints;
    CHECK(initial > 0);
    waitForPaint();
    CHECK(tool.paints == initial);
    for (auto type : {QEvent::MouseButtonPress, QEvent::MouseMove, QEvent::MouseButtonRelease}) {
        const int before = tool.paints;
        QMouseEvent event(type, QPointF(1,1), QPointF(1,1),
                          type == QEvent::MouseMove ? Qt::NoButton : Qt::LeftButton,
                          type == QEvent::MouseButtonRelease ? Qt::NoButton : Qt::LeftButton,
                          Qt::NoModifier);
        QApplication::sendEvent(&canvas, &event);
        waitForPaint();
        CHECK(tool.paints > before);
    }
    return 0;
}
