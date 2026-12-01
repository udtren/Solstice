/*
 * SPDX-FileCopyrightText: 2026 Krita contributors
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <QRegularExpression>
#include <QTest>
#include <simpletest.h>

#include <KoColor.h>
#include <KoColorSpace.h>
#include <KoColorSpaceRegistry.h>
#include <KoCompositeOpRegistry.h>

#include "KisClipStackLayer.h"
#include "commands/KisClipStackRefresh_p.h"
#include "commands/kis_image_commands.h"
#include "kis_group_layer.h"
#include "kis_image.h"
#include "kis_layer_properties_icons.h"
#include "kis_paint_device.h"
#include "kis_paint_layer.h"
#include "kis_pixel_selection.h"
#include "kis_projection_leaf.h"
#include "kis_selection.h"
#include "kis_transparency_mask.h"
#include "kis_undo_adapter.h"
#include <kis_meta_data_merge_strategy_registry.h>
#include <kis_undo_stores.h>

namespace
{
const QRect imageRect(0, 0, 128, 128);

const KoColorSpace *rgb8()
{
    return KoColorSpaceRegistry::instance()->rgb8();
}

KisImageSP createImage(KisUndoStore *undoStore = nullptr)
{
    return new KisImage(undoStore, imageRect.width(), imageRect.height(), rgb8(), "clipping test");
}

KisPaintLayerSP addLayer(KisImageSP image,
                         KisNodeSP parent,
                         const QString &name,
                         const QRect &rect,
                         const QColor &color,
                         const QString &compositeOp = COMPOSITE_OVER,
                         quint8 opacity = OPACITY_OPAQUE_U8)
{
    KisPaintLayerSP layer = new KisPaintLayer(image, name, opacity, rgb8());
    layer->paintDevice()->fill(rect, KoColor(color, rgb8()));
    layer->setCompositeOpId(compositeOp);
    image->addNode(layer, parent, parent->lastChild());
    return layer;
}

KisGroupLayerSP addGroup(KisImageSP image,
                         KisNodeSP parent,
                         const QString &name,
                         const QString &compositeOp = COMPOSITE_OVER,
                         quint8 opacity = OPACITY_OPAQUE_U8)
{
    KisGroupLayerSP group = new KisGroupLayer(image, name, opacity);
    group->setCompositeOpId(compositeOp);
    image->addNode(group, parent, parent->lastChild());
    return group;
}

QByteArray refreshAndRead(KisImageSP image)
{
    image->initialRefreshGraph();
    image->waitForDone();

    QByteArray data(imageRect.width() * imageRect.height() * rgb8()->pixelSize(), '\0');
    image->projection()->readBytes(reinterpret_cast<quint8 *>(data.data()), imageRect);
    return data;
}

QByteArray read(KisImageSP image)
{
    image->waitForDone();

    QByteArray data(imageRect.width() * imageRect.height() * rgb8()->pixelSize(), '\0');
    image->projection()->readBytes(reinterpret_cast<quint8 *>(data.data()), imageRect);
    return data;
}

/**
 * The document every test starts from: a background, the base
 * "dress" (Multiply, 200), two clipped layers with their own blend modes
 * and opacities, and a normal layer on top.
 */
struct ClipScene {
    KisImageSP image;
    KisPaintLayerSP background;
    KisPaintLayerSP base;
    KisPaintLayerSP clip1;
    KisPaintLayerSP clip2;
    KisPaintLayerSP top;

    ClipScene(KisUndoStore *undoStore = nullptr)
    {
        image = createImage(undoStore);
        KisNodeSP root = image->root();
        background = addLayer(image, root, "background", imageRect, QColor(200, 200, 200));
        base = addLayer(image, root, "dress", QRect(20, 20, 60, 60), QColor(255, 0, 0), COMPOSITE_MULT, 200);
        clip1 = addLayer(image, root, "clip1", QRect(40, 0, 80, 100), QColor(0, 0, 255));
        clip2 = addLayer(image, root, "clip2", QRect(0, 50, 100, 20), QColor(0, 255, 0), COMPOSITE_SCREEN, 128);
        top = addLayer(image, root, "top", QRect(70, 70, 20, 20), QColor(255, 255, 0));
        clip1->setClipped(true);
        clip2->setClipped(true);
    }
};

/**
 * The same document built with today's tools: a group with the base's
 * blend mode and opacity around a plain base and inherit-alpha layers.
 */
struct InheritAlphaScene {
    KisImageSP image;
    KisPaintLayerSP base;
    KisPaintLayerSP clip1;

    InheritAlphaScene()
    {
        image = createImage();
        KisNodeSP root = image->root();
        addLayer(image, root, "background", imageRect, QColor(200, 200, 200));
        KisGroupLayerSP group = addGroup(image, root, "group", COMPOSITE_MULT, 200);
        base = addLayer(image, group, "dress", QRect(20, 20, 60, 60), QColor(255, 0, 0));
        clip1 = addLayer(image, group, "clip1", QRect(40, 0, 80, 100), QColor(0, 0, 255));
        KisPaintLayerSP clip2 =
            addLayer(image, group, "clip2", QRect(0, 50, 100, 20), QColor(0, 255, 0), COMPOSITE_SCREEN, 128);
        addLayer(image, root, "top", QRect(70, 70, 20, 20), QColor(255, 255, 0));
        clip1->disableAlphaChannel(true);
        clip2->disableAlphaChannel(true);
    }
};
} // namespace

class KisClippingTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testLeafTree();
    void testMatchesInheritAlphaGroup();
    void testIncrementalUpdate();
    void testUnclipRestoresPlainComposition();
    void testHiddenBaseMovesRunToNextVisibleLayer();
    void testHiddenLayersInsideRunAreSkipped();
    void testVisibilityChangeRefreshesRun();
    void testChangeOfLeavingLayerRefreshesStack();
    void testHiddenPassThroughGroupBreaksRun();
    void testStructureCommandsRefreshClipStack();
    void testEmptyLayerInsertedIntoClipRun();
    void testHiddenClippedLayer();
    void testOrphanClippedLayerIsNotClipped();
    void testGroupAsBase();
    void testBaseMaskClipsRun();
    void testNestedRunInGroup();
    void testPropertyExcludesInheritAlpha();
    void testPropertyChangeRefreshesRun();
    void testMergeDownBakesIntoBase();
    void testMergeDownOfClippedLayers();
    void testImageCopyKeepsClipping();
    void testMergeSelectedBaseAndClippedLayers();
    void testMergeSelectedClippedLayers();
    void testFlattenImageKeepsResult();
    void testToggleInheritAlphaTwiceOnClippedLayer();
};

