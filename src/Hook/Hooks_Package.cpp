#include "Hooks_Package.h"
#include "HookMacros.h"
#include "Hooks_SteamUI.h"
#include "dllmain.h"
#include "Utils/HookSupport/VehCommon.h"
#include <mutex>
#include <unordered_set>

namespace {
    RESOLVE_FUNC(CUtlMemoryGrow,               void*, CUtlVector<AppId_t>*, int);
    RESOLVE_FUNC(MarkLicenseAsChanged,         int64, void*, uint32, bool);
    RESOLVE_FUNC(ProcessPendingLicenseUpdates, bool,  void*);

    CAPTURE_THIS_FUNC(GetPackageInfo, PackageInfo*,g_pCPackageInfo,void* pThis, uint32 packageId, uint64 accessToken);
    
    std::recursive_mutex g_packageMutex;
    void* g_pCUser = nullptr;
    PackageInfo* g_pInjectedPackageInfo = nullptr;
    bool  g_licenseInitialized = false;
    bool  g_licenseRefreshPending = false;

    constexpr PackageId_t kInjectedPackageId = 0;
    constexpr uint64_t kInjectedPkgAccessToken = 10660652434190618804ull;

    bool MarkLicenseAsChangedAndProcessUpdates() {
        void* pCUser = nullptr;
        {
            std::lock_guard<std::recursive_mutex> lock(g_packageMutex);
            pCUser = g_pCUser;
        }
        if (!pCUser || !oMarkLicenseAsChanged || !oProcessPendingLicenseUpdates) {
            LOG_PACKAGE_WARN("MarkLicenseAsChangedAndProcessUpdates: dependencies not ready, skipping");
            return false;
        }
        oMarkLicenseAsChanged(pCUser, kInjectedPackageId, true);
        oProcessPendingLicenseUpdates(pCUser);
        LOG_PACKAGE_DEBUG("MarkLicenseAsChangedAndProcessUpdates: marked package {} as changed and processed updates", kInjectedPackageId);
        return true;
    }

    void TryProcessPendingLicenseRefresh() {
        {
            std::lock_guard<std::recursive_mutex> lock(g_packageMutex);
            if (!g_licenseRefreshPending)
                return;
        }
        if (MarkLicenseAsChangedAndProcessUpdates()) {
            std::lock_guard<std::recursive_mutex> lock(g_packageMutex);
            g_licenseRefreshPending = false;
        }
    }

    bool CUtlMemoryGrowWrap(CUtlVector<AppId_t>* pVec, int grow_size) {
        if (!oCUtlMemoryGrow) {
            LOG_PACKAGE_WARN("CUtlMemoryGrow: oCUtlMemoryGrow not ready, cannot grow");
            return false;
        }
        return oCUtlMemoryGrow(pVec, grow_size);
    }

    bool InitFakeLicenseOnceLocked(PackageInfo* pPkg) {
        // check package status before injecting
        if (pPkg->Status != EPackageStatus::Available) {
            LOG_PACKAGE_WARN("InitFakeLicenseOnce: package status is not Available ({}), skipping injection", static_cast<int>(pPkg->Status));
            return false;
        }

        // Inject all depots from config into the fake license, and clear any
        // pre-init pending delta queues since GetAllDepotIds() already reflects them.
        std::vector<AppId_t> appIds = LuaConfig::GetAllDepotIds();
        (void)LuaConfig::TakePendingRemovals();
        (void)LuaConfig::TakePendingAdditions();

        if (!appIds.empty()) {
            uint32 oldSize = pPkg->AppIdVec.m_Size;
            uint32 numToAdd = static_cast<uint32>(appIds.size());
            LOG_PACKAGE_INFO("InitFakeLicense(PackageId={}): adding {} apps, oldSize={}", kInjectedPackageId, numToAdd, oldSize);
            if (!CUtlMemoryGrowWrap(&pPkg->AppIdVec, numToAdd) || !pPkg->AppIdVec.m_Memory.m_pMemory) {
                LOG_PACKAGE_WARN("InitFakeLicense(PackageId={}): failed to grow AppId vector", kInjectedPackageId);
                return false;
            }
            for (uint32 i = 0; i < numToAdd; i++)
                pPkg->AppIdVec.m_Memory.m_pMemory[oldSize + i] = appIds[i];
        }

        g_licenseInitialized = true;
        g_licenseRefreshPending = true;
        return true;
    }

    bool TryInitFakeLicenseOnce() {
        bool initializedNow = false;
        {
            std::lock_guard<std::recursive_mutex> lock(g_packageMutex);
            if (g_licenseInitialized) {
                if (g_licenseRefreshPending) {
                    // Refresh outside/via helper
                } else {
                    return true;
                }
            } else if (CAPTURE_READY(GetPackageInfo)) {
                PackageInfo* pPkg = oGetPackageInfo(g_pCPackageInfo, kInjectedPackageId, kInjectedPkgAccessToken);
                if (!pPkg) {
                    LOG_PACKAGE_WARN("TryInitFakeLicenseOnce: GetPackageInfo returned null for injected package");
                    return false;
                }
                if (!g_pInjectedPackageInfo) g_pInjectedPackageInfo = pPkg;
                initializedNow = InitFakeLicenseOnceLocked(pPkg);
                if (!initializedNow) return false;
            } else {
                return false;
            }
        }
        TryProcessPendingLicenseRefresh();
        return true;
    }


