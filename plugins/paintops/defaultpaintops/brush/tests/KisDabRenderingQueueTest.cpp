/*
 *  SPDX-FileCopyrightText: 2017 Dmitry Kazakov <dimula73@gmail.com>
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "KisDabRenderingQueueTest.h"
#include "KisPaintTrace.h"
#include <QCoreApplication>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include <simpletest.h>
#include <KoColorSpace.h>
#include <KoColorSpaceRegistry.h>

#include <../KisDabRenderingQueue.h>
#include <../KisRenderedDab.h>
#include <../KisDabRenderingJob.h>

struct SurrogateCacheInterface : public KisDabRenderingQueue::CacheInterface
{
    void getDabType(bool hasDabInCache,
                    KisDabCacheUtils::DabRenderingResources *resources,
                    const KisDabCacheUtils::DabRequestInfo &request,
                    /* out */
                    KisDabCacheUtils::DabGenerationInfo *di,
                    bool *shouldUseCache) override
    {
        Q_UNUSED(resources);
        Q_UNUSED(request);

        if (!hasDabInCache || typeOverride == KisDabRenderingJob::Dab) {
            di->needsPostprocessing = false;
            *shouldUseCache = false;
        } else if (typeOverride == KisDabRenderingJob::Copy) {
            di->needsPostprocessing = false;
            *shouldUseCache = true;
        } else if (typeOverride == KisDabRenderingJob::Postprocess) {
            di->needsPostprocessing = true;
            *shouldUseCache = true;
        }

        di->info = request.info;
    }

    bool hasSeparateOriginal(KisDabCacheUtils::DabRenderingResources *resources) const override {
        Q_UNUSED(resources);
        return typeOverride == KisDabRenderingJob::Postprocess;
    }

    KisDabRenderingJob::JobType typeOverride = KisDabRenderingJob::Dab;
};

#include <kis_mask_generator.h>
#include "kis_auto_brush.h"

KisDabCacheUtils::DabRenderingResources *testResourcesFactory()
{
    KisDabCacheUtils::DabRenderingResources *resources =
        new KisDabCacheUtils::DabRenderingResources();

    KisCircleMaskGenerator* circle = new KisCircleMaskGenerator(10, 1.0, 1.0, 1.0, 2, false);
    KisBrushSP brush(new KisAutoBrush(circle, 0.0, 0.0));
    resources->brush = brush;

    return resources;
}

