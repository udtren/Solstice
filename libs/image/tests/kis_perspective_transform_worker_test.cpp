/*
 *  SPDX-FileCopyrightText: 2013 Dmitry Kazakov <dimula73@gmail.com>
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "kis_perspective_transform_worker_test.h"

#include <simpletest.h>

#include <testutil.h>

#define USE_DOCUMENT 0
#include "qimage_based_test.h"

#include "kis_perspectivetransform_worker.h"
#include "kis_transaction.h"


class PerspectiveWorkerTester : public TestUtil::QImageBasedTest
{
public:
    PerspectiveWorkerTester()
        : QImageBasedTest("perspective_worker_test")
    {
        KisSurrogateUndoStore *undoStore = new KisSurrogateUndoStore();
        image = createImage(undoStore);
        image->initialRefreshGraph();

        QVERIFY(checkLayersInitial(image));
    }

    KisPaintDeviceSP paintDevice() {
        return findNode(image->root(), "paint1")->paintDevice();
    }

    KisImageSP image;
};

// The original reference clipped samples just outside the image. The worker
// now includes the one-pixel bilinear footprint, with transparent neighbours.
static QRgb edgeSample(const QImage &source, QPointF point)
{
    const int x = qFloor(point.x());
    const int y = qFloor(point.y());
    const qreal dx = point.x() - x;
    const qreal dy = point.y() - y;
    int total = 0, alpha = 0, red = 0, green = 0, blue = 0;
    for (int j = 0; j < 2; ++j) {
        for (int i = 0; i < 2; ++i) {
            const int weight = qRound(255 * (i ? dx : 1 - dx) * (j ? dy : 1 - dy));
            total += weight;
            if (!source.valid(x + i, y + j))
                continue;
            const QRgb pixel = source.pixel(x + i, y + j);
            const int a = weight * qAlpha(pixel);
            alpha += a;
            red += a * qRed(pixel);
            green += a * qGreen(pixel);
            blue += a * qBlue(pixel);
        }
    }
    if (!alpha)
        return 0;
    return qRgba(qRound(qreal(red) / alpha),
                 qRound(qreal(green) / alpha),
                 qRound(qreal(blue) / alpha),
                 qRound(qreal(alpha) / total));
}

void KisPerspectiveTransformWorkerTest::testSimpleTransform()
{
    PerspectiveWorkerTester t;
    KisPaintDeviceSP dev = t.paintDevice();

    QPointF dx(326, 214);
    qreal aX = 1.32;
    qreal aY = 0.8;
    qreal z = 1024;

    const QRect bounds = t.image->bounds();
    KisPaintDeviceSP source = new KisPaintDevice(*dev);
    KisPerspectiveTransformWorker worker(dev, dx, aX, aY, z, true, 0);
    worker.run();

    const QImage input = source->convertToQImage(nullptr, bounds);
    QImage expected(TestUtil::fetchDataFileLazy(
        "perspective_worker_test/simple_transform/simple_transform_paint1_paintDevice.png"));
    QCOMPARE(expected.size(), input.size());
    expected = expected.convertToFormat(QImage::Format_ARGB32);
    const QRectF footprint = QRectF(bounds).adjusted(-1, -1, 0, 0);
    const QRectF interior(bounds.topLeft(), bounds.bottomRight());
    const QTransform inverse = worker.backwardTransform();
    for (int y = 0; y < input.height(); ++y) {
        for (int x = 0; x < input.width(); ++x) {
            const QPointF p = inverse.map(QPointF(x, y));
            if (footprint.contains(p) && !interior.contains(p)) {
                expected.setPixel(x, y, edgeSample(input, p));
            }
        }
    }
    const QImage actual = dev->convertToQImage(nullptr, bounds);
    QPoint error;
    QVERIFY(TestUtil::compareQImages(error, expected, actual, 3, 3));

    KisPaintDeviceSP partial = new KisPaintDevice(dev->colorSpace());
    worker.runPartialDst(source, partial, bounds);
    QCOMPARE(partial->convertToQImage(nullptr, bounds), actual);
}

SIMPLE_TEST_MAIN(KisPerspectiveTransformWorkerTest)