    HOOK_FUNC(CheckAppOwnership, bool, void* pObj, AppId_t appId, AppOwnership* pOwn) {
        {
            std::lock_guard<std::recursive_mutex> lock(g_packageMutex);
            if (!g_pCUser && pObj) {
                g_pCUser = pObj;
                LOG_PACKAGE_DEBUG("CheckAppOwnership: captured CUser {}", g_pCUser);
            }
        }

        bool result = oCheckAppOwnership(pObj, appId, pOwn);
        TryInitFakeLicenseOnce();

        if (pOwn && LuaConfig::HasDepot(appId, false)) {
            const bool ownedReal = result && !pOwn->bBorrowed && !pOwn->bFamilyShared &&
                ((pOwn->bOwnsLicense && pOwn->PackageId != kInjectedPackageId) ||
                 pOwn->ExistInPackageNums > 1);
            if (ownedReal) {
                // Actually owned — record so HasDepot excludes it going forward
                LuaConfig::MarkOwned(appId);
                pOwn->ReleaseState = EAppReleaseState::Released;
            } else {
                pOwn->PackageId      = kInjectedPackageId;
                pOwn->ReleaseState   = EAppReleaseState::Released;
                pOwn->bOwnsLicense   = true; // Forces DLCs on family shared/unowned games in .lua
                // Setting this free flag to false will hide it from the library UI.
                pOwn->bFreeLicense   = false;
                pOwn->bBorrowed      = false;
                pOwn->bLicenseLocked = false;
                pOwn->bFamilyShared  = false;
                return true;
            }
        }
        return result;
    }
}

namespace Hooks_Package {
    void Install() {
        RESOLVE_C(CUtlMemoryGrow);
        RESOLVE_C(MarkLicenseAsChanged);
        RESOLVE_C(ProcessPendingLicenseUpdates);

        ARM_CAPTURE_C(GetPackageInfo);

        HOOK_BEGIN();
        INSTALL_HOOK_C(CheckAppOwnership);
        HOOK_END();
    }

    void Uninstall() {
        UNHOOK_BEGIN();
        UNINSTALL_HOOK_C(CheckAppOwnership);
        UNHOOK_END();
    }

    void NotifyLicenseChanged() {
        std::vector<AppId_t> removals;
        std::unordered_set<AppId_t> addedIds;
        uint32_t removedCount = 0;

        {
            std::lock_guard<std::recursive_mutex> lock(g_packageMutex);
            PackageInfo* pPkg = g_pInjectedPackageInfo;
            if (!pPkg || !g_licenseInitialized) {
                LOG_PACKAGE_WARN("NotifyLicenseChanged: injected PackageInfo not ready, deferring delta");
                return;
            }

            // ── Remove depots that were unloaded ──
            removals = LuaConfig::TakePendingRemovals();
            LOG_PACKAGE_DEBUG("NotifyLicenseChanged: processing {} removals", removals.size());
            for (AppId_t id : removals) {
                if (pPkg->AppIdVec.FindAndFastRemove(id)) {
                    ++removedCount;
                    LOG_PACKAGE_DEBUG("NotifyLicenseChanged: removed AppId {}", id);
                } else {
                    LOG_PACKAGE_WARN("NotifyLicenseChanged: AppId {} not found in package AppIdVec during removal", id);
                }
            }

            // ── Add depots that are newly loaded ──
            std::vector<AppId_t> additions = LuaConfig::TakePendingAdditions();
            LOG_PACKAGE_DEBUG("NotifyLicenseChanged: processing {} additions", additions.size());
            if (!additions.empty()) {
                uint32_t oldSize = pPkg->AppIdVec.m_Size;
                if (CUtlMemoryGrowWrap(&pPkg->AppIdVec, static_cast<int>(additions.size())) &&
                    pPkg->AppIdVec.m_Memory.m_pMemory) {
                    // An applied addition invalidates any UI removal that has not
                    // reached the UI thread yet.
                    for (AppId_t id : additions)
                        Hooks_SteamUI::CancelRemoval(id);

                    for (size_t i = 0; i < additions.size(); ++i) {
                        pPkg->AppIdVec.m_Memory.m_pMemory[oldSize + i] = additions[i];
                        addedIds.insert(additions[i]);
                        LOG_PACKAGE_DEBUG("NotifyLicenseChanged: inserted AppId {} at [{}]", additions[i], oldSize + i);
                    }
                } else {
                    LOG_PACKAGE_WARN("NotifyLicenseChanged: failed to grow AppId vector for additions");
                }
            }
        }

        if (addedIds.empty() && removedCount == 0) {
            LOG_PACKAGE_DEBUG("NotifyLicenseChanged: no changes");
            return;
        }

        // Mark package 0 as changed and trigger library refresh.
        if (!MarkLicenseAsChangedAndProcessUpdates()) {
            LOG_PACKAGE_WARN("NotifyLicenseChanged: failed to mark license as changed");
            return;
        }
        LOG_PACKAGE_INFO("NotifyLicenseChanged: {} added, {} removed", addedIds.size(), removedCount);

        // Queue UI removals for the main-thread RunFrame hook to drain.
        // Never touch MarkAppChange from this (FileWatcher) thread.
        size_t queuedRemovalCount = 0;
        for (AppId_t id : removals) {
            // ParseFile unloads the old file before parsing the replacement.
            // Do not queue that transient removal when the id was added again.
            if (!addedIds.contains(id)) {
                Hooks_SteamUI::QueueRemoval(id);
                ++queuedRemovalCount;
            }
        }
        LOG_PACKAGE_DEBUG("NotifyLicenseChanged: queued {} UI removals, skipped {} transient removals",
                          queuedRemovalCount, removals.size() - queuedRemovalCount);
    }
}