void KisClippingTest::testLeafTree()
{
    ClipScene scene;

    KisProjectionLeafSP rootLeaf = scene.image->root()->projectionLeaf();
    KisProjectionLeafSP stackLeaf = scene.base->clipStackLayer()->projectionLeaf();

    QCOMPARE(rootLeaf->firstChild(), scene.background->projectionLeaf());
    QCOMPARE(scene.background->projectionLeaf()->nextSibling(), stackLeaf);
    QCOMPARE(stackLeaf->prevSibling(), scene.background->projectionLeaf());
    QCOMPARE(stackLeaf->nextSibling(), scene.top->projectionLeaf());
    QCOMPARE(scene.top->projectionLeaf()->prevSibling(), stackLeaf);
    QCOMPARE(stackLeaf->parent(), rootLeaf);
    QVERIFY(!stackLeaf->isRoot());
    QVERIFY(stackLeaf->isLayer());
    QVERIFY(stackLeaf->canHaveChildLayers());

    QCOMPARE(stackLeaf->firstChild(), scene.base->projectionLeaf());
    QCOMPARE(stackLeaf->lastChild(), scene.clip2->projectionLeaf());
    QCOMPARE(scene.base->projectionLeaf()->parent(), stackLeaf);
    QCOMPARE(scene.clip1->projectionLeaf()->parent(), stackLeaf);
    QVERIFY(!scene.base->projectionLeaf()->prevSibling());
    QCOMPARE(scene.base->projectionLeaf()->nextSibling(), scene.clip1->projectionLeaf());
    QCOMPARE(scene.clip1->projectionLeaf()->prevSibling(), scene.base->projectionLeaf());
    QCOMPARE(scene.clip2->projectionLeaf()->prevSibling(), scene.clip1->projectionLeaf());
    QVERIFY(!scene.clip2->projectionLeaf()->nextSibling());

    // the stack composites like the base; inside it the base is plain
    QCOMPARE(stackLeaf->compositeOpId(), QString(COMPOSITE_MULT));
    QCOMPARE(stackLeaf->opacity(), quint8(200));
    QCOMPARE(scene.base->projectionLeaf()->compositeOpId(), QString(COMPOSITE_OVER));
    QCOMPARE(scene.base->projectionLeaf()->opacity(), quint8(OPACITY_OPAQUE_U8));
    QVERIFY(scene.base->projectionLeaf()->channelFlags().isEmpty());

    const QBitArray clipFlags = scene.clip1->projectionLeaf()->channelFlags();
    QCOMPARE(clipFlags, rgb8()->channelFlags(true, false));

    // the node graph itself is unchanged
    QCOMPARE(scene.clip1->parent(), scene.image->root());
    QCOMPARE(scene.base->nextSibling(), KisNodeSP(scene.clip1));
}

void KisClippingTest::testMatchesInheritAlphaGroup()
{
    ClipScene scene;
    InheritAlphaScene reference;

    QCOMPARE(refreshAndRead(scene.image), refreshAndRead(reference.image));
}

void KisClippingTest::testIncrementalUpdate()
{
    ClipScene scene;
    InheritAlphaScene reference;
    refreshAndRead(scene.image);
    refreshAndRead(reference.image);

    // a stroke on a clipped layer, and one on the base, update through the
    // merge walker instead of a full refresh
    const QRect clipStroke(10, 10, 50, 30);
    scene.clip1->paintDevice()->fill(clipStroke, KoColor(QColor(255, 0, 255), rgb8()));
    scene.clip1->setDirty(clipStroke);
    reference.clip1->paintDevice()->fill(clipStroke, KoColor(QColor(255, 0, 255), rgb8()));
    reference.clip1->setDirty(clipStroke);
    QCOMPARE(read(scene.image), read(reference.image));

    const QRect baseStroke(70, 30, 40, 20);
    scene.base->paintDevice()->fill(baseStroke, KoColor(QColor(0, 128, 0), rgb8()));
    scene.base->setDirty(baseStroke);
    reference.base->paintDevice()->fill(baseStroke, KoColor(QColor(0, 128, 0), rgb8()));
    reference.base->setDirty(baseStroke);
    QCOMPARE(read(scene.image), read(reference.image));

    // an incremental result equals a full refresh
    const QByteArray incremental = read(scene.image);
    QCOMPARE(refreshAndRead(scene.image), incremental);
}

void KisClippingTest::testUnclipRestoresPlainComposition()
{
    ClipScene scene;
    const QByteArray clipped = refreshAndRead(scene.image);

    scene.clip1->setClipped(false);
    scene.clip2->setClipped(false);
    scene.clip1->setDirty();
    scene.clip2->setDirty();
    const QByteArray unclipped = read(scene.image);

    KisImageSP plain = createImage();
    KisNodeSP root = plain->root();
    addLayer(plain, root, "background", imageRect, QColor(200, 200, 200));
    addLayer(plain, root, "dress", QRect(20, 20, 60, 60), QColor(255, 0, 0), COMPOSITE_MULT, 200);
    addLayer(plain, root, "clip1", QRect(40, 0, 80, 100), QColor(0, 0, 255));
    addLayer(plain, root, "clip2", QRect(0, 50, 100, 20), QColor(0, 255, 0), COMPOSITE_SCREEN, 128);
    addLayer(plain, root, "top", QRect(70, 70, 20, 20), QColor(255, 255, 0));

    QCOMPARE(unclipped, refreshAndRead(plain));
    QVERIFY(clipped != unclipped);
}

