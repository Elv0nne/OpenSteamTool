#include "VehCommon.h"

#include "OSTPlatform/include/Memory.h"

#include <windows.h>

namespace {
    struct ManagedSite {
        VehCommon::Int3Site site;
        bool active = true;
    };

    SRWLOCK g_sitesLock = SRWLOCK_INIT;
    std::vector<ManagedSite> g_sites;
    OSTPlatform::Trap::HandlerHandle g_vehHandle = nullptr;
    DWORD g_tlsRearmSlot = TLS_OUT_OF_INDEXES;
}

namespace VehCommon {

static bool VehHandler(OSTPlatform::Trap::ExceptionKind kind, OSTPlatform::Trap::Context& ctx) {
    if (kind == OSTPlatform::Trap::ExceptionKind::Breakpoint && OnBreakpoint(ctx)) return true;
    if (kind == OSTPlatform::Trap::ExceptionKind::SingleStep && OnSingleStep(ctx)) return true;
    return false;
}

static void EnsureHandlerInstalledLocked() {
    if (g_tlsRearmSlot == TLS_OUT_OF_INDEXES) {
        g_tlsRearmSlot = TlsAlloc();
    }
    if (!g_vehHandle)
        g_vehHandle = OSTPlatform::Trap::AddVectoredHandler(VehHandler);
}

static void ArmInt3(void* target) {
    OSTPlatform::Memory::WriteExecutableByte(target, 0xCC);
}

static void RestoreByte(void* target, uint8_t original) {
    OSTPlatform::Memory::WriteExecutableByte(target, original);
}

void Arm(Int3Site site) {
    if (!site.target) return;
    AcquireSRWLockExclusive(&g_sitesLock);
    EnsureHandlerInstalledLocked();
    g_sites.push_back(ManagedSite{site, true});
    ArmInt3(site.target);
    ReleaseSRWLockExclusive(&g_sitesLock);
}

bool HasSites() {
    AcquireSRWLockShared(&g_sitesLock);
    bool any = false;
    for (const auto& entry : g_sites) {
        if (entry.active) {
            any = true;
            break;
        }
    }
    ReleaseSRWLockShared(&g_sitesLock);
    return any;
}

bool OnBreakpoint(OSTPlatform::Trap::Context& ctx) {
    Int3Site matchedSite{};
    bool found = false;

    AcquireSRWLockExclusive(&g_sitesLock);
    for (auto& entry : g_sites) {
        if (!entry.active || !entry.site.target || !IsAt(ctx.InstructionPointer(), entry.site.target)) {
            continue;
        }

        // Restore the original byte so the CPU can execute the real
        // first instruction when we resume.
        RestoreByte(entry.site.target, entry.site.originalByte);
        matchedSite = entry.site;
        found = true;

        if (!entry.site.persistent) {
            // One-shot site: deactivate atomically under lock so racing
            // threads never run onHit twice.
            entry.active = false;
        } else {
            // Track the target per thread in TLS so OnSingleStep still
            // re-arms even if the first instruction is a jmp/call/ret.
            if (g_tlsRearmSlot != TLS_OUT_OF_INDEXES) {
                TlsSetValue(g_tlsRearmSlot, entry.site.target);
            }
            ctx.EnableSingleStep();
        }
        break;
    }
    ReleaseSRWLockExclusive(&g_sitesLock);

    if (!found) return false;

    if (matchedSite.onHit) {
        matchedSite.onHit(ctx, matchedSite);
    }
    return true;
}

bool OnSingleStep(OSTPlatform::Trap::Context& ctx) {
    void* pendingTarget = (g_tlsRearmSlot != TLS_OUT_OF_INDEXES) ? TlsGetValue(g_tlsRearmSlot) : nullptr;
    if (pendingTarget) {
        TlsSetValue(g_tlsRearmSlot, nullptr);
        AcquireSRWLockExclusive(&g_sitesLock);
        for (const auto& entry : g_sites) {
            if (entry.active && entry.site.persistent && entry.site.target == pendingTarget) {
                ArmInt3(entry.site.target);
                ReleaseSRWLockExclusive(&g_sitesLock);
                return true;
            }
        }
        ReleaseSRWLockExclusive(&g_sitesLock);
        return true;
    }

    // Fallback when TLS slot is unavailable
    AcquireSRWLockExclusive(&g_sitesLock);
    for (const auto& entry : g_sites) {
        if (!entry.active || !entry.site.persistent || !entry.site.target) continue;
        if (!IsPostInt3Step(ctx.InstructionPointer(), entry.site.target)) continue;
        ArmInt3(entry.site.target);
        ReleaseSRWLockExclusive(&g_sitesLock);
        return true;
    }
    ReleaseSRWLockExclusive(&g_sitesLock);
    return false;
}

void DisarmAll() {
    AcquireSRWLockExclusive(&g_sitesLock);
    for (const auto& entry : g_sites) {
        if (entry.site.target && *entry.site.target == 0xCC) {
            RestoreByte(entry.site.target, entry.site.originalByte);
        }
    }
    g_sites.clear();
    ReleaseSRWLockExclusive(&g_sitesLock);
}

void RemoveHandler() {
    AcquireSRWLockExclusive(&g_sitesLock);
    auto handle = g_vehHandle;
    g_vehHandle = nullptr;
    DWORD slot = g_tlsRearmSlot;
    g_tlsRearmSlot = TLS_OUT_OF_INDEXES;
    ReleaseSRWLockExclusive(&g_sitesLock);

    if (handle) {
        OSTPlatform::Trap::RemoveVectoredHandler(handle);
    }
    if (slot != TLS_OUT_OF_INDEXES) {
        TlsFree(slot);
    }
}

} // namespace VehCommon
