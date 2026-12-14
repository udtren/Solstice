/*
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#include "KisImageReferenceTracker.h"

#include <QHash>
#include <QMutex>
#include <QThread>
#include <array>
#include <config-debug.h>

#ifdef Q_OS_WIN
#include <qt_windows.h>
#elif HAVE_BACKTRACE
#include <cstdlib>
#include <execinfo.h>
#endif

namespace
{
constexpr int maxOwners = 256;
constexpr int maxReported = 12;

struct Acquisition {
    std::array<void *, 16> frames{};
    int count = 0;
    quintptr thread = 0;
};

struct Registry {
    QMutex mutex;
    QHash<const KisImage *, QHash<const void *, Acquisition>> images;
};

Q_GLOBAL_STATIC(Registry, registry)

QString describeFrames(const Acquisition &trace)
{
    QStringList frames;
#ifdef Q_OS_WIN
    for (int i = 0; i < trace.count; ++i) {
        // Use the instruction before the return address. Keep module-relative
        // offsets so the matching build can be symbolized offline under ASLR.
        const auto pc = reinterpret_cast<quintptr>(trace.frames[i]) - 1;
        HMODULE module = nullptr;
        if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(pc), &module)) {
            wchar_t path[1024];
            const DWORD length = GetModuleFileNameW(module, path, 1024);
            const auto offset = pc - reinterpret_cast<quintptr>(module);
            FreeLibrary(module);
            if (length && length < 1024) {
                frames << QString::fromWCharArray(path, length).section(QLatin1Char('\\'), -1)
                        + QStringLiteral("+0x%1").arg(offset, 0, 16);
            }
        }
    }
#elif HAVE_BACKTRACE
    if (char **names = backtrace_symbols(trace.frames.data(), trace.count)) {
        for (int i = 0; i < trace.count; ++i) {
            frames << QString::fromLocal8Bit(names[i]).section(QLatin1Char('/'), -1);
        }
        std::free(names);
    }
#else
    Q_UNUSED(trace);
#endif
    return frames.isEmpty() ? QStringLiteral("unavailable") : frames.join(QStringLiteral(" <- "));
}
} // namespace

const bool KisImageReferenceTracker::enabled = qEnvironmentVariableIntValue("SOLSTICE_TRACE_IMAGE_REFS") == 1;

void KisImageReferenceTracker::acquire(const KisImage *image, const void *holder)
{
    Registry *table = registry();
    if (!table)
        return;
    Acquisition record;
    record.thread = reinterpret_cast<quintptr>(QThread::currentThreadId());
#ifdef Q_OS_WIN
    record.count = CaptureStackBackTrace(1, record.frames.size(), record.frames.data(), nullptr);
#elif HAVE_BACKTRACE
    record.count = backtrace(record.frames.data(), record.frames.size());
#endif
    QMutexLocker lock(&table->mutex);
    auto &owners = table->images[image];
    if (owners.size() < maxOwners) {
        owners.insert(holder, record);
    }
}

void KisImageReferenceTracker::release(const KisImage *image, const void *holder)
{
    Registry *table = registry();
    if (!table)
        return;
    QMutexLocker lock(&table->mutex);
    auto it = table->images.find(image);
    if (it != table->images.end()) {
        it->remove(holder);
        if (it->isEmpty())
            table->images.erase(it);
    }
}

QStringList KisImageReferenceTracker::describe(const KisImage *image, const void *exclude)
{
    Registry *table = registry();
    if (!table)
        return {};
    QHash<const void *, Acquisition> snapshot;
    {
        QMutexLocker lock(&table->mutex);
        snapshot = table->images.value(image);
    }
    snapshot.remove(exclude);
    QStringList result;
    for (auto it = snapshot.cbegin(); it != snapshot.cend() && result.size() < maxReported; ++it) {
        result << QStringLiteral("holder=0x%1 thread=0x%2 stack=%3")
                      .arg(reinterpret_cast<quintptr>(it.key()), 0, 16)
                      .arg(it->thread, 0, 16)
                      .arg(describeFrames(it.value()));
    }
    if (snapshot.size() > maxReported) {
        result << QStringLiteral("omitted=%1").arg(snapshot.size() - maxReported);
    }
    return result;
}