void KisClippingTest::testHiddenBaseMovesRunToNextVisibleLayer()
{
    // hidden layers take no part in clipping: the run clips to the nearest
    // visible non-clipped layer below, here the background
    ClipScene scene;
    scene.base->setVisible(false);

    KisProjectionLeafSP stackLeaf = scene.background->clipStackLayer()->projectionLeaf();
    QCOMPARE(scene.image->root()->projectionLeaf()->firstChild(), stackLeaf);
    QCOMPARE(stackLeaf->firstChild(), scene.background->projectionLeaf());
    QCOMPARE(scene.background->projectionLeaf()->nextSibling(), scene.base->projectionLeaf());
    QCOMPARE(scene.base->projectionLeaf()->parent(), stackLeaf);
    QCOMPARE(scene.base->projectionLeaf()->prevSibling(), scene.background->projectionLeaf());
    QCOMPARE(scene.base->projectionLeaf()->nextSibling(), scene.clip1->projectionLeaf());
    QCOMPARE(scene.clip1->projectionLeaf()->prevSibling(), scene.base->projectionLeaf());
    QCOMPARE(scene.clip1->projectionLeaf()->parent(), stackLeaf);
    QCOMPARE(stackLeaf->lastChild(), scene.clip2->projectionLeaf());
    QVERIFY(!scene.clip2->projectionLeaf()->nextSibling());
    QCOMPARE(stackLeaf->nextSibling(), scene.top->projectionLeaf());
    QCOMPARE(scene.top->projectionLeaf()->prevSibling(), stackLeaf);
    QVERIFY(!scene.base->projectionLeaf()->isClipStackMember());
    QVERIFY(scene.clip1->projectionLeaf()->isClipStackMember());

    KisImageSP expected = createImage();
    KisNodeSP root = expected->root();
    addLayer(expected, root, "background", imageRect, QColor(200, 200, 200));
    KisPaintLayerSP clip1 = addLayer(expected, root, "clip1", QRect(40, 0, 80, 100), QColor(0, 0, 255));
    KisPaintLayerSP clip2 =
        addLayer(expected, root, "clip2", QRect(0, 50, 100, 20), QColor(0, 255, 0), COMPOSITE_SCREEN, 128);
    addLayer(expected, root, "top", QRect(70, 70, 20, 20), QColor(255, 255, 0));
    clip1->setClipped(true);
    clip2->setClipped(true);

    QCOMPARE(refreshAndRead(scene.image), refreshAndRead(expected));
}

void KisClippingTest::testHiddenLayersInsideRunAreSkipped()
{
    // the scene with a hidden group, a hidden layer and a hidden clipped
    // layer between its members renders like the scene without them
    ClipScene reference;

    KisImageSP image = createImage();
    KisNodeSP root = image->root();
    addLayer(image, root, "background", imageRect, QColor(200, 200, 200));
    KisPaintLayerSP base =
        addLayer(image, root, "dress", QRect(20, 20, 60, 60), QColor(255, 0, 0), COMPOSITE_MULT, 200);
    KisGroupLayerSP hiddenGroup = addGroup(image, root, "old");
    addLayer(image, hiddenGroup, "old child", QRect(0, 0, 128, 64), QColor(0, 255, 255));
    KisPaintLayerSP hidden = addLayer(image, root, "hidden", QRect(0, 0, 128, 128), QColor(255, 255, 255));
    KisPaintLayerSP clip1 = addLayer(image, root, "clip1", QRect(40, 0, 80, 100), QColor(0, 0, 255));
    KisPaintLayerSP hiddenClip = addLayer(image, root, "hidden clip", QRect(0, 0, 128, 128), QColor(0, 0, 0));
    KisPaintLayerSP clip2 =
        addLayer(image, root, "clip2", QRect(0, 50, 100, 20), QColor(0, 255, 0), COMPOSITE_SCREEN, 128);
    KisPaintLayerSP trailing = addLayer(image, root, "trailing", QRect(0, 0, 128, 128), QColor(0, 0, 0));
    KisPaintLayerSP top = addLayer(image, root, "top", QRect(70, 70, 20, 20), QColor(255, 255, 0));
    clip1->setClipped(true);
    hiddenClip->setClipped(true);
    clip2->setClipped(true);
    trailing->setClipped(true);
    hiddenGroup->setVisible(false);
    hidden->setVisible(false);
    hiddenClip->setVisible(false);
    trailing->setVisible(false);

    // the stack holds everything from the base to the last visible clipped
    // layer; the hidden clipped layer after it stays outside
    KisProjectionLeafSP stackLeaf = base->clipStackLayer()->projectionLeaf();
    QList<KisNodeSP> children;
    for (KisProjectionLeafSP leaf = stackLeaf->firstChild(); leaf; leaf = leaf->nextSibling()) {
        QCOMPARE(leaf->parent(), stackLeaf);
        children << leaf->node();
    }
    QCOMPARE(children,
             QList<KisNodeSP>({KisNodeSP(base),
                               KisNodeSP(hiddenGroup),
                               KisNodeSP(hidden),
                               KisNodeSP(clip1),
                               KisNodeSP(hiddenClip),
                               KisNodeSP(clip2)}));
    QList<KisNodeSP> reversed;
    for (KisProjectionLeafSP leaf = stackLeaf->lastChild(); leaf; leaf = leaf->prevSibling()) {
        reversed.prepend(leaf->node());
    }
    QCOMPARE(reversed, children);
    QCOMPARE(stackLeaf->nextSibling(), trailing->projectionLeaf());
    QCOMPARE(trailing->projectionLeaf()->prevSibling(), stackLeaf);
    QCOMPARE(trailing->projectionLeaf()->parent(), root->projectionLeaf());
    QCOMPARE(trailing->projectionLeaf()->nextSibling(), top->projectionLeaf());

    QCOMPARE(refreshAndRead(image), refreshAndRead(reference.image));

    // a stroke on a clipped layer above the hidden layers updates through
    // the merge walker
    const QRect stroke(10, 10, 50, 30);
    clip1->paintDevice()->fill(stroke, KoColor(QColor(255, 0, 255), rgb8()));
    clip1->setDirty(stroke);
    reference.clip1->paintDevice()->fill(stroke, KoColor(QColor(255, 0, 255), rgb8()));
    reference.clip1->setDirty(stroke);
    const QByteArray incremental = read(image);
    QCOMPARE(incremental, read(reference.image));
    QCOMPARE(refreshAndRead(image), incremental);
}

