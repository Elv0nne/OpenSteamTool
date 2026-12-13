#include "Hooks_Decryption.h"
#include "HookMacros.h"
#include "OSTPlatform/include/Numbers.h"
#include "dllmain.h"
#include <string>
#include <string_view>

namespace {

    void* g_pConfigStoreLocal = nullptr;

    HOOK_FUNC(ConfigStoreGetBinary, int32, void* pObject, EConfigStore eConfigStore, const char* KeyName, char* Key, uint32 KeySize) {
        if (eConfigStore == k_EConfigStoreUserLocal && pObject && !g_pConfigStoreLocal) {
            g_pConfigStoreLocal = pObject;
            LOG_DECRYPTIONKEY_DEBUG("ConfigStoreGetBinary: captured local ConfigStore at {}", g_pConfigStoreLocal);

        }
        if (KeyName) {
            std::string_view name(KeyName);
            LOG_DECRYPTIONKEY_DEBUG("ConfigStore::GetBinary called for pObject={}, eConfigStore={}, KeyName='{}'", 
                                        pObject, static_cast<uint32>(eConfigStore), name);
            // Expected shape: "...\<DepotId>\DecryptionKey"
            constexpr std::string_view kSuffix = "\\DecryptionKey";
            if (name.size() > kSuffix.size() && name.ends_with(kSuffix)) {
                const size_t last = name.size() - kSuffix.size();
                if (size_t start = name.find_last_of("\\", last - 1); start != std::string_view::npos) {
                    if (auto depotId = OSTPlatform::Numbers::ParseUInt32(name.substr(start + 1, last - start - 1))) {
                        if (const auto& key = LuaConfig::GetDecryptionKey(*depotId); !key.empty()) {
                            if (Key && KeySize >= key.size()) {
                                LOG_DECRYPTIONKEY_INFO("Providing decryption key for depot {}: {}", *depotId,
                                                       spdlog::to_hex(key.data(), key.data() + key.size()));
                                memcpy(Key, key.data(), key.size());
                                return static_cast<int32>(key.size());
                            }
                            LOG_DECRYPTIONKEY_WARN("Decryption key for depot {} cannot fit in buffer (key={}, buf={}, Key={})",
                                                    *depotId, key.size(), KeySize, static_cast<const void*>(Key));
                        }
                    }
                }
            }
        }
        return oConfigStoreGetBinary(pObject, eConfigStore, KeyName, Key, KeySize);
    }

    std::vector<uint8_t> ReadConfigStoreLocalBinary(const std::string& keyName) {
        if (!g_pConfigStoreLocal || !oConfigStoreGetBinary) {
            LOG_DECRYPTIONKEY_WARN("GetConfigStoreLocalBinary: ConfigStoreGetBinary not ready, cannot get binary value");
            return {};
        }

        std::vector<uint8_t> value(1024);
        int32 result = oConfigStoreGetBinary(g_pConfigStoreLocal, k_EConfigStoreUserLocal,
                                             keyName.c_str(),
                                             reinterpret_cast<char*>(value.data()),
                                             static_cast<uint32>(value.size()));
        if (result <= 0) {
            LOG_DECRYPTIONKEY_DEBUG("GetConfigStoreLocalBinary: failed to read KeyName='{}'", keyName);
            return {};
        }

        value.resize(result);
        LOG_DECRYPTIONKEY_DEBUG("GetConfigStoreLocalBinary: got value for KeyName='{}' ({} bytes)",
                                keyName, value.size());
        return value;
    }
}

namespace Hooks_Decryption {
    void Install() {
        HOOK_BEGIN();
        INSTALL_HOOK_C(ConfigStoreGetBinary);
        HOOK_END();
    }

    void Uninstall() {
        UNHOOK_BEGIN();
        UNINSTALL_HOOK_C(ConfigStoreGetBinary);
        UNHOOK_END();
    }

    std::vector<uint8_t> GetCacheAppOwnershipTicket(AppId_t appId) {
        std::vector<uint8_t> ticket = ReadConfigStoreLocalBinary(std::format("apptickets\\{}", appId));
        if (ticket.empty()) {
            LOG_DECRYPTIONKEY_DEBUG("no cached ticket for AppId {}", appId);
            return ticket;
        }
        LOG_DECRYPTIONKEY_DEBUG("got cached ticket for AppId {} ({} bytes)", appId, ticket.size());
        return ticket;
    }
}