void KisDabRenderingQueueTest::testTraceBatchMembership()
{
    if (!KisPaintTrace::enabled())
        QSKIP("Run with KRITA_PAINT_TRACE to verify exported dab lineage");
    const auto cs = KoColorSpaceRegistry::instance()->rgb8();
    KisDabRenderingQueue queue(cs, testResourcesFactory);
    auto cache = new SurrogateCacheInterface();
    queue.setCacheInterface(cache);
    const QPointF pos(10, 10);
    const KoColor color;
    const KisDabShape shape;
    const KisPaintInformation info(pos);
    KisDabCacheUtils::DabRequestInfo request(color, pos, shape, info, 1.0);
    KisDabRenderingJobSP original;
    quint64 inputA, inputB;
    {
        KisPaintTrace::InputScope input("test.input_a", this);
        inputA = KisPaintTrace::currentInput();
        original = queue.addDab(request, 1.0, 1.0);
    }
    QVERIFY(original);
    {
        KisPaintTrace::InputScope input("test.input_b", this);
        inputB = KisPaintTrace::currentInput();
        cache->typeOverride = KisDabRenderingJob::Copy;
        QVERIFY(!queue.addDab(request, 1.0, 1.0));
        cache->typeOverride = KisDabRenderingJob::Postprocess;
        QVERIFY(!queue.addDab(request, 1.0, 1.0));
    }
    original->originalDevice = new KisFixedPaintDevice(cs);
    original->postprocessedDevice = original->originalDevice;
    const auto dependent = queue.notifyJobFinished(original->seqNo);
    QCOMPARE(dependent.size(), 1);
    dependent.first()->postprocessedDevice = dependent.first()->originalDevice;
    QVERIFY(queue.notifyJobFinished(dependent.first()->seqNo).isEmpty());

    const quint64 batchA = KisPaintTrace::nextId(), batchB = KisPaintTrace::nextId();
    QCOMPARE(queue.takeReadyDabs(false, 1, nullptr, ~quint64(0), batchA).size(), 1);
    QCOMPARE(queue.takeReadyDabs(false, -1, nullptr, ~quint64(0), batchB).size(), 2);
    QVERIFY(queue.takeReadyDabs(false, -1, nullptr, ~quint64(0), batchB).isEmpty());
    KisDabRenderingJob copied(*original), assigned(0, KisDabRenderingJob::Dab);
    assigned = *original;
    QCOMPARE(copied.paintTraceId, original->paintTraceId);
    QCOMPARE(assigned.paintTraceId, original->paintTraceId);

    QVERIFY(KisPaintTrace::flush());
    QFile file(QString::fromLocal8Bit(qgetenv("KRITA_PAINT_TRACE"))
               + QStringLiteral(".%1.json").arg(QCoreApplication::applicationPid()));
    QVERIFY(file.open(QIODevice::ReadOnly));
    const auto events = QJsonDocument::fromJson(file.readAll()).object()["traceEvents"].toArray();
    QHash<quint64, quint64> causes, batches;
    for (const auto &entry : events) {
        const auto event = entry.toObject();
        const auto args = event["args"].toObject();
        const quint64 id = args["id"].toString().toULongLong();
        const quint64 parent = args["parent"].toString().toULongLong();
        const QString name = event["name"].toString();
        if (name.startsWith("dab.") && name.endsWith("request") && (parent == inputA || parent == inputB))
            causes[id] = parent;
        if (name == "dab.in_batch" && (parent == batchA || parent == batchB)) {
            QVERIFY(!batches.contains(id));
            batches[id] = parent;
        }
    }
    QCOMPARE(causes.size(), 3);
    QCOMPARE(batches.size(), 3);
    QCOMPARE(causes[original->paintTraceId], inputA);
    QCOMPARE(batches[original->paintTraceId], batchA);
    for (auto it = causes.constBegin(); it != causes.constEnd(); ++it) {
        if (it.key() != original->paintTraceId) {
            QCOMPARE(it.value(), inputB);
            QCOMPARE(batches[it.key()], batchB);
        }
    }
}

