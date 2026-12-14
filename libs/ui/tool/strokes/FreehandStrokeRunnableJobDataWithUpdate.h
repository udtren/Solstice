/*
 *  SPDX-FileCopyrightText: 2017 Dmitry Kazakov <dimula73@gmail.com>
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef FREEHANDSTROKERUNNABLEJOBDATAWITHUPDATE_H
#define FREEHANDSTROKERUNNABLEJOBDATAWITHUPDATE_H

#include "KisRunnableStrokeJobData.h"


class FreehandStrokeRunnableJobDataWithUpdate : public KisRunnableStrokeJobData
{
public:
    /// Update period hint for a ready batch. Allow same-millisecond
    /// coalescing only while more freehand input is already queued.
    static constexpr int CoalesceQueuedInput = -2;

    FreehandStrokeRunnableJobDataWithUpdate(QRunnable *runnable, KisStrokeJobData::Sequentiality sequentiality = KisStrokeJobData::SEQUENTIAL,
                                            KisStrokeJobData::Exclusivity exclusivity = KisStrokeJobData::NORMAL)
        : KisRunnableStrokeJobData(runnable, sequentiality, exclusivity)
    {
    }

    FreehandStrokeRunnableJobDataWithUpdate(std::function<void()> func, KisStrokeJobData::Sequentiality sequentiality = KisStrokeJobData::SEQUENTIAL,
                                            KisStrokeJobData::Exclusivity exclusivity = KisStrokeJobData::NORMAL)
        : KisRunnableStrokeJobData(func, sequentiality, exclusivity)
    {
    }
};

#endif // FREEHANDSTROKERUNNABLEJOBDATAWITHUPDATE_H