void KisClippingTest::testVisibilityChangeRefreshesRun()
{
    // hiding "middle" moves clip from middle onto the base, which changes
    // pixels outside the bounds of middle; so does showing it again
    KisSurrogateUndoStore *undoStore = new KisSurrogateUndoStore();
    KisImageSP image = createImage(undoStore);
    KisNodeSP root = image->root();
    addLayer(image, root, "background", imageRect, QColor(200, 200, 200));
    KisPaintLayerSP base = addLayer(image, root, "base", QRect(0, 0, 100, 100), QColor(255, 0, 0));
    KisPaintLayerSP middle = addLayer(image, root, "middle", QRect(40, 40, 20, 20), QColor(0, 255, 0));
    KisPaintLayerSP clip = addLayer(image, root, "clip", QRect(0, 0, 128, 128), QColor(0, 0, 255));
    clip->setClipped(true);
    const QByteArray initial = refreshAndRead(image);

    KisLayerPropertiesIcons::setNodePropertyAutoUndo(middle, KisLayerPropertiesIcons::visible, false, image);
    const QByteArray hidden = read(image);
    QCOMPARE(hidden, refreshAndRead(image));
    QVERIFY(hidden != initial);

    undoStore->undo();
    const QByteArray restored = read(image);
    QCOMPARE(restored, refreshAndRead(image));
    QCOMPARE(restored, initial);

    // the stack of the base goes out of use while the base shrinks; hiding
    // middle again must not bring the old pixels of the stack back
    const QRect erased(50, 0, 50, 100);
    base->paintDevice()->clear(erased);
    base->setDirty(erased);
    read(image);
    KisLayerPropertiesIcons::setNodePropertyAutoUndo(middle, KisLayerPropertiesIcons::visible, false, image);
    const QByteArray shrunk = read(image);
    QCOMPARE(shrunk, refreshAndRead(image));

    // hiding the base itself moves the run to the background
    KisLayerPropertiesIcons::setNodePropertyAutoUndo(base, KisLayerPropertiesIcons::visible, false, image);
    const QByteArray baseHidden = read(image);
    QCOMPARE(baseHidden, refreshAndRead(image));
    QVERIFY(baseHidden != shrunk);

    KisLayerPropertiesIcons::setNodePropertyAutoUndo(base, KisLayerPropertiesIcons::visible, true, image);
    const QByteArray baseShown = read(image);
    QCOMPARE(baseShown, refreshAndRead(image));
    QCOMPARE(baseShown, shrunk);
}

void KisClippingTest::testChangeOfLeavingLayerRefreshesStack()
{
    // a layer that leaves a stack which stays in use: the update starts at
    // the layer, outside the stack, so the stack needs its own update
    auto setProperty = [](KisImageSP image, KisNodeSP node, const KoID &id, bool value) {
        KisLayerPropertiesIcons::setNodePropertyAutoUndo(node, id, value, image);
        const QByteArray updated = read(image);
        return updated == refreshAndRead(image);
    };
    auto undoAndCheck = [](KisImageSP image, KisSurrogateUndoStore *undoStore) {
        undoStore->undo();
        const QByteArray updated = read(image);
        return updated == refreshAndRead(image);
    };

    {
        // hiding, undoing and showing the last clipped layer of a run
        KisSurrogateUndoStore *undoStore = new KisSurrogateUndoStore();
        ClipScene scene(undoStore);
        refreshAndRead(scene.image);
        QVERIFY(setProperty(scene.image, scene.clip2, KisLayerPropertiesIcons::visible, false));
        QVERIFY(undoAndCheck(scene.image, undoStore));
        QVERIFY(setProperty(scene.image, scene.clip2, KisLayerPropertiesIcons::visible, false));
        QVERIFY(setProperty(scene.image, scene.clip2, KisLayerPropertiesIcons::visible, true));
    }

    {
        // unclipping, undoing and clipping the last clipped layer of a run
        KisSurrogateUndoStore *undoStore = new KisSurrogateUndoStore();
        ClipScene scene(undoStore);
        refreshAndRead(scene.image);
        QVERIFY(setProperty(scene.image, scene.clip2, KisLayerPropertiesIcons::clipping, false));
        QVERIFY(undoAndCheck(scene.image, undoStore));
        QVERIFY(setProperty(scene.image, scene.clip2, KisLayerPropertiesIcons::clipping, false));
        QVERIFY(setProperty(scene.image, scene.clip2, KisLayerPropertiesIcons::clipping, true));
    }

    {
        // a hidden layer between two clipped layers becomes a base: the
        // layer above it leaves the lower stack
        KisSurrogateUndoStore *undoStore = new KisSurrogateUndoStore();
        ClipScene scene(undoStore);
        KisPaintLayerSP middle = new KisPaintLayer(scene.image, "middle", OPACITY_OPAQUE_U8, rgb8());
        middle->paintDevice()->fill(QRect(60, 40, 60, 60), KoColor(QColor(255, 128, 0), rgb8()));
        middle->setVisible(false);
        scene.image->addNode(middle, scene.image->root(), scene.clip1);
        refreshAndRead(scene.image);
        QVERIFY(setProperty(scene.image, middle, KisLayerPropertiesIcons::visible, true));
        QVERIFY(undoAndCheck(scene.image, undoStore));
        QVERIFY(setProperty(scene.image, middle, KisLayerPropertiesIcons::visible, true));
        QVERIFY(setProperty(scene.image, middle, KisLayerPropertiesIcons::visible, false));
        QVERIFY(setProperty(scene.image, middle, KisLayerPropertiesIcons::clipping, true));
        QVERIFY(setProperty(scene.image, middle, KisLayerPropertiesIcons::visible, true));
        QVERIFY(setProperty(scene.image, middle, KisLayerPropertiesIcons::clipping, false));
        QVERIFY(undoAndCheck(scene.image, undoStore));
    }
}