void KisDabRenderingQueueTest::testCachedDabs()
{
    const KoColorSpace *cs = KoColorSpaceRegistry::instance()->rgb8();

    SurrogateCacheInterface *cacheInterface = new SurrogateCacheInterface();

    KisDabRenderingQueue queue(cs, testResourcesFactory);
    queue.setCacheInterface(cacheInterface);

    KoColor color;
    QPointF pos1(10,10);
    QPointF pos2(20,20);
    KisDabShape shape;
    KisPaintInformation pi1(pos1);
    KisPaintInformation pi2(pos2);

    KisDabCacheUtils::DabRequestInfo request1(color, pos1, shape, pi1, 1.0);
    KisDabCacheUtils::DabRequestInfo request2(color, pos2, shape, pi2, 1.0);

    cacheInterface->typeOverride = KisDabRenderingJob::Dab;
    KisDabRenderingJobSP job0 = queue.addDab(request1, OPACITY_OPAQUE_F, OPACITY_OPAQUE_F);

    QVERIFY(job0);
    QCOMPARE(job0->seqNo, 0);
    QCOMPARE(job0->generationInfo.info.pos(), request1.info.pos());
    QCOMPARE(job0->type, KisDabRenderingJob::Dab);
    QVERIFY(!job0->originalDevice);
    QVERIFY(!job0->postprocessedDevice);

    cacheInterface->typeOverride = KisDabRenderingJob::Dab;
    KisDabRenderingJobSP job1 = queue.addDab(request2, OPACITY_OPAQUE_F, OPACITY_OPAQUE_F);

    QVERIFY(job1);
    QCOMPARE(job1->seqNo, 1);
    QCOMPARE(job1->generationInfo.info.pos(), request2.info.pos());
    QCOMPARE(job1->type, KisDabRenderingJob::Dab);
    QVERIFY(!job1->originalDevice);
    QVERIFY(!job1->postprocessedDevice);

    cacheInterface->typeOverride = KisDabRenderingJob::Copy;
    KisDabRenderingJobSP job2 = queue.addDab(request2, OPACITY_OPAQUE_F, OPACITY_OPAQUE_F);
    QVERIFY(!job2);

    cacheInterface->typeOverride = KisDabRenderingJob::Copy;
    KisDabRenderingJobSP job3 = queue.addDab(request2, OPACITY_OPAQUE_F, OPACITY_OPAQUE_F);
    QVERIFY(!job3);

    // we only added the dabs, but we haven't completed them yet
    QVERIFY(!queue.hasPreparedDabs());
    QCOMPARE(queue.testingGetQueueSize(), 4);

    QList<KisDabRenderingJobSP > jobs;
    QList<KisRenderedDab> renderedDabs;


    {
        // we've completed job0
        job0->originalDevice = new KisFixedPaintDevice(cs);
        job0->postprocessedDevice = job0->originalDevice;

        jobs = queue.notifyJobFinished(job0->seqNo);
        QVERIFY(jobs.isEmpty());

        // now we should have at least one job in prepared state
        QVERIFY(queue.hasPreparedDabs());

        // take the prepared dabs
        renderedDabs = queue.takeReadyDabs();
        QCOMPARE(renderedDabs.size(), 1);

        // the list should be empty again
        QVERIFY(!queue.hasPreparedDabs());
        QCOMPARE(queue.testingGetQueueSize(), 3);
    }

    {
        // we've completed job1
        job1->originalDevice = new KisFixedPaintDevice(cs);
        job1->postprocessedDevice = job1->originalDevice;

        jobs = queue.notifyJobFinished(job1->seqNo);
        QVERIFY(jobs.isEmpty());

        // now we should have at least one job in prepared state
        QVERIFY(queue.hasPreparedDabs());

        // take the prepared dabs
        renderedDabs = queue.takeReadyDabs();
        QCOMPARE(renderedDabs.size(), 3);

        // since they are copies, they should be the same
        QCOMPARE(renderedDabs[1].device, renderedDabs[0].device);
        QCOMPARE(renderedDabs[2].device, renderedDabs[0].device);

        // the list should be empty again
        QVERIFY(!queue.hasPreparedDabs());

        // we delete all the painted jobs except the latest 'dab' job
        QCOMPARE(queue.testingGetQueueSize(), 1);
    }

    {
        // add one more cached job and take it
        cacheInterface->typeOverride = KisDabRenderingJob::Copy;
        KisDabRenderingJobSP job = queue.addDab(request2, OPACITY_OPAQUE_F, OPACITY_OPAQUE_F);
        QVERIFY(!job);

        // now we should have at least one job in prepared state
        QVERIFY(queue.hasPreparedDabs());

        // take the prepared dabs
        renderedDabs = queue.takeReadyDabs();
        QCOMPARE(renderedDabs.size(), 1);

        // the list should be empty again
        QVERIFY(!queue.hasPreparedDabs());

        // we delete all the painted jobs except the latest 'dab' job
        QCOMPARE(queue.testingGetQueueSize(), 1);
    }

    {
        // add a 'dab' job and complete it

        cacheInterface->typeOverride = KisDabRenderingJob::Dab;
        KisDabRenderingJobSP job = queue.addDab(request1, OPACITY_OPAQUE_F, OPACITY_OPAQUE_F);

        QVERIFY(job);
        QCOMPARE(job->seqNo, 5);
        QCOMPARE(job->generationInfo.info.pos(), request1.info.pos());
        QCOMPARE(job->type, KisDabRenderingJob::Dab);
        QVERIFY(!job->originalDevice);
        QVERIFY(!job->postprocessedDevice);

        // now the queue can be cleared from the completed dabs!
        QCOMPARE(queue.testingGetQueueSize(), 1);

        job->originalDevice = new KisFixedPaintDevice(cs);
        job->postprocessedDevice = job->originalDevice;

        jobs = queue.notifyJobFinished(job->seqNo);
        QVERIFY(jobs.isEmpty());

        // now we should have at least one job in prepared state
        QVERIFY(queue.hasPreparedDabs());

        // take the prepared dabs
        renderedDabs = queue.takeReadyDabs();
        QCOMPARE(renderedDabs.size(), 1);

        // the list should be empty again
        QVERIFY(!queue.hasPreparedDabs());

        // we do not delete the queue of jobs until the next 'dab'
        // job arrives
        QCOMPARE(queue.testingGetQueueSize(), 1);
    }

}

