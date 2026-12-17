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
#include <kis_mimedata.h>
#include <kis_node_model.h>
#include <kis_shape_controller.h>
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

void KisDocumentReplaceTest::testCloseWithRetainedLayerDrags()
{
    init();
    QScopedPointer<KisDocument> doc(m_doc);
    m_doc = nullptr;
    KisImageWSP weak = doc->image();
    QScopedPointer<QMimeData> firstDrag;
    QScopedPointer<QMimeData> secondDrag;
    QScopedPointer<QMimeData> clipboard;
    {
        KisImageSP image = weak.toStrongRef();
        auto *controller = dynamic_cast<KisShapeController *>(doc->shapeController());
        QVERIFY(controller);
        controller->setImage(image);
        QCoreApplication::processEvents();
        KisNodeModel model(nullptr);
        model.setDummiesFacade(controller, image, controller, nullptr, nullptr);
        const KisNodeSP layer = image->root()->firstChild();
        const QModelIndex index = model.indexFromNode(layer);
        QVERIFY(index.isValid());

        // Qt can keep multiple drag objects alive after the view goes away.
        firstDrag.reset(model.mimeData({index}));
        secondDrag.reset(model.mimeData({index}));
        QVERIFY(firstDrag && secondDrag);
        QVERIFY(KisMimeData::isNodeMimeDataFromSameImage(firstDrag.data(), image));
        bool copyNode = false;
        const auto moved =
            KisMimeData::loadNodesFast(firstDrag.data(), KisMimeData::MimeFromDragAndDrop, image, controller, copyNode);
        QVERIFY(!copyNode);
        QCOMPARE(moved, KisNodeList{layer});
        copyNode = true;
        const auto copied = KisMimeData::loadNodesFast(secondDrag.data(),
                                                       KisMimeData::MimeFromDragAndDrop,
                                                       image,
                                                       controller,
                                                       copyNode);
        QCOMPARE(copied.size(), 1);
        QVERIFY(copied.first() != layer);
        QVERIFY(!firstDrag->data("application/x-krita-node-internal-pointer").isEmpty());
        clipboard.reset(KisMimeData::mimeForLayersDeepCopy({layer}, image, image->bounds(), true));
        QVERIFY(clipboard);
    }

    doc.reset();
    QVERIFY(!weak.isValid());
    for (const auto *drag : {firstDrag.data(), secondDrag.data()}) {
        QVERIFY(drag->formats().isEmpty());
        QVERIFY(drag->data("application/x-krita-node-internal-pointer").isEmpty());
        QVERIFY(drag->data("application/zip").isEmpty());
        QVERIFY(!drag->imageData().isValid());
        const auto *payload = qobject_cast<const KisMimeData *>(drag);
        QVERIFY(payload);
        QVERIFY(payload->nodes().isEmpty());
    }
    const auto *copy = qobject_cast<const KisMimeData *>(clipboard.data());
    QVERIFY(copy);
    QCOMPARE(copy->nodes().size(), 1);
    QVERIFY(copy->clipImageFromKritaLayers(nullptr));
}

KISTEST_MAIN(KisDocumentReplaceTest)