void KisClippingTest::testHiddenPassThroughGroupBreaksRun()
{
    // A hidden pass-through group is not skipped by clip runs because its
    // children are leaves of its parent, not of a clip stack.
    KisImageSP image = createImage();
    KisNodeSP root = image->root();
    KisPaintLayerSP base = addLayer(image, root, "base", QRect(20, 20, 40, 40), QColor(255, 0, 0));
    KisGroupLayerSP ptGroup = addGroup(image, root, "pt");
    ptGroup->setPassThroughMode(true);
    KisPaintLayerSP ptChild = addLayer(image, ptGroup, "ptChild", QRect(0, 0, 128, 128), QColor(0, 255, 255));
    ptGroup->setVisible(false);
    KisPaintLayerSP clip = addLayer(image, root, "clip", QRect(0, 0, 128, 128), QColor(0, 0, 255));
    clip->setClipped(true);

    QCOMPARE(base->projectionLeaf()->parent(), root->projectionLeaf());
    QCOMPARE(clip->projectionLeaf()->parent(), root->projectionLeaf());
    QVERIFY(!base->projectionLeaf()->isClipStackMember());
    QVERIFY(!clip->projectionLeaf()->isClipStackMember());

    // verify full forward and backward sibling traversal of root
    QList<KisNodeSP> forward;
    for (KisProjectionLeafSP leaf = root->projectionLeaf()->firstChild(); leaf; leaf = leaf->nextSibling()) {
        QCOMPARE(leaf->parent(), root->projectionLeaf());
        forward << leaf->node();
    }
    QCOMPARE(forward, QList<KisNodeSP>({KisNodeSP(base), KisNodeSP(ptChild), KisNodeSP(ptGroup), KisNodeSP(clip)}));

    QList<KisNodeSP> backward;
    for (KisProjectionLeafSP leaf = root->projectionLeaf()->lastChild(); leaf; leaf = leaf->prevSibling()) {
        backward.prepend(leaf->node());
    }
    QCOMPARE(backward, forward);

    KisImageSP expected = createImage();
    addLayer(expected, expected->root(), "base", QRect(20, 20, 40, 40), QColor(255, 0, 0));
    addLayer(expected, expected->root(), "clip", QRect(0, 0, 128, 128), QColor(0, 0, 255));
    QCOMPARE(refreshAndRead(image), refreshAndRead(expected));
}

void KisClippingTest::testStructureCommandsRefreshClipStack()
{
    auto checkMatchesFullRefresh = [](KisImageSP image) {
        const QByteArray incremental = read(image);
        return incremental == refreshAndRead(image);
    };

    {
        // Removing the last clipped layer with a visible sibling above it
        KisSurrogateUndoStore *undoStore = new KisSurrogateUndoStore();
        ClipScene scene(undoStore);
        refreshAndRead(scene.image);

        scene.image->undoAdapter()->addCommand(new KisImageLayerRemoveCommand(scene.image, scene.clip2));
        QVERIFY(checkMatchesFullRefresh(scene.image));

        undoStore->undo();
        QVERIFY(checkMatchesFullRefresh(scene.image));
    }

    {
        // Removing the last clipped layer with a hidden sibling above it
        KisSurrogateUndoStore *undoStore = new KisSurrogateUndoStore();
        ClipScene scene(undoStore);
        KisPaintLayerSP trailingHidden = new KisPaintLayer(scene.image, "trailingHidden", OPACITY_OPAQUE_U8, rgb8());
        trailingHidden->paintDevice()->fill(imageRect, KoColor(QColor(128, 0, 128), rgb8()));
        trailingHidden->setVisible(false);
        scene.image->addNode(trailingHidden, scene.image->root(), scene.clip2);
        refreshAndRead(scene.image);

        scene.image->undoAdapter()->addCommand(new KisImageLayerRemoveCommand(scene.image, scene.clip2));
        QVERIFY(checkMatchesFullRefresh(scene.image));

        undoStore->undo();
        QVERIFY(checkMatchesFullRefresh(scene.image));
    }

    {
        // Adding a visible non-clipped layer splits an existing clip run;
        // removing it via undo merges the run back.
        KisSurrogateUndoStore *undoStore = new KisSurrogateUndoStore();
        ClipScene scene(undoStore);
        refreshAndRead(scene.image);

        KisPaintLayerSP middle = new KisPaintLayer(scene.image, "middle", OPACITY_OPAQUE_U8, rgb8());
        middle->paintDevice()->fill(QRect(60, 40, 60, 60), KoColor(QColor(255, 128, 0), rgb8()));
        scene.image->undoAdapter()->addCommand(
            new KisImageLayerAddCommand(scene.image, middle, scene.image->root(), scene.clip1));
        QVERIFY(checkMatchesFullRefresh(scene.image));

        undoStore->undo();
        QVERIFY(checkMatchesFullRefresh(scene.image));
    }

    {
        // Removing a splitting layer and restoring it via remove-command undo
        KisSurrogateUndoStore *undoStore = new KisSurrogateUndoStore();
        ClipScene scene(undoStore);
        KisPaintLayerSP middle = new KisPaintLayer(scene.image, "middle", OPACITY_OPAQUE_U8, rgb8());
        middle->paintDevice()->fill(QRect(60, 40, 60, 60), KoColor(QColor(255, 128, 0), rgb8()));
        scene.image->addNode(middle, scene.image->root(), scene.clip1);
        refreshAndRead(scene.image);

        scene.image->undoAdapter()->addCommand(new KisImageLayerRemoveCommand(scene.image, middle));
        QVERIFY(checkMatchesFullRefresh(scene.image));

        undoStore->undo();
        QVERIFY(checkMatchesFullRefresh(scene.image));
    }

    {
        // Moving a clipped layer within the same parent onto another base
        KisSurrogateUndoStore *undoStore = new KisSurrogateUndoStore();
        ClipScene scene(undoStore);
        refreshAndRead(scene.image);

        scene.image->undoAdapter()->addCommand(
            new KisImageLayerMoveCommand(scene.image, scene.clip2, scene.image->root(), scene.top));
        QVERIFY(checkMatchesFullRefresh(scene.image));

        undoStore->undo();
        QVERIFY(checkMatchesFullRefresh(scene.image));
    }

    {
        // Moving a non-clipped layer from another group into the middle of a run
        KisSurrogateUndoStore *undoStore = new KisSurrogateUndoStore();
        ClipScene scene(undoStore);
        KisGroupLayerSP other = addGroup(scene.image, scene.image->root(), "other");
        KisPaintLayerSP mover = addLayer(scene.image, other, "mover", QRect(60, 40, 60, 60), QColor(255, 128, 0));
        refreshAndRead(scene.image);

        scene.image->undoAdapter()->addCommand(
            new KisImageLayerMoveCommand(scene.image, mover, scene.image->root(), scene.clip1));
        QVERIFY(checkMatchesFullRefresh(scene.image));

        undoStore->undo();
        QVERIFY(checkMatchesFullRefresh(scene.image));
    }
}

