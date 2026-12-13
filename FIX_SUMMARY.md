# FIX_SUMMARY.md — OpenSteamTool Audit & Fix Handover Report

## 1. Tổng quan số liệu

- **Repository:** `https://github.com/OpenSteam001/OpenSteamTool.git`
- **Branch sửa lỗi:** `fix/full-audit-and-issues` (tách từ `main`)
- **Commit SHA gốc:** `2a08b0bfdc96c9e3f75df20f3f37bc8d8c09ee3a`
- **HEAD SHA hiện tại:** `666101f7d9083b5d5bea478ccbf98ca64522cbf9`
- **Tổng số atomic commits đã tạo:** **34 commits**
- **Phạm vi kiểm toán nguồn:** **151/151** file mã nguồn/văn bản/cấu hình đã đọc 100% (`DONE`); **3/3** file PNG logo bỏ qua có lý do (`SKIP`) — xem [FILE_INVENTORY.md](file:///C:/Users/Elvonne/.gemini/antigravity/scratch/OpenSteamTool/FILE_INVENTORY.md) và [AUDIT_REPORT.md](file:///C:/Users/Elvonne/.gemini/antigravity/scratch/OpenSteamTool/AUDIT_REPORT.md).
- **Trạng thái file tài liệu kiểm toán:** `FILE_INVENTORY.md`, `ISSUES_SNAPSHOT.md`, `AUDIT_REPORT.md`, `FIX_SUMMARY.md` được giữ ở trạng thái **untracked** ngoài diff code theo đúng yêu cầu.

### Thống kê xử lý `BUG-001`..`BUG-033`

| Mức độ | Tổng phát hiện | Đã sửa & commit | Ghi nhận / Không sửa (ngoài phạm vi) |
|---|---:|---:|---:|
| `P0-Critical` | 6 (`BUG-001`..`BUG-006`) | 6 *(7 commits — `BUG-001` có 1 commit bổ sung `666101f`)* | 0 |
| `P1-High` | 11 (`BUG-007`..`BUG-017`) | 11 | 0 |
| `P2-Medium` | 11 (`BUG-018`..`BUG-028`) | 11 | 0 |
| `P3-Low` | 5 (`BUG-029`..`BUG-033`) | 4 (`BUG-029`..`BUG-032`) | 1 (`BUG-033`: trùng lặp `Stopwatch.h` & dead code — giữ nguyên tránh refactor lan man) |
| **Tổng nội bộ** | **33** | **32** | **1** |

### Thống kê đối chiếu 166 GitHub Issues (`ISSUES_SNAPSHOT.md`)

- **Fixed (đã vá trực tiếp nguyên nhân gốc trong code đợt này):** **12 issues** (`#41` các mục C++ còn tồn đọng trong `main`, `#46` phần `UserStats`/`StatsClient`, `#79`, `#120`, `#139`, `#150`, `#151` phần ownership/VEH race, `#152`, `#158`, `#161`, `#111` gián tiếp qua `BUG-005`/`BUG-007`, `#94` phần `StatsClient::ParseSteamId`).
- **Already Fixed / Implemented (đã đóng hoặc đã triển khai từ các commit trước trên `main`):** **49 issues** (như `#1`, `#3`, `#4`, `#6`, `#9`, `#12`, `#19`, `#21`, `#23`, `#24`, `#33`, `#34`, `#35`, `#39`, `#45`, `#56`, `#63`, `#67`, `#69`/`#89` phần trước, `#70`, `#76`, `#82`, `#83`, `#84`, `#90`, `#96`, `#102`, `#103`, `#104`, `#113`, `#114`, `#134`, `#155`, `#163`, v.v.).
- **Duplicate:** **12 issues** (`#17`, `#72`, `#73`, `#136`, `#209`, `#210`, `#213`, `#220`, `#226`, `#229`, `#238`, `#241`).
- **Won't Fix / External Dependency / Feature Request / Not a Bug / Insufficient Info:** **92 issues** (chủ yếu thiếu metadata TOML cho Steam build mới trên repo ngoài `OpenSteam001/steam-monitor`, dịch vụ ngoài `manifest.*`/`stats.*`, Valve khóa anonymous manifest request code `#195`/`#197`, feature Linux/macOS/UI, hoặc thiết kế Steam `#32`/`#85`/`#87`/`#101`/`#118`/`#127`/`#137`/`#237`/`#243`/`#244`).
- **Blocked (không thể vá an toàn trong phạm vi hiện tại):** **1 issue** (`#242` — xem mục 4 `BLOCKERS`).

---

## 2. Bảng ánh xạ thay đổi (Toàn bộ 34 Atomic Commits)

| ID (Issue/BUG) | Mức độ | Commit SHA | File sửa | Tóm tắt nguyên nhân gốc & bản vá | Cách đã kiểm chứng |
|---|---|---|---|---|---|
| `BUG-006` | `P0-Critical` | `8c5f223` | `src/cmake/Lua.cmake`, `src/cmake/Detours.cmake` | Gỡ `TLS_VERIFY OFF`, bổ sung `URL_HASH SHA256=57ccc32bbbd005cab75bcc52444052535af691789dba2b9016d5c50640d68b3d` cho Lua 5.5.0 và ghim `Detours` tại commit `8ec477064c39a260fb6d9916c3e602168e63c0a4`. | CMake fetch + build `lua_static` & `detours`. |
| `BUG-001` | `P0-Critical` | `5f67e10`, `666101f` | `src/dllmain.cpp`, `src/Utils/Config/ConfigFileWatcher.cpp`, `src/Utils/Config/LuaFileWatcher.cpp`, `src/OSTPlatform/include/Thread.h`, `src/OSTPlatform/Windows/Thread.cpp` | Kiểm tra `pvReserved != nullptr` trong `DLL_PROCESS_DETACH` tránh deadlock Loader Lock, đồng bộ `g_shuttingDown`/`g_hooksInstalled`, luôn `join()` trong `Stop()`, và dùng `StartDetachedPinned` + `FreeLibraryAndExitThread` chống unmap DLL khi `InitThread` đang chạy. | `test_bug001.exe` (mode 1 `FreeLibrary` & mode 2 process exit, 10x stress loop `LOOP_BAD=0`) + Debug/Release builds. |
| `BUG-002` | `P0-Critical` | `2ab30b2` | `src/Utils/Config/LuaConfig.h`, `src/Utils/Config/LuaConfig.cpp`, `src/Hook/Hooks_Manifest.cpp` | Thêm `std::recursive_mutex g_mutex` bảo vệ trạng thái `LuaConfig` & `lua_State*`; đổi `GetManifestOverrides()` trả về theo giá trị. | `test_bug002.exe` (`test_bug002_ok`, sửa crash `-1073741819` trước vá) + Debug/Release builds. |
| `BUG-009` | `P1-High` (`#41`, `#46`) | `621b1e9` | `src/Hook/Hooks_NetPacket.cpp` | Đưa kiểm tra `hasAppId && LuaConfig::HasDepot(appId)` lên trước `eresult = k_EResultOK`, bỏ `const_cast<uint8*>(pBody)` ghi đè in-place và bỏ `g_ResizedInPlace`. | `test_netpacket.exe all` (`failures=0`) + Debug/Release builds. |
| `BUG-012` | `P1-High` (`#41`) | `505118d` | `src/Hook/Hooks_NetPacket.cpp` | Kiểm tra `> kMaxBodySize` trước `SerializeToArray`, kiểm tra `pPacket == nullptr` ở `RecvPkt`/`TryInject`/`Drain`, bảo vệ `g_JobIdToAppId` bằng `g_JobIdMutex` kèm TTL 60s / tối đa 1024 entries. | `test_netpacket.exe all` (`failures=0`, sửa crash null trước vá) + Debug/Release builds. |
| `BUG-003` | `P0-Critical` (`#41`) | `f05a35e` | `src/Hook/Hooks_NetPacket.cpp` | Thay buffer/cờ toàn cục bằng `RecvPatch`/`SendPatch` cục bộ, thêm mutex cho packet pool & `Hooks_NetPacket_RichPresence` (callback ngoài lock), chuyển `g_localSteamId` sang `std::atomic`. | `test_netpacket.exe all` (`failures=0`, trước vá lỗi 215 lần race) + Debug/Release builds. |
| `BUG-004` | `P0-Critical` | `f5c4dfd` | `src/Hook/Hooks_Decryption.cpp` | Kiểm tra `KeyName`/`Key` null, tránh underflow `last - 1`, khớp chính xác hậu tố `\DecryptionKey`, thay `std::stoul` bằng `Numbers::ParseUInt32`. | `test_bug004.exe` (`failures=0`) + Debug/Release builds. |
| `BUG-005` | `P0-Critical` (`#4`, `#21`, `#111`) | `cc00e51` | `src/xinput1_4/xinput1_4.cpp`, `src/dwmapi/dwmapi.cpp` | Dùng `std::call_once` cho `LoadRealXInput()`; nạp `OpenSteamTool.dll` theo đường dẫn thư mục của proxy DLL (`GetModuleFileNameW`). | `test_bug005.exe` (`xinput_dwmapi_ok bad=0`) + Debug/Release builds. |
| `BUG-007` | `P1-High` (`#41`, `#152`) | `8ec5cef` | `src/OSTPlatform/include/Encoding.h`, `src/OSTPlatform/Encoding.cpp`, `src/dllmain.h`, `src/dllmain.cpp`, `src/Utils/Config/Config.cpp`, `src/Utils/Config/LuaConfig.cpp`, `src/Utils/Config/ConfigFileWatcher.cpp`, `src/Utils/SteamMetadata/RemoteToml.cpp`, `src/Utils/SteamMetadata/SteamDiagnostics.cpp`, `src/Utils/CloudRedirect/CloudRedirectHost.cpp`, `src/Utils/Logging/Log.cpp` | Xác định Steam root bằng `GetModuleDirectory(selfModule)`, bỏ mảng cố định `char[260]`, dùng `PathFromUtf8`/`PathToUtf8` nhất quán. | `test_bug007.exe` (`failures=0` với đường dẫn Unicode tiếng Việt + CJK) + Debug/Release builds. |
| `BUG-010` | `P1-High` (`#151`) | `c7abed4` | `src/OSTPlatform/Windows/Trap.cpp`, `src/Utils/HookSupport/VehCommon.h`, `src/Utils/HookSupport/VehCommon.cpp` | Bổ sung `SRWLOCK`, loại bỏ `spdlog` trong đường dẫn nóng VEH, theo dõi per-thread `pendingTarget` qua `TlsAlloc` để re-arm `int3` qua lệnh rẽ nhánh (`jmp`/ILT). | `test_bug010.exe` (`failures=0`) + Debug/Release builds. |
| `BUG-008` | `P1-High` (`#41`, `#52`, `#158`) | `9b19f69` | `src/Hook/Hooks_Misc.h`, `src/Hook/Hooks_Misc.cpp`, `src/Hook/Hooks_NetPacket.cpp` | Kiểm tra null `pGameID`, khớp chính xác token `-onlinefix`, bảo vệ `g_OnlineFixRealAppId` (`std::atomic`) & `g_GameNameCache` (`std::mutex`), bật `-onlinefix` cả trên game sở hữu (`#158`). | `test_bug008.exe` (`failures=0`) + Debug/Release builds. |
| `BUG-011` | `P1-High` (`#69`, `#79`, `#89`, `#150`, `#151`) | `9c6c59d` | `src/Hook/Hooks_Package.cpp` | Bổ sung `std::recursive_mutex g_packageMutex`, hoãn `TakePending*` tới khi khởi tạo xong, sửa điều kiện `ownedReal` cho game bản quyền 1 package (`#150`/`#151`), reset `bBorrowed`/`bFamilyShared` (`#79`). | `test_bug011.exe` (`failures=0`) + Debug/Release builds. |
| `BUG-013` | `P1-High` | `b041112` | `src/Utils/SteamMetadata/RemoteToml.cpp` | Kiểm tra `toml::parse` khác rỗng trên payload HTTP 200 trước khi chấp nhận và ghi cache atomic qua `.tmp` + `rename`. | `test_bug013.exe` (`failures=0`) + Debug/Release builds. |
| `BUG-014` | `P1-High` | `4c4b3cf` | `src/OSTPlatform/Windows/RemoteProcess.cpp` | Gọi `freeRemotePath.Dismiss()` khi `WaitForSingleObject` != `WAIT_OBJECT_0` tránh `VirtualFreeEx` gây UAF trong game. | Build `OSTPlatform` & `OpenSteamTool` (Debug/Release) + kiểm tra tĩnh call site. |
| `BUG-015` | `P1-High` | `b07afec` | `src/Hook/Hooks_IPC_ISteamUser.cpp` | Tính chính xác `neededPut = sizeof(IPCResponseHeaderLayout) + sizeof(bool) + sizeof(uint32) + ticketSize` cho `GetEncryptedAppTicketResp`. | `test_bug015.exe` (`failures=0`) + Debug/Release builds. |
| `BUG-016` | `P1-High` (`#14`) | `7e6e22a` | `src/Hook/Hooks_Manifest.cpp` | Tách helper `PatchDepotVector` áp dụng bản vá cho cả `pDepotInfo` lẫn `pSharedDepotInfo`. | `test_bug016.exe` (`failures=0`) + Debug/Release builds. |
| `BUG-017` | `P1-High` | `324db09` | `src/Utils/Config/LuaConfig.cpp` | Sửa `LuaHeadersToWstr` (kiểm tra kiểu an toàn), `lua_pushlstring` giữ byte NUL, xử lý BOM/lỗi cú pháp, validate hex nghiêm ngặt, theo dõi &Rebuild per-file khi `UnloadFile`, không phân biệt hoa thường `.lua`, reset `g_hasManifestCodeFuncEx`. | `test_bug017.exe` (`failures=0`) + Debug/Release builds. |
| `#120`, `#139` | `P1-High` | `16d7e3d` | `src/OSTPlatform/Windows/PE.cpp`, `src/Pipe/Features/DenuvoAuth/ProtectionScan.cpp` | Ưu tiên section có byte raw thực sự phủ RVA trong `Image::SectionContainingRva` (tránh `.edata` 512B che khuất section OEP `.dnuv`), và miễn ngưỡng `kMinPackedModuleBytes` (80 MB) cho `.exe` chính. | `test_issues_120_139.exe` (`failures=0` trên PE tổng hợp, sửa 2 lỗi trước vá) + Debug/Release builds. |
| `BUG-018` | `P2-Medium` (`#29`) | `f570c3a` | `src/Hook/Hooks_SteamUI.cpp` | Kiểm tra bitmask `(pApp->AppStateFlags & k_EAppStateUninstalled) != 0` trước khi xóa `OwnershipFlags`, ghi `g_removedAppIds` và gọi `MarkAppChange`. | Debug & Release builds (`Hooks_SteamUI.cpp` phụ thuộc ABI `SteamUI`). |
| `BUG-019` | `P2-Medium` (`#46`, `#94`) | `01d8046` | `src/Utils/SteamMetadata/StatsClient.cpp`, `src/Utils/SteamMetadata/ManifestClient.cpp` | Trim khoảng trắng/newline ASCII trước khi parse và dùng `OSTPlatform::Numbers::ParseUInt64` từ chối ký tự rác cuối chuỗi. | `test_bug019.exe` (`pre_fix_failures=3 new_failures=0`) + Debug/Release builds. |
| `BUG-020` | `P2-Medium` | `dfba478` | `src/Utils/Config/ConfigFileWatcher.cpp`, `src/Utils/Config/LuaFileWatcher.cpp`, `src/Utils/Config/LuaConfig.cpp` | Đặt `g_running = false` khi thoát sớm/kết thúc luồng, backoff 200ms + dừng sau 5 `WaitStatus::Failed` liên tiếp, hủy watch lỗi `IssueRead`, chuẩn hóa path `lexically_normal()` ở `CollectLuaFiles` và `ToFileChanges`. | `test_bug020.exe` (`failures=0`) + Debug/Release builds. |
| `BUG-021` | `P2-Medium` | `494ce0e` | `src/OSTPlatform/Windows/Http.cpp` | Sửa `ParseUrl` hỗ trợ `?`/`#` không có `/`, IPv6 `[::1]:port`, chuyển đổi UTF-8; giới hạn 2 MiB + đánh dấu `ok = false` khi đọc lỗi hoặc vượt dung lượng. | `test_bug021.exe` (`failures=0` qua local loopback TCP server) + Debug/Release builds. |
| `BUG-022` | `P2-Medium` | `4d42d48` | `src/OSTPlatform/Windows/DirectoryWatch.cpp` | Kiểm tra chặt biên `NextEntryOffset` & `FileNameLength` theo `bytesReturned` trong `Drain()`, giới hạn `WaitAny` tối đa `MAXIMUM_WAIT_OBJECTS` (64). | `test_bug022.exe` (`failures=0` với 66 watches) + Debug/Release builds. |
| `BUG-023` | `P2-Medium` | `b57ca00` | `src/OSTPlatform/Windows/Hash.cpp` | Thêm `FILE_SHARE_WRITE | FILE_SHARE_DELETE` khi mở file để băm SHA-256. | `test_bug023.exe` (`failures=0` khi file đang mở ghi) + Debug/Release builds. |
| `BUG-024` | `P2-Medium` | `87e4969` | `src/OSTPlatform/include/Memory.h`, `src/OSTPlatform/Windows/Memory.cpp`, `src/Utils/SteamMetadata/PatternLoader.cpp` | Thêm `GetReadableRegions` qua `VirtualQuery` (bỏ `PAGE_NOACCESS`/`PAGE_GUARD`); kiểm tra `entry.rva < image->size` trong `FindPattern`. | `test_bug024.exe` (`failures=0` với trang `PAGE_NOACCESS` ở giữa) + Debug/Release builds. |
| `BUG-025` | `P2-Medium` | `bf23d14` | `src/Utils/Config/Config.cpp` | Kiểm tra khoảng hợp lệ `[0, UINT32_MAX]` cho `timeout_*_ms` trước khi ép kiểu `uint32_t`. | `test_bug025.exe` (`failures=0`, sửa tràn `4294967295` trước vá) + Debug/Release builds. |
| `BUG-026` | `P2-Medium` | `7a36e65` | `src/OSTPlatform/include/DynamicLibrary.h`, `src/OSTPlatform/Windows/DynamicLibrary.cpp`, `src/Utils/CloudRedirect/CloudRedirectHost.cpp` | Thêm `DynamicLibrary::Unload` (`FreeLibrary`) và giải phóng `cloud_redirect.dll` nếu thiếu export hoặc `CR_InitCloudSave` lỗi. | `test_bug026.exe` (`failures=0` nạp/gỡ `lz32.dll`) + Debug/Release builds. |
| `BUG-027` | `P2-Medium` (`#11`, `#124`) | `25aa285` | `src/Utils/SteamMetadata/ManifestClient.cpp` | Copy con trỏ `Provider*` trong `g_mutex` rồi mở khóa trước khi chạy Lua hoặc `OSTPlatform::Http::Execute`. | Debug & Release builds (`OpenSteamTool.dll`). |
| `BUG-028` | `P2-Medium` | `28bf3a0` | `src/Pipe/PipeManager.cpp`, `src/Pipe/Features/DenuvoAuth/DenuvoAuth.cpp` | Đồng bộ hóa `g_processes`, `g_processAuth`, `g_pipeProcess` bằng mutex (chạy `ScanProtection` & `LuaConfig::IsOwned`/Registry ngoài lock) và giới hạn cache FIFO 256 tiến trình. | Debug & Release builds (`OpenSteamTool.dll`). |
| `BUG-029` (`#161`) | `P3-Low` | `b9b5b55` | `src/cmake/Protobuf.cmake` | Đặt `CMAKE_POLICY_VERSION_MINIMUM 3.10` và bỏ ghi `CMAKE_WARN_DEPRECATED`, xóa sạch cảnh báo `CMP0218` và `< 3.10` trên CMake 4.5.1. | Clean CMake configure (`CFG_EXIT=0`, 0 cảnh báo `CMP`/`Deprecation`) + Debug/Release builds. |
| `BUG-030` | `P3-Low` | `de828de` | `src/OSTPlatform/Windows/SteamCredentialStore.cpp` | Resize theo `bytes / sizeof(wchar_t)` thực tế và cắt các ký tự `L'\0'` ở cuối bằng vòng `while`. | Build `OSTPlatform` & `OpenSteamTool` (Debug/Release). |
| `BUG-031` | `P3-Low` | `87f0ddd` | `tools/extract_tickets/extract_tickets.cpp` | Chuyển registry/DLL sang Unicode `W`, gọi `client->ReleaseUser(pipe, user)` trước `BReleaseSteamPipe`, bỏ `WaitForExit()` khi truyền `argc >= 2`. | Build `extract_tickets` (Debug/Release) + chạy `extract_tickets.exe invalid_appid` (`CLI_EXIT=1`, thoát ngay không treo). |
| `BUG-032` | `P3-Low` | `0a5e0f7` | `src/Utils/Tickets/AppTicket.cpp` | Đọc `signatureOffset` & `steamID` qua `std::memcpy` và kiểm tra biên `sigOff < ticket.data.size()`. | `test_bug032.exe` (`failures=0`) + Debug/Release builds. |

---

## 3. Kết quả kiểm chứng lần chạy cuối (sau commit cuối `666101f`)

### Cấu hình & Build toàn repo (MSVC 19.44 / CMake 4.5.1 / Ninja Multi-Config)
1. **CMake Configure:**
   `cmake -S src -B build -G "Ninja Multi-Config" ...` → `CFG_EXIT=0` (`Configuring done (0.2s)`, **0 cảnh báo `CMP0218` hay deprecation**).
2. **Debug Full Build (309 targets chính + `extract_tickets`):**
   - `cmake --build build --config Debug` → `DBG_EXIT=0` (xuất `build\Debug\OpenSteamTool.dll`, `dwmapi.dll`, `xinput1_4.dll`, `OSTPlatform.lib`, `tools\Debug\ipc_codegen.exe`).
   - `cmake --build build --config Debug --target extract_tickets` → exit `0` (`build\tools\Debug\extract_tickets.exe`).
3. **Release Full Build (309 targets chính + `extract_tickets`):**
   - `cmake --build build --config Release` → `REL_EXIT=0` (xuất `build\Release\OpenSteamTool.dll`, `dwmapi.dll`, `xinput1_4.dll`, `OSTPlatform.lib`, `tools\Release\ipc_codegen.exe`).
   - `cmake --build build --config Release --target extract_tickets` → exit `0` (`build\tools\Release\extract_tickets.exe`).
4. **CLI `extract_tickets.exe` non-blocking check:**
   `.\build\tools\Debug\extract_tickets.exe invalid_appid` → in `Invalid AppID: invalid_appid`, trả về `CLI_EXIT=1` ngay lập tức (không chờ `Enter`).

### Bộ test hồi quy độc lập (tại `C:\Users\Elvonne\.gemini\antigravity\brain\295ea51f-583b-46ea-b76a-926f5b25ee3d\scratch\tests\`)

| Bài test | Phạm vi kiểm chứng | Kết quả chạy cuối |
|---|---|---|
| `test_bug001.exe <dll> 1 & 2` | `DllMain` `FreeLibrary` ngay lập tức (mode 1) + process terminate `pvReserved != nullptr` (mode 2) + 10x stress loop | `exit=0/0` (`mode1_ok / mode2_exiting`, `LOOP_BAD=0`) |
| `test_bug002.exe` | Đa luồng `LuaConfig::ParseFile`/`UnloadFile` + `HasDepot`/`GetManifestOverrides`/`GetDecryptionKey` | `exit=0` (`test_bug002_ok`) |
| `test_netpacket.exe all` | `BUG-003` + `BUG-009` + `BUG-012` (race `Recv`/`Send`, `UserStats` gate, bỏ `const_cast`, `kMaxBodySize`, null `pPacket`, `JobId` prune) | `exit=0` (`failures=0`) |
| `test_bug004.exe` | `Hooks_Decryption`: null `KeyName`, `"\DecryptionKey"` (`last==0`), key không hợp lệ, suffix sai | `exit=0` (`failures=0`) |
| `test_bug005.exe <xinput> <dwmapi>` | Gọi đồng thời `XInputGetState` & ordinal 100 từ 8 luồng trên `xinput1_4.dll` + nạp `dwmapi.dll` | `exit=0` (`xinput_dwmapi_ok bad=0`) |
| `test_bug007.exe` | Đường dẫn Unicode tiếng Việt + CJK qua `PathFromUtf8`/`PathToUtf8` + thư mục dài > 260 ký tự | `exit=0` (`failures=0`) |
| `test_bug008.exe` | `Hooks_Misc` (`-onlinefix`): null `pGameID`, token biên chính xác, atomic `g_OnlineFixRealAppId`, owned apps (`#158`) | `exit=0` (`failures=0`) |
| `test_bug010.exe` | `VehCommon` & `Trap`: persistent `int3` qua lệnh rẽ nhánh ILT (100/100 hits) + one-shot đa luồng (1/200 hit) | `exit=0` (`failures=0`) |
| `test_bug011.exe` | `Hooks_Package`: 1-package owned (`#150`/`#151`), reset `bBorrowed`/`bFamilyShared` (`#79`), đồng bộ mutex | `exit=0` (`failures=0`) |
| `test_bug013.exe` | `RemoteToml`: từ chối HTML/TOML rỗng HTTP 200 (không ghi đè cache tốt), ghi atomic qua `.tmp` | `exit=0` (`failures=0`) |
| `test_bug015.exe` | `GetEncryptedAppTicketResp`: tính `neededPut` chính xác khi `Capacity() > m_Put` | `exit=0` (`failures=0`) |
| `test_bug016.exe` | `Hooks_Manifest`: patch cả `pDepotInfo` và `pSharedDepotInfo` | `exit=0` (`failures=0`) |
| `test_bug017.exe` | `LuaConfig`: header table mixed type, binary `\0`, UTF-8 BOM, multi-file shared depot unload, `.LUA` hoa thường | `exit=0` (`failures=0`) |
| `test_issues_120_139.exe` | `PE::Image`: PE tổng hợp có `.edata` 512B che `.dnuv` OEP (`SectionContainingRva` & `RvaToOffset`) | `exit=0` (`failures=0`) |
| `test_bug019.exe` | `StatsClient`/`ManifestClient`: trim whitespace/newline, từ chối `"123abc"` | `exit=0` (`pre_fix_failures=3 new_failures=0`) |
| `test_bug020.exe` | `ConfigFileWatcher`/`LuaFileWatcher`: reset `g_running`, watch hỏng/dừng sạch, chuẩn hóa `/` vs `\\` | `exit=0` (`test_bug020: failures=0`) |
| `test_bug021.exe` | `OSTPlatform::Http::Execute` qua loopback Winsock: URL `?a=1`, payload 300 KiB đủ byte, > 2 MiB trả `ok=false` | `exit=0` (`test_bug021: failures=0`) |
| `test_bug022.exe` | `OSTPlatform::DirectoryWatch::WaitAny` với 66 watch (> `MAXIMUM_WAIT_OBJECTS=64`) | `exit=0` (`test_bug022: failures=0`) |
| `test_bug023.exe` | `Sha256OfFile` đọc thành công khi file đang bị process khác mở ghi chia sẻ | `exit=0` (`test_bug023: failures=0`) |
| `test_bug024.exe` | `GetReadableRegions`: bỏ qua trang `PAGE_NOACCESS`, đọc được pattern sau lỗ hổng bộ nhớ | `exit=0` (`test_bug024: failures=0`) |
| `test_bug025.exe` | `Config::Load`: không tràn `uint32_t` khi `timeout_*_ms` âm hoặc `> UINT32_MAX` | `exit=0` (`test_bug025: failures=0`) |
| `test_bug026.exe` | `OSTPlatform::DynamicLibrary`: `Load` -> `GetLoaded` -> `Unload` giải phóng `lz32.dll` | `exit=0` (`test_bug026: failures=0`) |
| `test_bug032.exe` | `AppTicket`: từ chối `signatureOffset >= size`, đọc `steamID` bằng `std::memcpy` | `exit=0` (`test_bug032: failures=0`) |

- **`git status --short`:** Sạch hoàn toàn về artifact build (chỉ có 4 file báo cáo kiểm toán untracked và 9 file CRLF/LF có sẵn từ lúc clone chưa chạm tới).
- **Ghi chú công cụ phân tích tĩnh:** Đã quét diff toàn bộ `src/` (không có `printf`/`cout`/`OutputDebugString`/`Sleep`/mã debug sót lại); repo không có linter/clang-tidy config chính thức.

---

## 4. `BLOCKERS`

- **Issue `#242` (`P1-High`) — Game chạy `-onlinefix` lưu Steam Cloud vào `userdata\<uid>\480\remote\` thay vì `<realAppId>`:**
  - **Bằng chứng xác minh:** Kiểm tra [IPCMessages.steamd](file:///C:/Users/Elvonne/.gemini/antigravity/scratch/OpenSteamTool/src/Steam/IPCMessages.steamd#L1-L148), [Hooks_IPC.cpp](file:///C:/Users/Elvonne/.gemini/antigravity/scratch/OpenSteamTool/src/Hook/Hooks_IPC.cpp#L66-L130) và [IPCLoader.cpp](file:///C:/Users/Elvonne/.gemini/antigravity/scratch/OpenSteamTool/src/Utils/SteamMetadata/IPCLoader.cpp#L37-L137) cho thấy header `IPCInterfaceCall` chỉ gồm `{interfaceID, hSteamUser, funcHash}` (không chứa `appId` ở lớp envelope), và **không có** định nghĩa method hash hay bố cục tham số/buffer của `IClientRemoteStorage` trong `IPCMessages.steamd` lẫn metadata `steam-monitor`.
  - **Lý do dừng:** Tự suy đoán offset byte của các hàm `IClientRemoteStorage` không có spec chính thức sẽ vi phạm ABI IPC của `steamclient64.dll` và có thể làm hỏng dữ liệu Cloud Save của người dùng. Cần giữ nguyên bản thiết kế ở tầng metadata `OpenSteam001/steam-monitor` + `IPCMessages.steamd` trước khi viết handler IPC tương ứng.

---

## 5. `RESIDUAL_RISKS` & Hướng dẫn test thủ công

### Các giới hạn chưa thể kiểm thử tự động trong sandbox
1. **Không có `steam.exe`, `steamclient64.dll`, `steamui.dll`, tài khoản Steam thật và server Steam CM:** Toàn bộ hành vi runtime bên trong tiến trình Steam (bố cục struct nội bộ `Structs.h`, `Hooks_Package`, `Hooks_NetPacket`, `Hooks_Decryption`, `Hooks_Manifest`, `Hooks_IPC*`, `Hooks_SteamUI`, `DenuvoAuth`, `CloudRedirectHost`) mới được kiểm chứng ở mức biên dịch Debug/Release và test đơn vị/harness; **chưa được kiểm thử trực tiếp khi tiêm vào `steam.exe`**.
2. **Issue phụ thuộc thiết kế hoặc Steam build mới ngoài repo:**
   - `#32` (cửa sổ `DenuvoAuth` 2-handshake cho tài khoản chia sẻ — có khả năng phá hành vi Denuvo hiện hành nếu đổi mặc định), `#137` (Offline Mode), `#195`/`#197` (Valve chặn anonymous `GetManifestRequestCode`), `#237`/`#243` (thay đổi ABI `CNetPacket`/`BuildSpawnEnvBlock` 6 tham số trên Steam build 1794424036+/1794536281+), và hàng loạt issue `Missing Signatures`/`IPC spec missing` phụ thuộc `OpenSteam001/steam-monitor`.
3. **Các bài test `test_bug014`, `test_bug018`, `test_bug027`, `test_bug028`, `test_bug030`:** Đã kiểm chứng qua build sạch và suy vết tĩnh đối chứng, chưa viết binary harness riêng cho phần injection process/timeout Win32 thực (`RemoteProcess`), UI thread (`CSteamUIAppControllerRunFrame`), hoặc registry HKCU thật (`SteamCredentialStore`).

### Checklist test thủ công đề xuất trên máy có Steam thật
1. **Khởi động & đường dẫn CWD/Unicode (`BUG-001`, `BUG-005`, `BUG-007`):**
   - Sao chép `build\Release\OpenSteamTool.dll` + `xinput1_4.dll` (hoặc `dwmapi.dll`) vào thư mục cài Steam chứa ký tự Unicode (ví dụ `E:\Game\Tiếng Việt\Steam\`), mở Steam bằng `steam://launch/<appid>` hoặc shortcut có "Start in" khác thư mục Steam → xác nhận `opensteamtool/main.log` (bản Debug) khởi tạo bình thường, tay cầm XInput hoạt động không lỗi, thoát Steam sạch sẽ không treo/crash.
2. **Hot-reload `.lua` & Family Sharing & 1-Package Owned (`BUG-002`, `BUG-011`, `BUG-017`, `BUG-018`, `BUG-020`, `#79`, `#150`, `#151`):**
   - Dùng `paths = ["D:/my-lua/"]` (dấu `/`) trong `opensteamtool.toml`; thêm/xóa `.lua` có UTF-8 BOM hoặc hai file dùng chung `DepotId` trong khi Steam đang mở → xác nhận game cài đặt không bị xóa nhầm `OwnershipFlags`, game chưa cài tự biến mất khỏi Library UI, và game Denuvo **bản quyền** có 1 package vẫn khởi chạy bình thường.
3. **Denuvo OEP & kích thước `.exe < 80 MB` (`#120`, `#139`, `BUG-028`):**
   - Khởi chạy một game Denuvo có `.exe < 80 MB` (như Sniper Elite 4) hoặc có section `.edata` chồng dải RVA lên OEP → kiểm tra `pipe.log` (bản Debug) xác nhận `DenuvoAuth` không bỏ qua `.exe` và phát hiện đúng `OepPattern`.
4. **`-onlinefix` (`BUG-008`, `#158`) & Shared Depot (`BUG-016`):**
   - Bật `-onlinefix` cho cả game sở hữu thật lẫn game cấu hình qua `.lua`; kiểm tra một game có `sharedinstall` dùng `setManifestid` → xác nhận áp dụng đúng manifest ID và onlinefix nhận đúng AppID `480`.
5. **CLI `extract_tickets.exe <AppID>` (`BUG-031`):**
   - Chạy `extract_tickets.exe 480` từ CMD khi Steam đã đăng nhập → xác nhận xuất `480\tickets.txt` và tự thoát ngay không dừng chờ Enter.

---

## 6. Gợi ý cải tiến dài hạn (không trộn vào đợt sửa lỗi này)

1. **Tích hợp CTest/Unit Tests vào `src/CMakeLists.txt` & `.github/workflows/ci.yml`:** Đưa các hàm logic thuần (`ParseUrl`, `SectionContainingRva`, `TrimAsciiWhitespace`, `LuaConfig` state, `AppTicket` parser) thành thư viện header/core tách rời Hook để chạy tự động trên mỗi PR.
2. **Giảm độ trễ khởi động & tải DLC lớn (`#11`, `#124`, `#160`):** Song song hóa 3 lần `RemoteToml::Fetch` lúc khởi động (`dllmain.cpp`), ưu tiên cache hợp lệ cục bộ hoặc background refresh, và tách `Hooks_NetPacket_Manifest::HandleRecv` khỏi việc `wait_for(12s)` trực tiếp trên luồng `RecvPkt`.
3. **Dọn dẹp dead code & trùng lặp (`BUG-033`):** Loại bỏ `Hooks_CallBack`, `Hooks_KeyValues` không dùng và hợp nhất `src/Utils/Support/Stopwatch.h` với `src/OSTPlatform/include/Stopwatch.h`.
4. **Phối hợp với `OpenSteam001/steam-monitor` cho `#242` & `#243`:** Bổ sung hash các phương thức `IClientRemoteStorage` (đọc/ghi AppID) vào `steam-monitor` + `IPCMessages.steamd` để vá triệt để `-onlinefix` Cloud Save (`#242`), và cập nhật cấu trúc `CNetPacket`/`BuildSpawnEnvBlock` cho Steam build mới (`#237`, `#243`).
