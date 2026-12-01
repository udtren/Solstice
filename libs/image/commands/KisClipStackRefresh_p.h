/*
 * SPDX-FileCopyrightText: 2026 Krita contributors
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef KIS_CLIP_STACK_REFRESH_P_H
#define KIS_CLIP_STACK_REFRESH_P_H

#include <QRect>

#include "kis_group_layer.h"
#include "kis_layer.h"
#include "kis_node.h"
#include "kis_projection_leaf.h"
#include "kis_selection_mask.h"

namespace KisClipStackRefresh
{

inline bool isPassThroughGroup(const KisNode *node)
{
    const KisGroupLayer *group = qobject_cast<const KisGroupLayer *>(node);
    return group && group->passThroughMode();
}

/**
 * Solstice: a merge walker never descends into lower siblings, so when a
 * node leaves or splits a clip stack that stays in use below it, dirtying
 * that node alone leaves the lower stack's projection stale.
 *
 * Returns the nearest visible non-clipped layer below \p siblingStart whose
 * clip stack is still active and does not contain \p updatedNode (the node
 * about to be dirtied).
 */
inline KisNodeSP staleClipBaseBelow(KisNodeSP siblingStart, KisNodeSP updatedNode)
{
    KisProjectionLeafSP updatedParent = updatedNode ? updatedNode->projectionLeaf()->parent() : KisProjectionLeafSP();

    for (KisNodeSP prev = siblingStart; prev; prev = prev->prevSibling()) {
        if (qobject_cast<const KisSelectionMask *>(prev.data())) {
            continue;
        }
        KisLayer *prevLayer = qobject_cast<KisLayer *>(prev.data());
        if (!prevLayer || prevLayer->isFakeNode() || isPassThroughGroup(prevLayer)) {
            return KisNodeSP();
        }
        if (prevLayer->visible(false) && !prevLayer->isClipped()) {
            KisProjectionLeafSP leaf = prevLayer->projectionLeaf();
            if (leaf->isClipStackMember() && leaf->parent() != updatedParent) {
                return prev;
            }
            return KisNodeSP();
        }
    }

    return KisNodeSP();
}

/**
 * Solstice: dirties the surviving clip stack below \p node when \p node
 * splits or sits above it outside that stack and a clip run is involved.
 * Used after inserting or moving \p node into a parent.
 */
inline void dirtyStaleClipBaseForInsertedNode(KisNodeSP node, const QRect &rect)
{
    if (!node || qobject_cast<const KisSelectionMask *>(node.data())) {
        return;
    }

    KisLayer *layer = qobject_cast<KisLayer *>(node.data());
    const bool passThrough = isPassThroughGroup(node.data());
    if (layer && !layer->isFakeNode() && !passThrough && !layer->visible(false)) {
        return;
    }

    bool runInvolved = layer && !layer->isFakeNode() && !passThrough && layer->isClipped();
    for (KisNodeSP next = node->nextSibling(); next && !runInvolved; next = next->nextSibling()) {
        if (qobject_cast<const KisSelectionMask *>(next.data())) {
            continue;
        }
        KisLayer *nextLayer = qobject_cast<KisLayer *>(next.data());
        if (!nextLayer || nextLayer->isFakeNode() || isPassThroughGroup(nextLayer)) {
            break;
        }
        if (nextLayer->visible(false)) {
            runInvolved = nextLayer->isClipped();
            break;
        }
    }
    if (!runInvolved) {
        return;
    }

    if (KisNodeSP base = staleClipBaseBelow(node->prevSibling(), node)) {
        base->setDirty(rect);
    }
}

/**
 * Solstice: whether inserting \p node into \p parent directly above \p above
 * affects a clip run (either \p node is clipped, or the next visible layer
 * above the insertion point is clipped). Even an empty layer then changes
 * the projection and must trigger updates on add/undo.
 */
inline bool insertionAffectsClipRun(KisNodeSP node, KisNodeSP parent, KisNodeSP above)
{
    if (!node || !parent || isPassThroughGroup(parent.data())) {
        return false;
    }

    const KisLayer *layer = qobject_cast<const KisLayer *>(node.data());
    if (!layer || layer->isFakeNode()) {
        return false;
    }

    const bool passThrough = isPassThroughGroup(layer);
    if (!passThrough && !layer->visible(false)) {
        return false;
    }

    if (!passThrough && layer->isClipped()) {
        return true;
    }

    for (KisNodeSP next = above ? above->nextSibling() : parent->firstChild(); next; next = next->nextSibling()) {
        if (qobject_cast<const KisSelectionMask *>(next.data())) {
            continue;
        }
        const KisLayer *nextLayer = qobject_cast<const KisLayer *>(next.data());
        if (!nextLayer || nextLayer->isFakeNode() || isPassThroughGroup(nextLayer)) {
            return false;
        }
        if (nextLayer->visible(false)) {
            return nextLayer->isClipped();
        }
    }

    return false;
}

} // namespace KisClipStackRefresh

#endif // KIS_CLIP_STACK_REFRESH_P_H
