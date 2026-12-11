/*
 * SPDX-FileCopyrightText: 2026 Krita contributors
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <simpletest.h>

#include <QElapsedTimer>
#include <QObject>

#include <KisDocument.h>
#include <KisPart.h>
#include <testui.h>

#include "KisLodPreferences.h"
#include "KisRunnableStrokeJobData.h"
#include "gpu/KisGpuMergeBatch.h"
#include "kis_image.h"
#include "kis_layer_utils.h"
#include "kis_paint_device.h"
#include "kis_selection.h"
#include "strokes/inplace_transform_stroke_strategy.h"
#include "tool/KisAsynchronousStrokeUpdateHelper.h"
#include "tool_transform_args.h"
#include "transform_transaction_properties.h"

#ifdef HAVE_KRITA_GPU_ENGINE
#include "gpu/KisGpuTileBackend.h"
#include <KisGpuContext.h>
#endif

#include <algorithm>
#include <atomic>
#include <vector>

/**
 * Opt-in measurement of the Transform Tool's stroke start and preview
 * updates on a real document (docs/agent/wiki/benchmarks/transform-start.md):
 *
 *   KRITA_TRANSFORM_BENCHMARK_FILE  a .kra file (required; only read)
 *   KRITA_TRANSFORM_BENCHMARK_NODE  name of the node to transform (required)
 *   KRITA_TRANSFORM_BENCHMARK_ONLY=gpu<N>  only the GPU engine at canvas LoD N
 *   KRITA_TRANSFORM_BENCHMARK_NO_FORCE_LOD=1  the "Accurate" preview mode
 *
 * Starts InplaceTransformStrokeStrategy as KisToolTransform does (Free
 * transform, "Accurate with Instant Preview" unless told otherwise) with
 * Instant Preview off and the canvas level of detail 0, 1 and 2, the GPU
 * engine off and on. Prints when the handles would appear
 * (sigTransactionGenerated), when all the init jobs (the LoD sync included)
 * and the updates they caused are done, how many tiles were read back from
 * the GPU, and the median of three forced preview updates (scale and
 * rotation, until the projection is updated).
 */
class KisTransformStartBenchmark : public QObject
{
    Q_OBJECT
private Q_SLOTS:
    void benchmarkStart();
};