void KisClippingTest::testEmptyLayerInsertedIntoClipRun()
{
    // Reproduces inserting a new empty paint layer between a hidden group
    // and clipped layers above it (KisLayerManager::addLayerCommon): even
    // though the new layer is empty, it steals the clip run and must trigger
    // add/undo updates so the canvas clears and subsequent painting does not
    // leave stale clipped pixels outside the stroke.
    KisSurrogateUndoStore *undoStore = new KisSurrogateUndoStore();
    KisImageSP image = createImage(undoStore);
    KisNodeSP root = image->root();
    KisPaintLayerSP background = addLayer(image, root, "Background", imageRect, QColor(240, 240, 240));
    KisGroupLayerSP oldGroup = addGroup(image, root, "old");
    addLayer(image, oldGroup, "old child", QRect(0, 0, 128, 64), QColor(128, 128, 128));
    oldGroup->setVisible(false);
    KisPaintLayerSP clip1 = addLayer(image, root, "Paint Layer 21", QRect(0, 0, 128, 128), QColor(0, 0, 255));
    KisGroupLayerSP clip2 = addGroup(image, root, "Group 3");
    addLayer(image, clip2, "cloud", QRect(10, 10, 100, 100), QColor(255, 0, 0));
    clip1->setClipped(true);
    clip2->setClipped(true);
    const QByteArray initial = refreshAndRead(image);

    KisPaintLayerSP emptyLayer = new KisPaintLayer(image, "Paint Layer 40", OPACITY_OPAQUE_U8, rgb8());
    QVERIFY(KisClipStackRefresh::insertionAffectsClipRun(emptyLayer, root, oldGroup));
    QVERIFY(KisClipStackRefresh::insertionAffectsClipRun(emptyLayer, root, background));
    QVERIFY(!KisClipStackRefresh::insertionAffectsClipRun(emptyLayer, root, clip2));

    KisPaintLayerSP newClipped = new KisPaintLayer(image, "New Clipped", OPACITY_OPAQUE_U8, rgb8());
    newClipped->setClipped(true);
    QVERIFY(KisClipStackRefresh::insertionAffectsClipRun(newClipped, root, clip2));

    const bool updateImage = KisClipStackRefresh::insertionAffectsClipRun(emptyLayer, root, oldGroup);
    image->undoAdapter()->addCommand(
        new KisImageLayerAddCommand(image, emptyLayer, root, oldGroup, updateImage, updateImage));
    const QByteArray afterAdd = read(image);
    QCOMPARE(afterAdd, refreshAndRead(image));
    QVERIFY(afterAdd != initial);

    // Painting on the newly added empty layer updates cleanly with no stale
    // clipped pixels remaining outside the painted region.
    const QRect stroke(30, 30, 40, 40);
    emptyLayer->paintDevice()->fill(stroke, KoColor(QColor(128, 140, 80), rgb8()));
    emptyLayer->setDirty(stroke);
    const QByteArray afterPaint = read(image);
    QCOMPARE(afterPaint, refreshAndRead(image));

    // Undoing the layer addition restores the clipped layers onto Background.
    undoStore->undo();
    const QByteArray afterUndo = read(image);
    QCOMPARE(afterUndo, refreshAndRead(image));
    QCOMPARE(afterUndo, initial);
}

void KisClippingTest::testHiddenClippedLayer()
{
    ClipScene scene;
    InheritAlphaScene reference;
    scene.clip1->setVisible(false);
    reference.clip1->setVisible(false);

    QCOMPARE(refreshAndRead(scene.image), refreshAndRead(reference.image));
}

void KisClippingTest::testOrphanClippedLayerIsNotClipped()
{
    KisImageSP image = createImage();
    KisPaintLayerSP lowest = addLayer(image, image->root(), "lowest", QRect(10, 10, 50, 50), QColor(0, 0, 255));
    addLayer(image, image->root(), "above", QRect(30, 30, 50, 50), QColor(255, 0, 0));
    lowest->setClipped(true);

    QVERIFY(!lowest->projectionLeaf()->parent()->node()->inherits("KisClipStackLayer"));
    QCOMPARE(lowest->projectionLeaf()->parent(), image->root()->projectionLeaf());

    KisImageSP expected = createImage();
    addLayer(expected, expected->root(), "lowest", QRect(10, 10, 50, 50), QColor(0, 0, 255));
    addLayer(expected, expected->root(), "above", QRect(30, 30, 50, 50), QColor(255, 0, 0));

    QCOMPARE(refreshAndRead(image), refreshAndRead(expected));
}

void KisClippingTest::testGroupAsBase()
{
    KisImageSP image = createImage();
    KisNodeSP root = image->root();
    addLayer(image, root, "background", imageRect, QColor(200, 200, 200));
    KisGroupLayerSP baseGroup = addGroup(image, root, "base group", COMPOSITE_OVER, 220);
    addLayer(image, baseGroup, "part1", QRect(10, 10, 40, 40), QColor(255, 0, 0));
    addLayer(image, baseGroup, "part2", QRect(60, 60, 40, 40), QColor(0, 0, 255));
    KisPaintLayerSP clip = addLayer(image, root, "clip", QRect(0, 30, 128, 50), QColor(0, 255, 0), COMPOSITE_MULT);
    clip->setClipped(true);

    QCOMPARE(clip->projectionLeaf()->parent()->firstChild(), baseGroup->projectionLeaf());

    KisImageSP expected = createImage();
    KisNodeSP expectedRoot = expected->root();
    addLayer(expected, expectedRoot, "background", imageRect, QColor(200, 200, 200));
    KisGroupLayerSP outer = addGroup(expected, expectedRoot, "outer", COMPOSITE_OVER, 220);
    KisGroupLayerSP inner = addGroup(expected, outer, "base group");
    addLayer(expected, inner, "part1", QRect(10, 10, 40, 40), QColor(255, 0, 0));
    addLayer(expected, inner, "part2", QRect(60, 60, 40, 40), QColor(0, 0, 255));
    KisPaintLayerSP expectedClip =
        addLayer(expected, outer, "clip", QRect(0, 30, 128, 50), QColor(0, 255, 0), COMPOSITE_MULT);
    expectedClip->disableAlphaChannel(true);

    QCOMPARE(refreshAndRead(image), refreshAndRead(expected));
}