void KisDabRenderingQueueTest::testPostprocessedDabs()
{
    const KoColorSpace *cs = KoColorSpaceRegistry::instance()->rgb8();

    SurrogateCacheInterface *cacheInterface = new SurrogateCacheInterface();

    KisDabRenderingQueue queue(cs, testResourcesFactory);
    queue.setCacheInterface(cacheInterface);

    KoColor color;
    QPointF pos1(10,10);
    QPointF pos2(20,20);
    KisDabShape shape;
    KisPaintInformation pi1(pos1);
    KisPaintInformation pi2(pos2);

    KisDabCacheUtils::DabRequestInfo request1(color, pos1, shape, pi1, 1.0);
    KisDabCacheUtils::DabRequestInfo request2(color, pos2, shape, pi2, 1.0);

    cacheInterface->typeOverride = KisDabRenderingJob::Dab;
    KisDabRenderingJobSP job0 = queue.addDab(request1, OPACITY_OPAQUE_F, OPACITY_OPAQUE_F);

    QVERIFY(job0);
    QCOMPARE(job0->seqNo, 0);
    QCOMPARE(job0->generationInfo.info.pos(), request1.info.pos());
    QCOMPARE(job0->type, KisDabRenderingJob::Dab);
    QVERIFY(!job0->originalDevice);
    QVERIFY(!job0->postprocessedDevice);

    cacheInterface->typeOverride = KisDabRenderingJob::Dab;
    KisDabRenderingJobSP job1 = queue.addDab(request2, OPACITY_OPAQUE_F, OPACITY_OPAQUE_F);

    QVERIFY(job1);
    QCOMPARE(job1->seqNo, 1);
    QCOMPARE(job1->generationInfo.info.pos(), request2.info.pos());
    QCOMPARE(job1->type, KisDabRenderingJob::Dab);
    QVERIFY(!job1->originalDevice);
    QVERIFY(!job1->postprocessedDevice);

    cacheInterface->typeOverride = KisDabRenderingJob::Postprocess;
    KisDabRenderingJobSP job2 = queue.addDab(request2, OPACITY_OPAQUE_F, OPACITY_OPAQUE_F);
    QVERIFY(!job2);

    cacheInterface->typeOverride = KisDabRenderingJob::Postprocess;
    KisDabRenderingJobSP job3 = queue.addDab(request2, OPACITY_OPAQUE_F, OPACITY_OPAQUE_F);
    QVERIFY(!job3);

    // we only added the dabs, but we haven't completed them yet
    QVERIFY(!queue.hasPreparedDabs());
    QCOMPARE(queue.testingGetQueueSize(), 4);

    QList<KisDabRenderingJobSP > jobs;
    QList<KisRenderedDab> renderedDabs;


    {
        // we've completed job0
        job0->originalDevice = new KisFixedPaintDevice(cs);
        job0->postprocessedDevice = job0->originalDevice;

        jobs = queue.notifyJobFinished(job0->seqNo);
        QVERIFY(jobs.isEmpty());

        // now we should have at least one job in prepared state
        QVERIFY(queue.hasPreparedDabs());

        // take the prepared dabs
        renderedDabs = queue.takeReadyDabs();
        QCOMPARE(renderedDabs.size(), 1);

        // the list should be empty again
        QVERIFY(!queue.hasPreparedDabs());
        QCOMPARE(queue.testingGetQueueSize(), 3);
    }

    {
        // we've completed job1
        job1->originalDevice = new KisFixedPaintDevice(cs);
        job1->postprocessedDevice = job1->originalDevice;

        jobs = queue.notifyJobFinished(job1->seqNo);
        QCOMPARE(jobs.size(), 2);

        QCOMPARE(jobs[0]->seqNo, 2);
        QCOMPARE(jobs[1]->seqNo, 3);

        QVERIFY(jobs[0]->originalDevice);
        QVERIFY(!jobs[0]->postprocessedDevice);

        QVERIFY(jobs[1]->originalDevice);
        QVERIFY(!jobs[1]->postprocessedDevice);

        // pretend we have created a postprocessed device
        jobs[0]->postprocessedDevice = new KisFixedPaintDevice(cs);
        jobs[1]->postprocessedDevice = new KisFixedPaintDevice(cs);

        // now we should have at least one job in prepared state
        QVERIFY(queue.hasPreparedDabs());

        // take the prepared dabs
        renderedDabs = queue.takeReadyDabs();
        QCOMPARE(renderedDabs.size(), 1);

        // the list should be empty again
        QVERIFY(!queue.hasPreparedDabs());


        // return back two postprocessed dabs
        QList<KisDabRenderingJobSP > emptyJobs;
        emptyJobs = queue.notifyJobFinished(jobs[0]->seqNo);
        QVERIFY(emptyJobs.isEmpty());

        emptyJobs = queue.notifyJobFinished(jobs[1]->seqNo);
        QVERIFY(emptyJobs.isEmpty());


        // now we should have at least one job in prepared state
        QVERIFY(queue.hasPreparedDabs());

        // take the prepared dabs
        renderedDabs = queue.takeReadyDabs();
        QCOMPARE(renderedDabs.size(), 2);

        // the list should be empty again
        QVERIFY(!queue.hasPreparedDabs());

        // we delete all the painted jobs except the latest 'dab' job
        QCOMPARE(queue.testingGetQueueSize(), 1);
    }

    {
        // add one more postprocessed job and take it
        cacheInterface->typeOverride = KisDabRenderingJob::Postprocess;
        KisDabRenderingJobSP job = queue.addDab(request2, OPACITY_OPAQUE_F, OPACITY_OPAQUE_F);

        QVERIFY(job);
        QCOMPARE(job->seqNo, 4);
        QCOMPARE(job->generationInfo.info.pos(), request2.info.pos());
        ENTER_FUNCTION() << ppVar(job->type);

        QCOMPARE(job->type, KisDabRenderingJob::Postprocess);
        QVERIFY(job->originalDevice);
        QVERIFY(!job->postprocessedDevice);

        // the list should still be empty
        QVERIFY(!queue.hasPreparedDabs());

        // pretend we have created a postprocessed device
        job->postprocessedDevice = new KisFixedPaintDevice(cs);

        // return back the postprocessed dab
        QList<KisDabRenderingJobSP > emptyJobs;
        emptyJobs = queue.notifyJobFinished(job->seqNo);
        QVERIFY(emptyJobs.isEmpty());

        // now we should have at least one job in prepared state
        QVERIFY(queue.hasPreparedDabs());

        // take the prepared dabs
        renderedDabs = queue.takeReadyDabs();
        QCOMPARE(renderedDabs.size(), 1);

        // the list should be empty again
        QVERIFY(!queue.hasPreparedDabs());

        // we delete all the painted jobs except the latest 'dab' job
        QCOMPARE(queue.testingGetQueueSize(), 1);
    }

    {
        // add a 'dab' job and complete it. That will clear the queue!

        cacheInterface->typeOverride = KisDabRenderingJob::Dab;
        KisDabRenderingJobSP job = queue.addDab(request1, OPACITY_OPAQUE_F, OPACITY_OPAQUE_F);

        QVERIFY(job);
        QCOMPARE(job->seqNo, 5);
        QCOMPARE(job->generationInfo.info.pos(), request1.info.pos());
        QCOMPARE(job->type, KisDabRenderingJob::Dab);
        QVERIFY(!job->originalDevice);
        QVERIFY(!job->postprocessedDevice);

        // now the queue can be cleared from the completed dabs!
        QCOMPARE(queue.testingGetQueueSize(), 1);

        job->originalDevice = new KisFixedPaintDevice(cs);
        job->postprocessedDevice = job->originalDevice;

        jobs = queue.notifyJobFinished(job->seqNo);
        QVERIFY(jobs.isEmpty());

        // now we should have at least one job in prepared state
        QVERIFY(queue.hasPreparedDabs());

        // take the prepared dabs
        renderedDabs = queue.takeReadyDabs();
        QCOMPARE(renderedDabs.size(), 1);

        // the list should be empty again
        QVERIFY(!queue.hasPreparedDabs());

        // we do not delete the queue of jobs until the next 'dab'
        // job arrives
        QCOMPARE(queue.testingGetQueueSize(), 1);
    }

}

