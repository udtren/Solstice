/*
 *  SPDX-FileCopyrightText: 2019 Tusooa Zhu <tusooa@vista.aero>
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "KisDocumentReplaceTest.h"

#include <KisDocument.h>
#include <KisPart.h>
#include <QScopedPointer>
#include <kis_group_layer.h>
#include <kis_image.h>
#include <kis_layer_utils.h>
#include <kis_types.h>
#include <testui.h>


void KisDocumentReplaceTest::init()
{
    m_doc = KisPart::instance()->createDocument();
    qDebug() << m_doc->newImage("test", 512, 512, KoColorSpaceRegistry::instance()->colorSpace("RGBA", "U8", 0), KoColor(), KisConfig::RASTER_LAYER, 1, "", 96);
}

void KisDocumentReplaceTest::finalize()
{
    delete m_doc;
    m_doc = 0;
}

void KisDocumentReplaceTest::testCopyFromDocument()
{
    init();
    QScopedPointer<KisDocument> clonedDoc(m_doc->lockAndCreateSnapshot());
    KisDocument *anotherDoc = KisPart::instance()->createDocument();
    anotherDoc->newImage("test", 512, 512, KoColorSpaceRegistry::instance()->colorSpace("RGBA", "U8", 0), KoColor(), KisConfig::RASTER_LAYER, 2, "", 96);
    KisImageSP anotherImage(anotherDoc->image());
    KisNodeSP root(anotherImage->rootLayer());
    anotherDoc->copyFromDocument(*(clonedDoc.data()));
    // image pointer should not change
    QCOMPARE(anotherImage.data(), anotherDoc->image().data());
    // root node should change
    QVERIFY(root.data() != anotherDoc->image()->rootLayer().data());
    // node count should be the same
    QList<KisNodeSP> oldNodes, newNodes;
    KisLayerUtils::recursiveApplyNodes(clonedDoc->image()->root(), [&oldNodes](KisNodeSP node) { oldNodes << node; });
    KisLayerUtils::recursiveApplyNodes(anotherDoc->image()->root(), [&newNodes](KisNodeSP node) { newNodes << node; });
    QCOMPARE(oldNodes.size(), newNodes.size());

    KisPart::instance()->removeDocument(anotherDoc);
    KisImageWSP weak = m_doc->image();
    finalize();
    QVERIFY(!weak.isValid());
}

void KisDocumentReplaceTest::testImageReferenceTracking()
{
    const bool trace = qEnvironmentVariableIntValue("SOLSTICE_TRACE_IMAGE_REFS") == 1;
    QCOMPARE(KisImageReferenceTracker::enabled, trace);
    auto space = KoColorSpaceRegistry::instance()->rgb8();
    KisImageSP first = new KisImage(nullptr, 16, 16, space, "first");
    KisImageSP second = new KisImage(nullptr, 16, 16, space, "second");
    KisImageWSP weak = first;
    KisImageSP holder = weak.toStrongRef();
    QCOMPARE(first->refCount(), 2);
    const auto owners = KisImageReferenceTracker::describe(first.data(), &first);
    QCOMPARE(owners.size(), trace ? 1 : 0);
    if (trace) {
        QVERIFY(
            owners.first().startsWith(QStringLiteral("holder=0x%1 ").arg(reinterpret_cast<quintptr>(&holder), 0, 16)));
#ifdef Q_OS_WIN
        QVERIFY(owners.first().contains(QStringLiteral("+0x")));
#endif
    }
    holder = second;
    QVERIFY(KisImageReferenceTracker::describe(first.data(), &first).isEmpty());
    first.clear();
    QVERIFY(!weak.isValid());
    QCOMPARE(KisImageReferenceTracker::describe(second.data(), &second).size(), trace ? 1 : 0);
    holder.clear();
    QVERIFY(KisImageReferenceTracker::describe(second.data(), &second).isEmpty());
    QCOMPARE(second->refCount(), 1);
}

KISTEST_MAIN(KisDocumentReplaceTest)
