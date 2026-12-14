/*
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef KIS_IMAGE_REFERENCE_TRACKER_H
#define KIS_IMAGE_REFERENCE_TRACKER_H

#include <QStringList>
#include <kritaimage_export.h>

class KisImage;

// Diagnostic only. Never take a strong reference while observing a holder.
class KRITAIMAGE_EXPORT KisImageReferenceTracker
{
public:
    static const bool enabled;
    static void acquire(const KisImage *image, const void *holder);
    static void release(const KisImage *image, const void *holder);
    static QStringList describe(const KisImage *image, const void *exclude);
};

#endif