#include <../KisDabRenderingQueueCache.h>

void KisDabRenderingQueueTest::testByteBudget_data()
{
    QTest::addColumn<bool>("mutableDabs");
    QTest::addColumn<quint64>("budget");
    for (bool mutableDabs : {false, true})
        for (quint64 budget : {quint64(0), quint64(399), quint64(800)})
            QTest::newRow(qPrintable(QString("mutable%1-bytes%2").arg(mutableDabs).arg(budget)))
                << mutableDabs << budget;
}

void KisDabRenderingQueueTest::testByteBudget()
{
    QFETCH(bool, mutableDabs);
    QFETCH(quint64, budget);
    const auto *cs = KoColorSpaceRegistry::instance()->rgb8();
    auto takeAll = [&](quint64 limit) {
        KisDabRenderingQueue queue(cs, testResourcesFactory);
        queue.setCacheInterface(new KisDabRenderingQueueCache());
        for (int i = 0; i < 5; ++i) {
            const QPointF pos(10 + 10 * i, 10);
            const KoColor color(Qt::red, cs);
            const KisDabShape shape;
            const KisPaintInformation info(pos);
            KisDabCacheUtils::DabRequestInfo request(color, pos, shape, info, 1.0);
            auto job = queue.addDab(request, 0.2 + i * 0.1, 0.6);
            if (job) {
                KisDabRenderingJobRunner runner(job, &queue, 0);
                runner.run();
            }
        }
        QList<KisRenderedDab> result;
        while (queue.hasPreparedDabs()) {
            bool left = false;
            bool stoppedByBytes = true;
            auto batch = queue.takeReadyDabs(mutableDabs, -1, &left, limit, 0, &stoppedByBytes);
            if (batch.isEmpty())
                break; // turn a no-progress regression into a failed test, not a hang
            // Only the byte budget can stop an unlimited batch with dabs left,
            // and only a stopped batch leaves ready dabs here.
            if (stoppedByBytes != left || (stoppedByBytes && limit == ~quint64(0)))
                return QList<KisRenderedDab>();
            quint64 bytes = 0;
            for (const auto &dab : batch)
                bytes += quint64(dab.device->bounds().width()) * dab.device->bounds().height() * cs->pixelSize();
            if (bytes > limit && batch.size() != 1)
                return QList<KisRenderedDab>();
            result += batch;
            if (left != queue.hasPreparedDabs())
                return QList<KisRenderedDab>();
        }
        return result;
    };
    const auto expected = takeAll(~quint64(0));
    const auto actual = takeAll(budget);
    QCOMPARE(expected.size(), 5);
    QCOMPARE(actual.size(), expected.size());
    for (int i = 0; i < actual.size(); ++i) {
        QCOMPARE(actual[i].offset, expected[i].offset);
        QCOMPARE(actual[i].opacity, expected[i].opacity);
        QCOMPARE(actual[i].averageOpacity, expected[i].averageOpacity);
        QCOMPARE(actual[i].flow, expected[i].flow);
        const int bytes = actual[i].device->bounds().width() * actual[i].device->bounds().height() * cs->pixelSize();
        QCOMPARE(QByteArray(reinterpret_cast<const char *>(actual[i].device->constData()), bytes),
                 QByteArray(reinterpret_cast<const char *>(expected[i].device->constData()), bytes));
    }
}