void KisClippingTest::testBaseMaskClipsRun()
{
    auto addMask = [](KisImageSP image, KisLayerSP layer) {
        KisTransparencyMaskSP mask = new KisTransparencyMask(image, "mask");
        mask->initSelection(layer);
        mask->selection()->pixelSelection()->clear();
        mask->selection()->pixelSelection()->select(QRect(0, 0, 50, 128));
        image->addNode(mask, layer);
    };

    ClipScene scene;
    InheritAlphaScene reference;
    addMask(scene.image, scene.base);
    addMask(reference.image, reference.base);

    QCOMPARE(refreshAndRead(scene.image), refreshAndRead(reference.image));
}

void KisClippingTest::testNestedRunInGroup()
{
    KisImageSP image = createImage();
    KisNodeSP root = image->root();
    addLayer(image, root, "background", imageRect, QColor(200, 200, 200));
    KisGroupLayerSP group = addGroup(image, root, "group");
    addLayer(image, group, "below", QRect(0, 0, 30, 128), QColor(0, 0, 0));
    KisPaintLayerSP base = addLayer(image, group, "base", QRect(20, 20, 60, 60), QColor(255, 0, 0));
    KisPaintLayerSP clip = addLayer(image, group, "clip", QRect(40, 0, 80, 100), QColor(0, 0, 255));
    clip->setClipped(true);

    QCOMPARE(group->projectionLeaf()->lastChild(), base->clipStackLayer()->projectionLeaf());

    KisImageSP expected = createImage();
    KisNodeSP expectedRoot = expected->root();
    addLayer(expected, expectedRoot, "background", imageRect, QColor(200, 200, 200));
    KisGroupLayerSP expectedGroup = addGroup(expected, expectedRoot, "group");
    addLayer(expected, expectedGroup, "below", QRect(0, 0, 30, 128), QColor(0, 0, 0));
    KisGroupLayerSP stack = addGroup(expected, expectedGroup, "stack");
    addLayer(expected, stack, "base", QRect(20, 20, 60, 60), QColor(255, 0, 0));
    KisPaintLayerSP expectedClip = addLayer(expected, stack, "clip", QRect(40, 0, 80, 100), QColor(0, 0, 255));
    expectedClip->disableAlphaChannel(true);

    QCOMPARE(refreshAndRead(image), refreshAndRead(expected));
}

namespace
{
void mergeDown(KisImageSP image, KisLayerSP layer)
{
    image->mergeDown(layer, KisMetaData::MergeStrategyRegistry::instance()->get("Drop"));
    image->waitForDone();
}

KisLayerSP findLayer(KisImageSP image, const QString &name)
{
    for (KisNodeSP node = image->root()->firstChild(); node; node = node->nextSibling()) {
        if (node->name() == name) {
            return qobject_cast<KisLayer *>(node.data());
        }
    }
    return KisLayerSP();
}
} // namespace

void KisClippingTest::testPropertyExcludesInheritAlpha()
{
    KisSurrogateUndoStore *undoStore = new KisSurrogateUndoStore();
    ClipScene scene(undoStore);
    scene.clip1->setClipped(false);
    scene.clip1->disableAlphaChannel(true);

    // switching clipping on switches inherit alpha off, and undo restores it
    KisLayerPropertiesIcons::setNodePropertyAutoUndo(scene.clip1, KisLayerPropertiesIcons::clipping, true, scene.image);
    scene.image->waitForDone();
    QVERIFY(scene.clip1->isClipped());
    QVERIFY(!scene.clip1->alphaChannelDisabled());
    undoStore->undo();
    scene.image->waitForDone();
    QVERIFY(!scene.clip1->isClipped());
    QVERIFY(scene.clip1->alphaChannelDisabled());

    // and the other way round
    scene.clip1->disableAlphaChannel(false);
    scene.clip1->setClipped(true);
    KisLayerPropertiesIcons::setNodePropertyAutoUndo(scene.clip1,
                                                     KisLayerPropertiesIcons::inheritAlpha,
                                                     true,
                                                     scene.image);
    scene.image->waitForDone();
    QVERIFY(!scene.clip1->isClipped());
    QVERIFY(scene.clip1->alphaChannelDisabled());
    undoStore->undo();
    scene.image->waitForDone();
    QVERIFY(scene.clip1->isClipped());
    QVERIFY(!scene.clip1->alphaChannelDisabled());
}

void KisClippingTest::testPropertyChangeRefreshesRun()
{
    // clip is clipped to middle; clipping middle moves clip onto the base,
    // which changes pixels outside middle's own bounds
    KisSurrogateUndoStore *undoStore = new KisSurrogateUndoStore();
    KisImageSP image = createImage(undoStore);
    KisNodeSP root = image->root();
    addLayer(image, root, "background", imageRect, QColor(200, 200, 200));
    addLayer(image, root, "base", QRect(0, 0, 100, 100), QColor(255, 0, 0));
    KisPaintLayerSP middle = addLayer(image, root, "middle", QRect(40, 40, 20, 20), QColor(0, 255, 0));
    KisPaintLayerSP clip = addLayer(image, root, "clip", QRect(0, 0, 128, 128), QColor(0, 0, 255));
    clip->setClipped(true);
    refreshAndRead(image);

    KisLayerPropertiesIcons::setNodePropertyAutoUndo(middle, KisLayerPropertiesIcons::clipping, true, image);
    const QByteArray updated = read(image);
    QCOMPARE(updated, refreshAndRead(image));

    undoStore->undo();
    const QByteArray restored = read(image);
    QCOMPARE(restored, refreshAndRead(image));
    QVERIFY(restored != updated);
}

