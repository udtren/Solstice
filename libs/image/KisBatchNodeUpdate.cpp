/*
 *  SPDX-FileCopyrightText: 2021 Dmitry Kazakov <dimula73@gmail.com>
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "KisBatchNodeUpdate.h"

#include "kis_node.h"
#include <QHash>
#include <algorithm>

KisBatchNodeUpdate::KisBatchNodeUpdate(const std::vector<std::pair<KisNodeSP, QRect>> &rhs)
    : std::vector<std::pair<KisNodeSP, QRect>>(rhs)
{

}

void KisBatchNodeUpdate::addUpdate(KisNodeSP node, const QRect &rc)
{
    push_back(std::make_pair(node, rc));
}

void KisBatchNodeUpdate::compress()
{
    *this = compressed();
}

KisBatchNodeUpdate KisBatchNodeUpdate::compressed() const
{
    if (size() < 2) {
        return *this;
    }

    QHash<const KisNode *, QRect> pending;
    pending.reserve(size());
    for (const auto &update : *this) {
        pending[update.first.data()] |= update.second;
    }

    // Visit the tree in layer order, accumulating each update into its
    // highest selected ancestor. nextSibling() searches the list on every
    // step, so use indexed children even for a flat stack.
    KisBatchNodeUpdate result;
    result.reserve(pending.size());
    const auto visit = [&](auto &&self, const KisNodeSP &node, QRect *ancestor) -> void {
        auto it = pending.find(node.data());
        if (it != pending.end()) {
            if (!ancestor) {
                result.addUpdate(node, it.value());
                ancestor = &result.back().second; // reserve above keeps this stable
            } else {
                *ancestor |= it.value();
            }
            pending.erase(it);
        }
        const quint32 count = node->childCount();
        for (quint32 i = 0; i < count && !pending.isEmpty(); ++i) {
            if (auto child = node->at(i)) {
                self(self, child, ancestor);
            }
        }
    };

    // Normally all nodes belong to one image. Keep detached subtrees too.
    for (const auto &update : *this) {
        if (pending.isEmpty())
            break;
        if (!pending.contains(update.first.data()))
            continue;
        KisNodeSP root = update.first;
        while (auto parent = root->parent()) {
            root = parent;
        }
        visit(visit, root, nullptr);
    }
    return result;
}

KisBatchNodeUpdate &KisBatchNodeUpdate::operator|=(const KisBatchNodeUpdate &rhs)
{
    if (this == &rhs)
        return *this;

    reserve(size() + rhs.size());

    std::copy(rhs.begin(), rhs.end(), std::back_inserter(*this));
    std::sort(begin(), end(), [](const std::pair<KisNodeSP, QRect> &lhs, const std::pair<KisNodeSP, QRect> &rhs) { return lhs.first.data() < rhs.first.data(); });

    if (size() <= 1)
        return *this;

    auto out = begin();
    for (auto it = std::next(out); it != end(); ++it) {
        if (out->first == it->first) {
            out->second |= it->second;
        } else {
            ++out;
            if (out != it)
                *out = std::move(*it);
        }
    }
    erase(std::next(out), end());

    return *this;
}

QDebug operator<<(QDebug dbg, const KisBatchNodeUpdate &update)
{
    dbg.nospace() << "KisBatchNodeUpdate (";

    for (auto it = update.begin(); it != update.end(); ++it) {
        dbg.nospace() << it->first << "->" << it->second;

        if (next(it) != update.end()) {
            dbg.nospace() << "; ";
        }
    }

    return dbg;
}