void KisDabRenderingQueueTest::testMirrorAcrossBatchBoundary()
{
    const auto *cs = KoColorSpaceRegistry::instance()->rgb8();
    for (bool byteLimit : {false, true}) {
        KisDabRenderingQueue queue(cs, testResourcesFactory);
        auto cache = new SurrogateCacheInterface();
        queue.setCacheInterface(cache);
        const QPointF pos(10, 10);
        const KoColor color(Qt::red, cs);
        const KisDabShape shape;
        const KisPaintInformation info(pos);
        const KisDabCacheUtils::DabRequestInfo request(color, pos, shape, info, 1.0);
        auto source = queue.addDab(request, 1, 1);
        QVERIFY(source);
        source->originalDevice = queue.fetchCachedPaintDevice();
        source->postprocessedDevice = source->originalDevice;
        source->originalDevice->setRect(QRect(0, 0, 2, 1));
        source->originalDevice->initialize(0);
        source->originalDevice->data()[0] = 123;
        queue.notifyJobFinished(source->seqNo);
        cache->typeOverride = KisDabRenderingJob::Copy;
        QVERIFY(!queue.addDab(request, 1, 1));
        QVERIFY(!queue.addDab(request, 1, 1));
        // The following independent source must not hide the cached copy at the cut.
        cache->typeOverride = KisDabRenderingJob::Dab;
        QVERIFY(queue.addDab(request, 1, 1));
        auto first = queue.takeReadyDabs(true, byteLimit ? -1 : 2, nullptr, byteLimit ? 16 : ~quint64(0));
        QCOMPARE(first.size(), 2);
        first[0].device->mirror(true, false);
        QCOMPARE(first[0].device->constData()[0], 0);
        auto second = queue.takeReadyDabs(true);
        QCOMPARE(second.size(), 1);
        QCOMPARE(second[0].device->constData()[0], 123);
    }
}