void KisClippingTest::testMergeDownBakesIntoBase()
{
    ClipScene scene;
    const QByteArray before = refreshAndRead(scene.image);

    mergeDown(scene.image, scene.clip1);

    KisLayerSP merged = findLayer(scene.image, "dress");
    QVERIFY(merged);
    QVERIFY(!findLayer(scene.image, "clip1"));
    QVERIFY(!merged->isClipped());
    QCOMPARE(merged->compositeOpId(), QString(COMPOSITE_MULT));
    QCOMPARE(merged->opacity(), quint8(200));

    // clip2 now clips to the merged layer and nothing looks different
    KisLayerSP clip2 = findLayer(scene.image, "clip2");
    QVERIFY(clip2 && clip2->isClipped());
    QCOMPARE(clip2->projectionLeaf()->parent(), merged->clipStackLayer()->projectionLeaf());
    QCOMPARE(read(scene.image), before);
    QCOMPARE(refreshAndRead(scene.image), before);
}

void KisClippingTest::testMergeDownOfClippedLayers()
{
    ClipScene scene;
    scene.clip2->setCompositeOpId(COMPOSITE_OVER);
    scene.clip2->setOpacity(OPACITY_OPAQUE_U8);
    const QByteArray before = refreshAndRead(scene.image);

    // two clipped layers with the same blend options merge into one
    // clipped layer that looks the same
    mergeDown(scene.image, scene.clip2);

    KisLayerSP merged = findLayer(scene.image, "clip1");
    QVERIFY(merged);
    QVERIFY(!findLayer(scene.image, "clip2"));
    QVERIFY(merged->isClipped());
    QCOMPARE(merged->projectionLeaf()->parent(), scene.base->clipStackLayer()->projectionLeaf());
    QCOMPARE(refreshAndRead(scene.image), before);
}

void KisClippingTest::testImageCopyKeepsClipping()
{
    // Saving copies the image. The copy's bases must not take a strong
    // reference to the image under construction: releasing it deleted the
    // copy (crash on saving a .kra with clipping, 2026-10-27).
    ClipScene scene;
    const QByteArray before = refreshAndRead(scene.image);

    KisImageSP copy = scene.image->clone(true);
    QVERIFY(copy);
    KisLayerSP clip1 = findLayer(copy, "clip1");
    KisLayerSP base = findLayer(copy, "dress");
    QVERIFY(clip1 && base);
    QVERIFY(clip1->isClipped());
    QVERIFY(!base->isClipped());
    QCOMPARE(clip1->projectionLeaf()->parent(), base->clipStackLayer()->projectionLeaf());
    QCOMPARE(refreshAndRead(copy), before);
}

void KisClippingTest::testMergeSelectedBaseAndClippedLayers()
{
    // with a Normal base at full opacity, Merge Selected of a whole stack
    // gives one unclipped layer that looks the same
    ClipScene scene;
    scene.base->setCompositeOpId(COMPOSITE_OVER);
    scene.base->setOpacity(OPACITY_OPAQUE_U8);
    const QByteArray before = refreshAndRead(scene.image);

    scene.image->mergeMultipleLayers(KisNodeList() << scene.base << scene.clip1 << scene.clip2, scene.clip2);
    scene.image->waitForDone();

    QVERIFY(!findLayer(scene.image, "clip1"));
    QVERIFY(!findLayer(scene.image, "clip2"));
    int clippedCount = 0;
    for (KisNodeSP node = scene.image->root()->firstChild(); node; node = node->nextSibling()) {
        KisLayer *layer = qobject_cast<KisLayer *>(node.data());
        clippedCount += layer && layer->isClipped();
    }
    QCOMPARE(clippedCount, 0);
    QCOMPARE(scene.image->root()->childCount(), 3u);
    QCOMPARE(refreshAndRead(scene.image), before);
}

void KisClippingTest::testMergeSelectedClippedLayers()
{
    // clipped layers alone merge into one clipped layer
    ClipScene scene;
    scene.clip2->setCompositeOpId(COMPOSITE_OVER);
    scene.clip2->setOpacity(OPACITY_OPAQUE_U8);
    const QByteArray before = refreshAndRead(scene.image);

    scene.image->mergeMultipleLayers(KisNodeList() << scene.clip1 << scene.clip2, scene.clip2);
    scene.image->waitForDone();

    QVERIFY(!findLayer(scene.image, "clip2"));
    KisLayerSP merged = qobject_cast<KisLayer *>(scene.base->nextSibling().data());
    QVERIFY(merged);
    QVERIFY(merged->isClipped());
    QCOMPARE(merged->projectionLeaf()->parent(), scene.base->clipStackLayer()->projectionLeaf());
    QCOMPARE(refreshAndRead(scene.image), before);
}

void KisClippingTest::testFlattenImageKeepsResult()
{
    ClipScene scene;
    const QByteArray before = refreshAndRead(scene.image);

    scene.image->flatten(scene.top);
    scene.image->waitForDone();

    QCOMPARE(scene.image->root()->childCount(), 1u);
    QCOMPARE(refreshAndRead(scene.image), before);
}

void KisClippingTest::testToggleInheritAlphaTwiceOnClippedLayer()
{
    // Toggling inherit alpha twice on a clipped layer merges the two undo
    // commands. Their property lists must record that clipping went off,
    // or the merge asserts (Shift+G twice, 2026-10-27).
    QTest::failOnWarning(QRegularExpression(QStringLiteral("SAFE ASSERT")));

    KisSurrogateUndoStore *undoStore = new KisSurrogateUndoStore();
    ClipScene scene(undoStore);
    refreshAndRead(scene.image);

    KisLayerPropertiesIcons::setNodePropertyAutoUndo(scene.clip1,
                                                     KisLayerPropertiesIcons::inheritAlpha,
                                                     true,
                                                     scene.image);
    scene.image->waitForDone();
    QVERIFY(!scene.clip1->isClipped());
    QVERIFY(scene.clip1->alphaChannelDisabled());

    KisLayerPropertiesIcons::setNodePropertyAutoUndo(scene.clip1,
                                                     KisLayerPropertiesIcons::inheritAlpha,
                                                     false,
                                                     scene.image);
    scene.image->waitForDone();
    QVERIFY(!scene.clip1->isClipped());
    QVERIFY(!scene.clip1->alphaChannelDisabled());

    // however the commands merged, undoing all of them restores clipping
    undoStore->undoAll();
    scene.image->waitForDone();
    QVERIFY(scene.clip1->isClipped());
    QVERIFY(!scene.clip1->alphaChannelDisabled());
}

SIMPLE_TEST_MAIN(KisClippingTest)
#include "KisClippingTest.moc"