namespace
{
constexpr int RunCount = 3;
constexpr int UpdateCount = 3;

quint64 downloadedTiles(bool gpu)
{
#ifdef HAVE_KRITA_GPU_ENGINE
    return gpu ? KisGpuTileBackend::instance()->downloadedTileCount() : 0;
#else
    Q_UNUSED(gpu);
    return 0;
#endif
}

void waitFor(const std::atomic<qint64> &value, const QElapsedTimer &timer)
{
    while (value < 0 && timer.elapsed() < 120000) {
        QTest::qWait(1);
    }
}

void run(const QString &fileName, const QString &nodeName, bool gpu, int lod)
{
    KisGpuMergeBatch::setEnabled(gpu);
    const bool forceLod = !qEnvironmentVariableIsSet("KRITA_TRANSFORM_BENCHMARK_NO_FORCE_LOD");

    QScopedPointer<KisDocument> document(KisPart::instance()->createDocument());
    document->setFileBatchMode(true);
    QVERIFY2(document->loadNativeFormat(fileName), qPrintable(fileName));
    KisImageSP image = document->image();
    image->waitForDone();

    KisNodeSP node = KisLayerUtils::findNodeByName(image->root(), nodeName);
    QVERIFY2(node, qPrintable(QStringLiteral("no node named %1").arg(nodeName)));

    int nodes = 0;
    KisLayerUtils::recursiveApplyNodes(image->root(), [&](KisNodeSP) {
        ++nodes;
    });

    // KisCanvas2::notifyLevelOfDetailChange() with Instant Preview off.
    image->setLodPreferences(KisLodPreferences(KisLodPreferences::LodSupported, lod));

    for (int i = 0; i < RunCount; ++i) {
        QRect srcRect;
        ToolTransformArgs initialArgs;
        std::atomic<qint64> handlesAt{-1}, initDoneAt{-1};
        QElapsedTimer timer;

        InplaceTransformStrokeStrategy *strategy = new InplaceTransformStrokeStrategy(ToolTransformArgs::FREE_TRANSFORM,
                                                                                      "Bicubic",
                                                                                      false,
                                                                                      {node},
                                                                                      nullptr,
                                                                                      nullptr,
                                                                                      image.data(),
                                                                                      image.data(),
                                                                                      image->root(),
                                                                                      forceLod);
        QObject::connect(
            strategy,
            &InplaceTransformStrokeStrategy::sigTransactionGenerated,
            strategy,
            [&](TransformTransactionProperties transaction, ToolTransformArgs args, void *) {
                srcRect = transaction.originalRect().toAlignedRect();
                initialArgs = args;
                handlesAt = timer.nsecsElapsed();
            },
            Qt::DirectConnection);

        const quint64 downloadsBefore = downloadedTiles(gpu);
        timer.start();
        KisStrokeId id = image->startStroke(strategy);
        // A barrier runs after every init job and waits for the updates.
        image->addJob(id,
                      new KisRunnableStrokeJobData(
                          [&]() {
                              initDoneAt = timer.nsecsElapsed();
                          },
                          KisStrokeJobData::BARRIER));
        waitFor(initDoneAt, timer);
        QVERIFY2(initDoneAt >= 0, "the init jobs did not finish");
        const quint64 downloads = downloadedTiles(gpu) - downloadsBefore;

        std::vector<double> updateSamples;
        for (int u = 0; u < UpdateCount; ++u) {
            ToolTransformArgs args = initialArgs;
            args.setScaleX(0.9 - 0.05 * u);
            args.setScaleY(0.9 - 0.05 * u);
            args.setAZ(0.17 * (u + 1));
            std::atomic<qint64> updatedAt{-1};
            const qint64 updateStart = timer.nsecsElapsed();
            image->addJob(id,
                          new InplaceTransformStrokeStrategy::UpdateTransformData(
                              args,
                              InplaceTransformStrokeStrategy::UpdateTransformData::PAINT_DEVICE));
            image->addJob(id, new KisAsynchronousStrokeUpdateHelper::UpdateData(true));
            image->addJob(id,
                          new KisRunnableStrokeJobData(
                              [&]() {
                                  updatedAt = timer.nsecsElapsed();
                              },
                              KisStrokeJobData::BARRIER));
            waitFor(updatedAt, timer);
            QVERIFY2(updatedAt >= 0, "the preview update did not finish");
            updateSamples.push_back((updatedAt - updateStart) / 1.0e6);
        }
        std::sort(updateSamples.begin(), updateSamples.end());

        image->cancelStroke(id);
        image->waitForDone();

        qInfo().noquote() << QStringLiteral(
                                 "RESULT\tgpu=%1\tlod=%2\tforceLod=%3\trun=%4\thandles %5 ms\tinit done %6 ms\t"
                                 "GPU tile downloads %7\tpreview update %8 ms\tsrc %9x%10\tnodes %11")
                                 .arg(gpu)
                                 .arg(lod)
                                 .arg(forceLod)
                                 .arg(i)
                                 .arg(handlesAt / 1.0e6, 0, 'f', 1)
                                 .arg(initDoneAt / 1.0e6, 0, 'f', 1)
                                 .arg(downloads)
                                 .arg(updateSamples[UpdateCount / 2], 0, 'f', 1)
                                 .arg(srcRect.width())
                                 .arg(srcRect.height())
                                 .arg(nodes);
    }
#ifdef HAVE_KRITA_GPU_ENGINE
    if (gpu) {
        KisGpuTileBackend::instance()->context().waitIdle();
    }
#endif
}
} // namespace

void KisTransformStartBenchmark::benchmarkStart()
{
    const QString fileName = qEnvironmentVariable("KRITA_TRANSFORM_BENCHMARK_FILE");
    const QString nodeName = qEnvironmentVariable("KRITA_TRANSFORM_BENCHMARK_NODE");
    if (fileName.isEmpty() || nodeName.isEmpty()) {
        QSKIP("Set KRITA_TRANSFORM_BENCHMARK_FILE and KRITA_TRANSFORM_BENCHMARK_NODE");
    }

    QVector<bool> gpuModes = {false};
#ifdef HAVE_KRITA_GPU_ENGINE
    if (KisGpuTileBackend::instance()) {
        gpuModes << true;
    } else {
        qWarning() << "GPU engine unavailable:" << KisGpuTileBackend::unavailableReason();
    }
#endif

    const QString only = qEnvironmentVariable("KRITA_TRANSFORM_BENCHMARK_ONLY");
    if (only.startsWith(QLatin1String("gpu"))) {
        QVERIFY2(gpuModes.size() > 1, "the GPU engine is unavailable");
        run(fileName, nodeName, true, only.mid(3).toInt());
    } else {
        for (bool gpu : gpuModes) {
            for (int lod : {0, 1, 2}) {
                run(fileName, nodeName, gpu, lod);
            }
        }
    }
    KisGpuMergeBatch::setEnabled(false);
}

KISTEST_MAIN(KisTransformStartBenchmark)

#include "KisTransformStartBenchmark.moc"