void KisDabRenderingQueueTest::testRunningJobs()
{
    const KoColorSpace *cs = KoColorSpaceRegistry::instance()->rgb8();

    KisDabRenderingQueueCache *cacheInterface = new KisDabRenderingQueueCache();
    // we do *not* initialize any options yet!

    KisDabRenderingQueue queue(cs, testResourcesFactory);
    queue.setCacheInterface(cacheInterface);


    KoColor color(Qt::red, cs);
    QPointF pos1(10,10);
    QPointF pos2(20,20);
    KisDabShape shape;
    KisPaintInformation pi1(pos1);
    KisPaintInformation pi2(pos2);

    KisDabCacheUtils::DabRequestInfo request1(color, pos1, shape, pi1, 1.0);
    KisDabCacheUtils::DabRequestInfo request2(color, pos2, shape, pi2, 1.0);

    KisDabRenderingJobSP job0 = queue.addDab(request1, OPACITY_OPAQUE_F, OPACITY_OPAQUE_F);

    QVERIFY(job0);
    QCOMPARE(job0->seqNo, 0);
    QCOMPARE(job0->generationInfo.info.pos(), request1.info.pos());
    QCOMPARE(job0->type, KisDabRenderingJob::Dab);

    QVERIFY(!job0->originalDevice);
    QVERIFY(!job0->postprocessedDevice);

    KisDabRenderingJobRunner runner(job0, &queue, 0);
    runner.run();

    QVERIFY(job0->originalDevice);
    QVERIFY(job0->postprocessedDevice);
    QCOMPARE(job0->originalDevice, job0->postprocessedDevice);

    QVERIFY(!job0->originalDevice->bounds().isEmpty());

    KisDabRenderingJobSP job1 = queue.addDab(request2, OPACITY_OPAQUE_F, OPACITY_OPAQUE_F);
    QVERIFY(!job1);

    QList<KisRenderedDab> renderedDabs = queue.takeReadyDabs();
    QCOMPARE(renderedDabs.size(), 2);

    // we did the caching
    QVERIFY(renderedDabs[0].device == renderedDabs[1].device);

    QCOMPARE(renderedDabs[0].offset, QPoint(5,5));
    QCOMPARE(renderedDabs[1].offset, QPoint(15,15));
}

#include "../KisDabRenderingExecutor.h"
#include "KisFakeRunnableStrokeJobsExecutor.h"

void KisDabRenderingQueueTest::testExecutor()
{
    const KoColorSpace *cs = KoColorSpaceRegistry::instance()->rgb8();

    QScopedPointer<KisRunnableStrokeJobsInterface> runner(new KisFakeRunnableStrokeJobsExecutor());

    KisDabRenderingExecutor executor(cs, testResourcesFactory, runner.data());

    KoColor color(Qt::red, cs);
    QPointF pos1(10,10);
    QPointF pos2(20,20);
    KisDabShape shape;
    KisPaintInformation pi1(pos1);
    KisPaintInformation pi2(pos2);

    KisDabCacheUtils::DabRequestInfo request1(color, pos1, shape, pi1, 1.0);
    KisDabCacheUtils::DabRequestInfo request2(color, pos2, shape, pi2, 1.0);

    executor.addDab(request1, 0.5, 0.25);
    executor.addDab(request2, 0.125, 1.0);

    QList<KisRenderedDab> renderedDabs = executor.takeReadyDabs();
    QCOMPARE(renderedDabs.size(), 2);

    // we did the caching
    QVERIFY(renderedDabs[0].device == renderedDabs[1].device);

    QCOMPARE(renderedDabs[0].offset, QPoint(5,5));
    QCOMPARE(renderedDabs[1].offset, QPoint(15,15));

    QCOMPARE(renderedDabs[0].opacity, 0.5);
    QCOMPARE(renderedDabs[0].flow, 0.25);
    QCOMPARE(renderedDabs[1].opacity, 0.125);
    QCOMPARE(renderedDabs[1].flow, 1.0);

}

SIMPLE_TEST_MAIN(KisDabRenderingQueueTest)
