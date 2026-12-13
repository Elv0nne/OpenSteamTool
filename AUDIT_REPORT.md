# AUDIT_REPORT.md — OpenSteamTool Full Code & Issues Audit

- **Repository:** `https://github.com/OpenSteam001/OpenSteamTool.git`
- **Branch kiểm toán:** `fix/full-audit-and-issues`
- **Base Commit SHA:** `2a08b0bfdc96c9e3f75df20f3f37bc8d8c09ee3a`
- **Môi trường kiểm toán:** Windows 10/11 (PowerShell 5.1). Công cụ phát hiện trên máy: `git`, `python`, `cmake`, `g++`, `clang++`, `ninja`, `clang-format` (MSYS2 UCRT64). **Không có MSVC (`cl.exe` / `msbuild` / `vswhere`) trong `PATH`** — đây là một ràng buộc môi trường sẽ được ghi nhận ở phần kế hoạch build/kiểm chứng.
- **Phạm vi đọc mã nguồn:** 151/151 file văn bản/mã nguồn/cấu hình đã đọc 100% (`DONE`), 3/3 file nhị phân PNG logo bỏ qua có lý do (`SKIP`) — chi tiết trong `FILE_INVENTORY.md`.
- **Snapshot Issues:** 166 GitHub Issues (78 `open`, 88 `closed`; loại trừ 57 PR) kèm 804 comments đã lưu trong `ISSUES_SNAPSHOT.md`.

---

## 1. Tổng quan kiến trúc & Luồng hoạt động

OpenSteamTool là bộ ba DLL Win64 tiêm vào tiến trình `steam.exe` (x64) thông qua DLL hijacking (`dwmapi.dll` hoặc `xinput1_4.dll` nạp `OpenSteamTool.dll`), kết hợp các module hook hàm nội bộ `steamclient64.dll` và `steamui.dll` (bằng Microsoft Detours + soft-breakpoint `int3` qua Vectored Exception Handler), cùng bộ cấu hình `.lua` / `.toml` hỗ trợ hot-reload và hai công cụ host (`ipc_codegen`, `extract_tickets`).

### Sơ đồ luồng tổng thể

```mermaid
flowchart TD
    A["steam.exe khởi chạy"] --> B["dwmapi.dll / xinput1_4.dll DllMain"]
    B -->|"_stricmp == steam.exe"| C["LoadLibraryA('OpenSteamTool.dll')"]
    C -->|"DLL_PROCESS_ATTACH"| D["StartDetached(InitThread)"]
    D --> E["Log::Init + InitializeSteamComponents()"]
    E --> F["Config::Load + Log::InitModules + SteamDiagnostics::Initialize"]
    F --> G["RemoteToml::Fetch -> PatternLoader::Load (steamui & steamclient)"]
    F --> H["RemoteToml::Fetch -> IPCLoader::Load (steamclient)"]
    G --> I["LuaConfig::ParseDirectory + Start LuaFileWatcher & ConfigFileWatcher"]
    H --> I
    I --> J["SteamUI::CoreHook() + SteamClient::CoreHook() + CloudRedirectHost::Initialize()"]

    subgraph RuntimeHooks["Runtime Hook & Hot-Reload Paths"]
        K["Hooks_Package::CheckAppOwnership"] -->|"Inject PackageId=0 & AppIdVec"| L["Steam Library & Ownership"]
        M["Hooks_Decryption::ConfigStoreGetBinary"] -->|"Inject 32B Depot Key"| N["Content Download / Decrypt"]
        O["Hooks_Manifest::BuildDepotDependency"] -->|"Patch ManifestGid/Size"| N
        P["Hooks_NetPacket (Send/Recv)"] -->|"AccessToken / ManifestCode / UserStats / RichPresence / OnlineFix / FamilySharing / Cloud"| Q["Steam CM WebSocket"]
        R["Hooks_IPC (IPCProcessMessage)"] -->|"Handshake -> PipeManager -> DenuvoAuth / Injection"| S["Game Process IPC"]
        R -->|"IClientUser / IClientUtils Post-Handlers"| S
        T["Hooks_Misc (VEH int3 SpawnProcess)"] -->|"Rewrite CGameID -> 480 (-onlinefix)"| S
        U["LuaFileWatcher / ConfigFileWatcher"] -->|"Hot reload Lua/TOML"| K
        U -->|"QueueRemoval -> RunFrame"| V["Hooks_SteamUI (Library UI Refresh)"]
    end
```

### Trách nhiệm các module chính

| Module / Thư mục | Vai trò chính |
|---|---|
| `src/dwmapi/`, `src/xinput1_4/` | DLL hijack/proxy đặt tại thư mục gốc Steam; kiểm tra tên tiến trình `steam.exe` rồi nạp `OpenSteamTool.dll`. |
| `src/dllmain.cpp`, `src/dllmain.h` | Điểm vào `OpenSteamTool.dll`; khởi tạo worker thread `InitThread`, nạp `steamclient64.dll`/`steamui.dll`, tải metadata, bật watcher và cài/gỡ hook. |
| `src/OSTPlatform/` | Lớp trừu tượng OS (hiện chỉ hỗ trợ Win32): `Http` (WinHTTP), `Hash` (BCrypt SHA-256), `DirectoryWatch` (`ReadDirectoryChangesW`), `Detour` (MS Detours), `Trap` (VEH), `ByteSearch` (BMH overlapped I/O), `PE` (PE32/32+ parser), `Process`/`RemoteProcess` (đọc PEB env & `CreateRemoteThread` DLL injection), `SteamCredentialStore` (Windows Registry `HKCU\Software\Valve\Steam\Apps\<AppId>`). |
| `src/Utils/Config/` | `Config` đọc `opensteamtool.toml` (toml++); `LuaConfig` nhúng Lua 5.5 xử lý `addappid`, `addtoken`, `setManifestid`, `setAppTicket`, `setETicket`, `setStat`, `http_get`, `http_post`, `fetch_manifest_code[_ex]`; `ConfigFileWatcher` & `LuaFileWatcher` giám sát thay đổi hot-reload. |
| `src/Utils/SteamMetadata/` | `RemoteToml` tải TOML từ GitHub raw / jsDelivr / mirror tùy chỉnh + cache cục bộ; `PatternLoader` phân giải hàm qua RVA hoặc quét byte signature; `IPCLoader` nạp metadata `funcHash`/`fencepost`/`argc`; `ManifestClient` lấy manifest request code; `StatsClient` hỏi `stats.opensteamtool.com`; `SteamDiagnostics` lấy Build ID + popup cảnh báo. |
| `src/Utils/HookSupport/` | `VehCommon` quản lý soft-breakpoint `0xCC` (`int3`) một lần (`CAPTURE_THIS_FUNC`) và liên tục (`persistent = true`) qua VEH. |
| `src/Utils/Tickets/`, `src/Utils/CloudRedirect/` | `AppTicket` đọc/ghi `AppTicket`/`ETicket`/`SteamID` và khai thác lỗi off-by-4 của SteamDRMP để giả mạo ticket cục bộ từ AppId 7; `CloudRedirectHost` nạp tùy chọn `cloud_redirect.dll`. |
| `src/Pipe/` | `PipeManager` & `ProcessInspector` nhận diện tiến trình game qua IPC handshake + PEB env (`SteamAppId`/`SteamGameId`); `DenuvoAuth` & `ProtectionScan` quét PE tìm Denuvo và mở cửa sổ xác thực ngắn theo số lần handshake; `Injection` tiêm DLL vào game nếu cấu hình `[inject].enabled = true`. |
| `src/Hook/` | Các nhóm hook: `HookManager` điều phối; `Hooks_Package` tiêm package 0 & ép `CheckAppOwnership`; `Hooks_Decryption` bơm depot decryption key; `Hooks_Manifest` ghi đè manifest GID/size; `Hooks_NetPacket` chặn/sửa gói tin WebSocket protobuf (PICS token, UserStats, ManifestRequestCode, FamilySharing, RichPresence, OnlineFix 480, CloudRedirect); `Hooks_IPC*` giải mã/sửa IPC (`GetSteamID`, `GetAppOwnershipTicketExtendedData`, `RequestEncryptedAppTicket`, `GetEncryptedAppTicket`, `GetAppID`, `GetAPICallResult`); `Hooks_Misc` xử lý `-onlinefix` và `EnsureBufferCapacity`; `Hooks_SteamUI` cập nhật `PurchasedTime` và xóa app khỏi Library UI khi gỡ file `.lua`. |
| `tools/` | `ipc_codegen` biên dịch `src/Steam/IPCMessages.steamd` thành `IPCMessages.gen.h`; `extract_tickets` trích xuất `AppTicket` và `ETicket` từ tài khoản sở hữu game. |

---

## 2. Phân tích Ưu điểm & Nhược điểm

### 2.1 Kiến trúc
- **Ưu điểm:**
  - Tách bạch tốt lớp OS vào `OSTPlatform` (`src/OSTPlatform/CMakeLists.txt:4-10`) không rò rỉ `<windows.h>` ra phần lớn logic nghiệp vụ.
  - Tự động sinh parser/serializer IPC an toàn biên nhớ (`span`, kiểm tra tràn số `detail::Sum`, `detail::Slice`) từ `src/Steam/IPCMessages.steamd` qua `tools/ipc_codegen/ipc_codegen.cpp`.
  - Tách pattern/IPC offsets ra khỏi binary sang metadata tải động (`RemoteToml`, `PatternLoader`, `IPCLoader`), cho phép thích nghi bản Steam mới mà không cần biên dịch lại DLL.
- **Nhược điểm:**
  - Trạng thái toàn cục phân tán, nhiều singleton không có vòng đời `Reset()`/`Shutdown()` rõ ràng và thiếu ranh giới đồng bộ luồng giữa `InitThread`, watcher threads, IPC threads, và network threads (`src/Utils/Config/LuaConfig.cpp:22-47`, `src/Hook/Hooks_NetPacket.cpp:29-48`, `src/Hook/Hooks_Package.cpp:15-18`, `src/Utils/HookSupport/VehCommon.cpp:6`).
  - Có mã chết / nửa vời còn sót lại trong repo: `Hooks_CallBack.cpp:6-14` (hook rỗng không sửa gì), `Hooks_KeyValues.cpp:1-59` & `Hooks_Misc.cpp:87-97` (commented out ở `HookManager.cpp:30,41` và `Hooks_Misc.cpp:112,120`), `Hooks_NetPacket_ETicket` (`Hooks_NetPacket.cpp:419-460`, đã comment out tại dòng `1256-1258`).
  - Phụ thuộc cứng vào layout bộ nhớ nội bộ của Steam (`src/Steam/Structs.h:16-419`) và ABI class `CAppOverview_Change` của protobuf (`src/Hook/Hooks_SteamUI.cpp:47`), dễ crash khi Valve thay đổi struct.

### 2.2 Độ tin cậy & Xử lý đồng thời
- **Ưu điểm:**
  - Đã đẩy việc khởi tạo ra khỏi `DllMain` (`DLL_PROCESS_ATTACH`) bằng `OSTPlatform::Thread::StartDetached` (`src/dllmain.cpp:97-102`) để tránh loader lock khi khởi động.
  - `OSTPlatform::Windows::Handles.h:21-148` dùng RAII (`UniqueHandle`, `UniqueFileHandle`, `UniqueRegKey`, `ScopeExit`) giảm thiểu rò rỉ handle Win32.
- **Nhược điểm:**
  - **`DLL_PROCESS_DETACH` thiếu kiểm tra `pvReserved` và vẫn gọi `join()` / lock mutex / `FreeLibrary` gián tiếp** (`src/dllmain.cpp:104-111`, `src/Utils/Config/ConfigFileWatcher.cpp:144-150`, `src/Utils/Config/LuaFileWatcher.cpp:213-219`, `src/Utils/CloudRedirect/CloudRedirectHost.cpp:214-219`) — dễ **deadlock dưới Loader Lock** hoặc treo khi thoát Steam, và race với `InitThread` nếu `InitThread` chưa xong.
  - **Không có cơ chế đồng bộ trên `LuaConfig`** (`src/Utils/Config/LuaConfig.cpp`), nơi `lua_State*` và 10+ bảng `std::unordered_map`/`vector` vừa bị ghi bởi `LuaFileWatcher`/`ConfigFileWatcher`, vừa bị đọc/gọi `lua_pcall` bởi các luồng Steam.
  - **Không có test suite tự động** (0 unit test / integration test trong repo); chỉ có CI build (`ci.yml`).
  - **Rủi ro ngoại lệ C++ xuyên qua ABI C/Steam:** ví dụ `std::stoul` không `try/catch` trong `Hooks_Decryption.cpp:22`.

### 2.3 Hiệu năng
- **Ưu điểm:**
  - `ByteSearch::FindInFileRange` (`src/OSTPlatform/Windows/ByteSearch.cpp:97-269`) dùng double-buffered overlapped I/O + Boyer-Moore-Horspool (BMH) cho phép vừa đọc đĩa vừa quét Denuvo trên file hàng trăm MB.
  - `ProtectionScan.cpp:64` lọc nhanh module trước khi parse PE; `SteamDiagnostics.cpp:83-96` cache SHA-256 của `steamclient64.dll` và `steamui.dll` để `PatternLoader` và `IPCLoader` không phải hash lại.
- **Nhược điểm:**
  - `Hooks_NetPacket_Manifest::HandleRecv` (`src/Hook/Hooks_NetPacket.cpp:555`) gọi `future.wait_for(12s)` **chặn trực tiếp luồng `RecvPkt` của Steam** lên đến 12 giây cho mỗi manifest request, làm đóng băng toàn bộ gói tin mạng đến (chat, PICS, tải nhiều DLC cùng lúc — khớp với triệu chứng ở Issue #11/#124/#152).
  - `ManifestClient::FetchManifestRequestCode` (`src/Utils/SteamMetadata/ManifestClient.cpp:112`) giữ `g_mutex` trong suốt thời gian gọi Lua + WinHTTP blocking, tuần tự hóa mọi yêu cầu manifest song song.
  - `PatternLoader::ScanModule` (`src/Utils/SteamMetadata/PatternLoader.cpp:78-98`) quét tuần tự O(N×M) toàn bộ `SizeOfImage` (kể cả section dữ liệu/không thực thi) khi không có RVA.

### 2.4 Bảo mật & An toàn thực thi
- **Ưu điểm:**
  - Có tách ranh giới `OSTPlatform::Http` qua WinHTTP giữ nguyên xác thực TLS mặc định của hệ thống; `Lua.cmake` là chỗ duy nhất tắt TLS.
  - `RemoteProcess.cpp` & `Process.cpp` sử dụng `PROCESS_QUERY_LIMITED_INFORMATION` khi chỉ đọc metadata.
- **Nhược điểm:**
  - **Tắt kiểm tra TLS và thiếu hash xác thực khi tải Lua 5.5.0:** `src/cmake/Lua.cmake:14` đặt `TLS_VERIFY OFF` khi tải `https://www.lua.org/ftp/lua-5.5.0.tar.gz` mà không có `URL_HASH`, tạo lỗ hổng MITM/supply-chain lúc build.
  - **Dependency `Detours` không ghim commit/tag:** `src/cmake/Detours.cmake:13` dùng `GIT_TAG main` trỏ nhánh động.
  - **Rủi ro hủy cache tin cậy bởi HTTP 200 rác (Captive Portal / Mirror lỗi):** `src/Utils/SteamMetadata/RemoteToml.cpp:132-145` ghi đè file cache `<sha256>.toml` ngay khi `status == 200 && !body.empty()`, **trước khi** `PatternLoader`/`IPCLoader` kiểm tra nội dung TOML hợp lệ.
  - **Sử dụng một `lua_State*` chung không sandbox** (`luaL_openlibs` ở `src/Utils/Config/LuaConfig.cpp:429` mở toàn bộ thư viện `os`, `io`, `package`) — mọi file `.lua` đặt trong thư mục cấu hình đều thực thi mã tùy ý không giới hạn với quyền của tiến trình Steam (rủi ro nếu người dùng tải `.lua` không rõ nguồn gốc, dù đó là thiết kế của manifest Lua).
  - **Null-pointer / OOB / Use-after-free tiềm ẩn:** `Hooks_Misc.cpp:27-28` (`pGameID`), `Hooks_Decryption.cpp:16` (`KeyName`), `Hooks_NetPacket.cpp:1332` (`pPacket`), `LuaConfig.cpp:112-113` (`lua_tostring`), `RemoteProcess.cpp:235-264` (giải phóng bộ nhớ remote khi `WaitForSingleObject` timeout).
  - **Gọi `spdlog` (cấp phát heap + lock mutex) bên trong VEH (`Trap.cpp:32,36,46,52`, `VehCommon.h:98`, `Hooks_Misc.cpp:35`)** — rủi ro deadlock nếu thread bị ngắt bởi `int3` hoặc lỗi bộ nhớ khi đang giữ heap lock / logger lock.

### 2.5 UX / CLI & Chẩn đoán
- **Ưu điểm:**
  - Thông báo lỗi thiếu pattern/IPC rất rõ ràng, kèm SHA-256, Steam Build ID, đường dẫn cache kỳ vọng và URL upstream (`PatternLoader.cpp:147-164`, `IPCLoader.cpp:139-152`, `SteamDiagnostics.cpp:54-63`).
  - Đăng ký hàm Lua không phân biệt hoa thường (`LuaConfig.cpp:157-182`).
  - Hỗ trợ hot-reload `.lua` và `opensteamtool.toml` không cần khởi động lại Steam.
- **Nhược điểm:**
  - **Xung đột mã hóa đường dẫn UTF-8 vs ANSI (ACP):** `DynamicLibrary::GetCurrentDirectoryPath()` trả về UTF-8 (`src/OSTPlatform/Windows/DynamicLibrary.cpp:51`), nhưng `dllmain.cpp:21-26`, `Config.cpp:84,98`, `LuaConfig.cpp:687-696,709-712`, `RemoteToml.cpp:92-95,133,149,155`, `Log.cpp:29-30` truyền thẳng `std::string` UTF-8 vào `std::filesystem::path` / `toml::parse_file` / `std::ifstream` (trên Windows/MSVC hiểu là ACP, không phải UTF-8!) -> lỗi đường dẫn tiếng Trung/Việt/Nga. Ngoài ra `dllmain.h:30` giới hạn `kRuntimePathCapacity = 260`.
  - **Xác định Steam Root bằng `GetCurrentDirectoryPath()`** (`src/dllmain.cpp:17`) thay vì thư mục chứa `OpenSteamTool.dll` (`GetModuleDirectory(selfModule)`), dễ hỏng khi Steam được khởi chạy qua `steam://` protocol hoặc shortcut có "Start in" khác thư mục Steam.
  - **Bản Release tắt hoàn toàn log (`LOG_*` thành `((void)0)` ở `src/Utils/Logging/Log.h:63-67`)**: người dùng phổ thông không có `main.log` cơ bản khi gặp lỗi trừ khi tải bản Debug.
  - **`extract_tickets.exe` luôn dừng chờ nhấn Enter (`WaitForExit()` ở `tools/extract_tickets/extract_tickets.cpp:450`)** ngay cả khi chạy tự động với tham số dòng lệnh `<AppID>`.

### 2.6 Khả năng bảo trì
- **Ưu điểm:**
  - Code C++20 sạch, phân tách thư mục rõ ràng, comment giải thích *tại sao* rất tốt ở `OSTPlatform`, `VehCommon`, `IPCLoader`, `CloudRedirectHost`.
  - Hỗ trợ `FetchCache.cmake` giúp cache `.deps/` giữa các lần xóa `build/`.
- **Nhược điểm:**
  - Trùng lặp logic parse kết quả Lua trong `CallManifestFetchCode` và `CallManifestFetchCodeEx` (`src/Utils/Config/LuaConfig.cpp:534-629`), trùng lặp `lua_setAppticket` và `lua_setEticket` (`LuaConfig.cpp:327-393`), trùng lặp `Stopwatch.h` ở cả `src/OSTPlatform/include/Stopwatch.h` và `src/Utils/Support/Stopwatch.h`.
  - `build.bat` chưa có test runner hoặc static check (chỉ build Debug/Release).
  - `src/cmake/Protobuf.cmake:31-34` dùng biến cũ `CMAKE_WARN_DEPRECATED` và `CMAKE_POLICY_VERSION_MINIMUM 3.5` gây cảnh báo policy trên CMake 4.x (Issue #161).

---

## 3. Bảng đối chiếu toàn bộ GitHub Issues (166/166 issues)

> Ghi chú phân loại:
> - Nhiều issue người dùng báo lỗi `Missing Signatures` / `Unsupported Steam Version` / `IPC spec missing` hoặc `No Internet Connection` là do **dữ liệu upstream bên ngoài** (`OpenSteam001/steam-monitor` chưa cập nhật TOML cho build Steam mới, mạng người dùng bị chặn GitHub/CDN, hoặc Valve khóa API lấy manifest request code ẩn danh từ tháng 9/2026) — không phải lỗi trực tiếp trong mã C++ của repo, ngoại trừ các điểm code xử lý kém (như ghi đè cache hỏng, lỗi đường dẫn CWD/non-ASCII, hoặc chặn thread).
> - Đủ **166 issues** từ `ISSUES_SNAPSHOT.md` được liệt kê theo thứ tự tăng dần số Issue.

| Issue # | Trạng thái trên repo | Mức độ | Tái hiện được? | Nguyên nhân gốc (file:line) | Hướng sửa đề xuất | Có breaking change? |
|---|---|---|---|---|---|---|
| #1 | `closed` (`completed`) | P2-Medium | Có (config cũ) | API `manifest.steam.run` không ổn định; người dùng dùng nhầm `opensteamtool.example.toml` thay vì `opensteamtool.toml` (`Config.cpp:84`, `ManifestClient.cpp:51-55`). | Không phải bug code hiện tại; đã có `[manifest] url = "wudrm"` / `opensteamtool`. | Không |
| #2 | `closed` (`completed`) | P3-Low | Không | Xung đột DLL proxy ngoài (`winhttp.dll` vs Koalageddon `version.dll`). Không thuộc mã nguồn OST. | Đã đóng bởi tác giả; giữ nguyên proxy `dwmapi.dll`/`xinput1_4.dll`. | Không |
| #3 | `closed` (`completed`) | P1-High | Có (Denuvo/DRM) | Thiếu AppTicket cho appid 1876890 trước khi có `setAppTicket` + forged ConfigStore ticket (`AppTicket.cpp:43-90`). | Đã có `setAppTicket` và `ForgeLocalAppOwnershipTicket`. | Không |
| #4 | `closed` (`completed`) | P1-High | Có (nhiều click) | Xung đột khi khởi động Steam trong tiến trình updater/bootstrapper (`dwmapi.cpp:117-125`). | Đã xử lý kiểm tra `steam.exe`, tuy nhiên `DllMain` vẫn gọi `LoadLibraryA` dưới loader lock (xem `BUG-005`). | Không |
| #5 | `closed` (`completed`) | P3-Low | Không (câu hỏi) | Hỏi tính năng mở khóa sớm bằng key/Lua — đã hỗ trợ qua `addappid`/`addtoken`. | Không phải lỗi. | Không |
| #6 | `closed` (`completed`) | P2-Medium | Không (feature) | Đề xuất tính năng `-onlinefix` qua AppID 480 — đã triển khai tại `Hooks_Misc.cpp:26-75` và `Hooks_NetPacket.cpp:896-945`. | Không phải lỗi (các bug phát sinh của `-onlinefix` xem #39, #158, #242). | Không |
| #7 | `closed` (`completed`) | P2-Medium | Thiếu thông tin | Lỗi SteamLoad `40304302` trên game SteamStub (Metal Slug 3) ở bản cũ; thiếu log và AppId chi tiết. | Hiện có forged ticket + `AppTicket.cpp:43`; thiếu log tái hiện. | Không |
| #8 | `closed` (`completed`) | P3-Low | Không (feature) | Yêu cầu hỗ trợ Linux (`src/CMakeLists.txt:23-26` chỉ hỗ trợ Windows). | Không phải bug; tính năng đa nền tảng (trùng #95, #142, #166). | Không |
| #9 | `closed` (`completed`) | P2-Medium | Đã sửa phần lớn | Lỗi DLC / UserStats trên Scum (513710) & Cities: Skylines 2 (949230) ở bản cũ trước khi có `Hooks_NetPacket_UserStats` & `Hooks_Package`. | Đã có `Hooks_NetPacket_UserStats` (`Hooks_NetPacket.cpp:209-410`) và DLC unlock. | Không |
| #10 | `closed` (`completed`) | P3-Low | Không (câu hỏi) | Hỏi về tính năng thành tựu — đã triển khai tại `Hooks_NetPacket_UserStats` & `StatsClient.cpp`. | Không phải lỗi. | Không |
| #11 | `closed` (`completed`) | P1-High | Có (cùng cơ chế) | Train Sim World 6 (>150 DLC) gây hàng trăm yêu cầu manifest đồng thời, làm nghẽn `RecvPkt` (`Hooks_NetPacket.cpp:555` chặn 12s/gói) & `ManifestClient.cpp:112` giữ mutex khi HTTP. | Tối ưu bất đồng bộ/timeout & tránh chặn `RecvPkt` kéo dài (xem `BUG-003`). | Không |
| #12 | `closed` (`completed`) | P3-Low | Không (feature) | Đề xuất hot-reload `.lua` — đã triển khai tại `LuaFileWatcher.cpp` & `Hooks_Package.cpp:137-204`. | Đã hoàn thành. | Không |
| #13 | `closed` (`completed`) | P2-Medium | Phụ thuộc bên ngoài | `manifest.steam.run` sập dịch vụ. | Đã chuyển mặc định sang `opensteamtool` và hỗ trợ Lua endpoint (`ManifestClient.cpp:51-55`). | Không |
| #14 | `closed` (`completed`) | P2-Medium | Một phần | `setManifestid` không khóa update hoặc hiển thị sai ở bản cũ; hiện có `Hooks_Manifest.cpp:48-62` (nhưng vẫn bỏ sót `pSharedDepotInfo`, xem `BUG-016`). | Vá nốt `pSharedDepotInfo` trong `Hooks_Manifest.cpp` và đồng bộ lock `ManifestOverrides`. | Không |
| #15 | `closed` (`completed`) | P3-Low | Không (câu hỏi) | Lỗi Denuvo do thiếu `AppTicket` & `ETicket`. | Hướng dẫn cấu hình `extract_tickets` + `setAppTicket`/`setETicket`. | Không |
| #16 | `closed` (`completed`) | P2-Medium | Phụ thuộc bên ngoài | Lỗi "No internet connection" khi tải game sau cập nhật, thường do API manifest trả lỗi/timeout (`Hooks_NetPacket.cpp:562-565`). | Phụ thuộc manifest provider / kiểm tra thêm #90, #195, #197. | Không |
| #17 | `closed` (`completed`) | P2-Medium | Trùng #18 | Steam cần click nhiều lần mới mở (trùng #18). | Trùng #18. | Không |
| #18 | `closed` (`completed`) | P2-Medium | Không rõ (đã đóng) | Người báo xác nhận lỗi khởi động đã hết; phần AppID 916440 tách sang #91. | Đã đóng bởi người dùng. | Không |
| #19 | `closed` (`completed`) | P2-Medium | Đã sửa bởi #109 | Palworld lỗi 54 (Denuvo/AppTicket) & chia sẻ auth hợp lệ; đã thêm `DenuvoAuth.cpp`. | Đã đóng; các case Denuvo còn sót xem #120, #139. | Không |
| #20 | `closed` (`completed`) | P2-Medium | Đã đóng | Dark Souls III v1.01 lỗi 54 — được dẫn chiếu sang #19/#109 (cần `AppTicket`). | Không phải bug code. | Không |
| #21 | `closed` (`completed`) | P1-High | Đã sửa | `xinput1_4.dll` cũ làm hỏng nhận diện tay cầm; đã sửa thành wrapper động (`xinput1_4.cpp:1-142`), dù vẫn còn race ở `LoadRealXInput()` (`BUG-024`). | Thêm `std::call_once` cho `LoadRealXInput()` (`xinput1_4.cpp:35`). | Không |
| #23 | `closed` (`completed`) | P1-High | Đã sửa | Steam Big Picture không nhận nút Guide/Xbox do thiếu ordinal 100-108 trong `xinput1_4`; đã thêm tại `xinput1_4.def:10-15` & `xinput1_4.cpp:27-32`. | Đã sửa. | Không |
| #24 | `closed` (`completed`) | P2-Medium | Đã đóng (bản cũ) | Kích thước tải hiển thị 0KB ở bản cũ trước `BuildDepotDependency` (`Hooks_Manifest.cpp:19-64`); (lỗi 0B mới trên Steam 11/2026 xem #237). | Đã đóng cho bản cũ; kiểm tra #237 riêng. | Không |
| #25 | `closed` (`completed`) | P3-Low | Không (feature) | Yêu cầu API tự động cấp AppTicket — không phải bug (thuộc tính năng ngoài repo). | Đã đóng. | Không |
| #27 | `closed` (`completed`) | P3-Low | Không | Xung đột với WinHawk bên thứ ba làm OST không khởi tạo hết. | Không phải bug OST. | Không |
| #28 | `closed` (`completed`) | P2-Medium | Phụ thuộc bên ngoài | "NO INTERNET CONNECTION" do endpoint manifest mặc định lúc đó bị lỗi/chặn (`ManifestClient.cpp`). | Đã hỗ trợ đổi `[manifest] url` hoặc `manifest.lua`. | Không |
| #29 | `closed` (`completed`) | P2-Medium | Đã sửa | Xóa `.lua` không xóa ngay game khỏi Library UI — đã thêm `Hooks_SteamUI::QueueRemoval` (`Hooks_SteamUI.cpp:59-89`), nhưng còn lỗi bitmask `AppStateFlags` (`BUG-018`). | Sửa bitmask `AppStateFlags` trong `Hooks_SteamUI.cpp:79`. | Không |
| #32 | `open` | P1-High | Có (cơ chế Denuvo) | Đề xuất/PR ý tưởng sửa lỗi chia sẻ tài khoản Denuvo bằng việc bỏ qua cửa sổ `kEndDenuvoVerificationHandshake = 2` và sửa `Hooks_IPC_ISteamUser.cpp`. Hiện `DenuvoAuth.cpp:104-116` chỉ mở cửa sổ trên pipe đầu tiên và đóng ở handshake 2 (`WriteSteamIdOnEndAuthorization` chỉ chạy khi `IsOwned`). | Cần xem xét thiết kế (liên quan #120/#139/#150): không ghi đè SteamID cho app đã owned trừ khi cần, và xem lại điều kiện `CanUseAuthorizedIdentity`. | Có thể (thay đổi hành vi xác thực Denuvo) |
| #33 | `closed` (`completed`) | P2-Medium | Đã sửa | 3 vấn đề ở v1.4.3 (hot reload game chưa cài, launch hook, start loop) — tác giả đã trả lời và đóng sau khi thêm `Hooks_SteamUI` & sửa ở các bản sau. | Đã đóng. | Không |
| #34 | `closed` (`duplicate`) | P2-Medium | Trùng #75 | Family Sharing bị khóa `PreloadOnly`/`Prerelease` — đã sửa bằng `pOwn->ReleaseState = EAppReleaseState::Released` (`Hooks_Package.cpp:104,107`). | Đã sửa. | Không |
| #35 | `closed` (`completed`) | P3-Low | Đã hoàn thành | Đề xuất Rich Presence client-side cho mọi game — đã triển khai tại `Hooks_NetPacket_RichPresence` (`Hooks_NetPacket.cpp:596-884`). | Đã hoàn thành. | Không |
| #37 | `closed` (`completed`) | P2-Medium | Không | Người dùng báo nhầm do tàn dư công cụ khác trong thư mục Steam. | Không phải bug. | Không |
| #38 | `closed` (`completed`) | P3-Low | Không (feature) | Đề xuất chế độ Portable ngoài thư mục Steam; thực tế `dwmapi.cpp:125` vẫn gọi `LoadLibraryA("OpenSteamTool.dll")` và `dllmain.cpp:17` dùng `GetCurrentDirectoryPath()` (`BUG-007`). | Đã đóng bởi user; sửa `BUG-007` vẫn giúp ích chung. | Không |
| #39 | `closed` (`completed`) | P2-Medium | Đã sửa (một phần) | Tay cầm & overlay sai appid khi chạy `-onlinefix`; đã thêm `OptedInMask` và `BuildSpawnEnvBlock` (`Hooks_Misc.cpp:46-75`). *(Lưu ý: Steam build 1794536281 đổi prototype `BuildSpawnEnvBlock` thành 6 tham số theo #243 comment 3).* | Theo dõi signature `BuildSpawnEnvBlock` theo build Steam mới. | Không |
| #41 | `closed` (`completed`) | P0-Critical | **Có (nhiều mục vẫn còn!)** | Phân tích tĩnh 13 lỗi (`nodecspro`): dù issue đã `closed`, kiểm tra mã HEAD cho thấy **BUG-01** (`dllmain.cpp:104-111`), **BUG-02** (`Hooks_NetPacket.cpp:313` in-place `const_cast`), **BUG-03** (`Hooks_NetPacket.cpp:212` `g_JobIdToAppId`), **BUG-05** (`Hooks_Misc.cpp:17`), **BUG-06** (`Hooks_NetPacket.cpp:38-47`), **BUG-08** (`Hooks_NetPacket.cpp:255`), **BUG-10** (`Hooks_Misc.cpp:31`), **BUG-13** (`dllmain.cpp:17`) **VẪN CHƯA SỬA** trong `main`! *(BUG-04, BUG-07, BUG-12 đã xử lý/không phải lỗi; BUG-09, BUG-11 mức thấp)*. | Vá toàn bộ các mục còn tồn đọng trong nhóm `P0`/`P1`/`P2` (ánh xạ tới `BUG-001`..`BUG-015`). | Không |
| #42 | `closed` (`completed`) | P3-Low | Không | Lỗi cấu hình Lua của người dùng (Dragon Ball Z: Kakarot). | Không phải bug OST. | Không |
| #44 | `closed` (`completed`) | P3-Low | Không (hướng dẫn) | Hỏi cách chạy game Denuvo — đã trả lời bằng README & `extract_tickets`. | Không phải lỗi. | Không |
| #45 | `closed` (`completed`) | P2-Medium | Đã sửa | Lỗi hot-reload khi xóa `.lua` ở bản v1.4.4 — đã xác nhận sửa ở v1.4.5. | Đã sửa. | Không |
| #46 | `open` | P2-Medium | Có điều kiện | Forza Horizon 6 / Star Trucker không hiện/nhận thành tựu. Nguyên nhân tiềm ẩn trong code: (1) `Hooks_NetPacket_UserStats::HandleRecv_GetUserStatsResponse` (`Hooks_NetPacket.cpp:291-317`) vừa có lỗi `const_cast` ghi đè `pBody`, vừa ép `eresult = OK` trước kiểm tra app, (2) `StatsClient.cpp:21` dùng `ParseUInt64` nghiêm ngặt sẽ fail nếu API trả `\n` (`BUG-019`), (3) nếu game không có `stats` trên SteamID donor/default thì không mở khóa được. | Vá `Hooks_NetPacket_UserStats` (`BUG-009`, `BUG-012`) & `StatsClient::ParseSteamId` (`BUG-019`). | Không |
| #47 | `closed` (`completed`) | P2-Medium | Phụ thuộc bên ngoài | Steam cập nhật thiếu signature trên `steam-monitor`. | Đã đóng sau khi upstream cập nhật. | Không |
| #48 | `closed` (`completed`) | P2-Medium | Phụ thuộc bên ngoài | Mirror tự host `22.guyunsq.com` chưa đồng bộ bản `steamui.dll` mới. | Không phải bug OST. | Không |
| #49 | `closed` (`completed`) | P3-Low | Không (không hỗ trợ) | CrossOver/Wine không được hỗ trợ (`OSTPlatform` dùng WinHTTP/Detours/Registry/VEH đặc thù Windows). | Không phải bug (ngoài phạm vi hỗ trợ). | Không |
| #50 | `closed` (`completed`) | P3-Low | Không | Lỗi đường dẫn thư viện tải mặc định của Steam sau cài lại. | Không phải bug OST. | Không |
| #52 | `open` | P2-Medium | Thiếu log/tái hiện | `-onlinefix` phòng chờ trống hoặc crash khi mời bạn. Ngoài giới hạn vốn có của giả lập AppID 480, `Hooks_Misc.cpp:27` thiếu kiểm tra null `pGameID` và `g_OnlineFixRealAppId` có race/không reset khi game thoát (`BUG-008`, `BUG-014`). | Vá null-check & atomic/lifecycle của `g_OnlineFixRealAppId`; phần giao thức game 480 cần log debug thực tế. | Không |
| #53 | `closed` (`completed`) | P3-Low | Không | Hỏi về file GUI exe do cộng đồng đóng gói, không nằm trong repo. | Không phải bug. | Không |
| #56 | `closed` (`completed`) | P2-Medium | Đã sửa/bên ngoài | Missing Signatures ở v1.4.2 + dùng chung/trùng DLL với SteamTools. | Đã sửa ở v1.4.6+. | Không |
| #62 | `closed` (`completed`) | P3-Low | Không (thiếu thông tin) | Báo cáo thiếu mô tả ("wdadaw"). | Không phải bug. | Không |
| #63 | `closed` (`completed`) | P2-Medium | Đã sửa | Không tải được hash từ GitHub khi không có VPN tại Trung Quốc — đã thêm fallback `jsDelivr` (`RemoteToml.cpp:19-21`) và sửa ở v1.4.6. | Đã sửa. | Không |
| #67 | `closed` (`completed`) | P2-Medium | Phụ thuộc cache cũ | Missing Signatures do cache cũ trong `opensteamtool/` hoặc upstream chậm cập nhật. | Đã sửa. | Không |
| #68 | `closed` (`completed`) | P2-Medium | Phụ thuộc bên ngoài | Unsupported Steam Version 1779918128 do upstream `steam-monitor` chưa có hash. | Đã đóng. | Không |
| #69 | `closed` (`completed`) | P1-High | Đã sửa (một phần) | v1.4.6 không ổn định + treo khi xóa hàng loạt 129 file `.lua` cùng lúc. Dù đã sửa một phần ở PR #71, hiện vẫn còn race giữa `LuaFileWatcher` và `LuaConfig` (`BUG-002`) và `Hooks_Package` (`BUG-011`). | Khóa mutex đồng bộ `LuaConfig` và `Hooks_Package`. | Không |
| #70 | `closed` (`completed`) | P2-Medium | Đã sửa | Lỗi chạy trên một số máy Win 10 ở v1.4.6 — đã sửa ở PR #71. | Đã đóng. | Không |
| #72 | `closed` (`completed`) | P2-Medium | Trùng #69 | Trùng #69. | Trùng #69. | Không |
| #73 | `closed` (`completed`) | P2-Medium | Trùng #69 | Trùng #69. | Trùng #69. | Không |
| #76 | `closed` (`completed`) | P2-Medium | Đã sửa (#109) | Mất save Denuvo/SteamStub khi re-auth do đổi SteamID; đã sửa qua `WriteSteamIdOnEndAuthorization` ở #109 (`DenuvoAuth.cpp:108-110`). | Đã đóng; lưu ý case #120/#139. | Không |
| #77 | `closed` (`completed`) | P3-Low | Phụ thuộc bên ngoài | Thiếu hash Steam mới; tác giả yêu cầu cập nhật Steam bản mới nhất. | Không phải bug code. | Không |
| #78 | `closed` (`completed`) | P3-Low | Không (feature) | Đề xuất API phát ticket & key tự động. | Không phải bug. | Không |
| #79 | `open` | P1-High | Có (cần môi trường Steam Family) | Steam Family Sharing bị báo "In use" / không bypass được sau hotfix 1.4.6. Kiểm tra `Hooks_Package.cpp:108` chỉ đặt `bOwnsLicense = true` mà KHÔNG xóa `pOwn->bBorrowed = false` và `pOwn->bLicenseLocked = false`! Đồng thời `Hooks_NetPacket.cpp:1217,1265` chỉ xóa body của `NotifyRunningApps` & `ClientSharedLibraryStopPlaying` (có thể bỏ qua `ClientSharedLibraryLockStatus` eMsg `9405` hoặc gói tin bọc trong `k_EMsgMulti`). | Kiểm tra và reset `bBorrowed`/`bLicenseLocked` trong `Hooks_Package.cpp:106-111` (thận trọng kiểm tra trên Steam thật) & xử lý `ClientSharedLibraryLockStatus` nếu cần. | Không |
| #81 | `closed` (`completed`) | P3-Low | Phụ thuộc mạng | Timeout kết nối GitHub/CDN do mạng người dùng. | Không phải bug code. | Không |
| #82 | `closed` (`completed`) | P2-Medium | Đã sửa (#84) | Clear download cache trong Steam khiến `.lua` mất hiệu lực cho đến khi restart thủ công — đã sửa ở PR #84. | Đã sửa. | Không |
| #83 | `closed` (`completed`) | P2-Medium | Đã sửa (#84) | Cài Steam mới hoàn toàn không load Lua — đã sửa ở PR #84. | Đã sửa. | Không |
| #85 | `closed` (`completed`) | P3-Low | Không phải bug | Xóa 129 `.lua` nhưng AppID 570 (Dota 2) vẫn còn vì Steam sở hữu miễn phí (`IsOwned` true, `Hooks_SteamUI.cpp:70`). | Hành vi đúng như thiết kế. | Không |
| #87 | `open` | P2-Medium | Có | Thành tựu game Lego Batman bị reset về 0 sau mỗi lần khởi động lại Steam (khi không dùng CloudRedirect). Do `Hooks_NetPacket_UserStats` trả về stats rỗng (`clear_stats()`, `clear_achievement_blocks()` ở `Hooks_NetPacket.cpp:311,371-372`) mỗi khi Steam đồng bộ lại từ server, nếu người dùng không bật `[cloud]`/`CloudRedirect` thì Steam ghi đè tiến trình local bằng phản hồi rỗng. | Cân nhắc không xóa hoặc hỗ trợ lưu/nạp thành tựu cục bộ khi `CloudRedirect` không hoạt động; hiện bản chất là giới hạn kiến trúc khi không có cloud sync. | Có (nếu thay đổi cơ chế `clear_achievement_blocks`) |
| #88 | `closed` (`completed`) | P3-Low | Không (tài liệu) | Hỏi cách lấy `AppTicket` — đã bổ sung mục `extract_tickets` trong README. | Đã đóng. | Không |
| #89 | `closed` (`completed`) | P1-High | Đã sửa (v1.4.6 fix) | Crash khi xóa `.lua` hot-reload trên v1.4.5 — đã sửa ở v1.4.6 fix (nhưng xem lại `BUG-002` về race mutex vẫn còn). | Đã đóng; vẫn cần lock mutex `LuaConfig`/`Hooks_Package`. | Không |
| #90 | `closed` (`completed`) | P2-Medium | Đã sửa (#92) | `INVALID CONTENT CONFIGURATION` do API manifest cũ — đã thêm `manifest.opensteamtool.com` ở PR #92. | Đã đóng. | Không |
| #91 | `closed` (`completed`) | P3-Low | Không (ngoài phạm vi) | AppID 916440 yêu cầu Ubisoft Connect launcher bên thứ ba. | Ngoài phạm vi hỗ trợ. | Không |
| #94 | `open` | P2-Medium | Phụ thuộc bên ngoài | Thành tựu Ova Magica không hiện khi SteamID mặc định (`76561198028121353`) hoặc `stats.opensteamtool.com` chưa sở hữu/không có dữ liệu game đó (`LuaConfig.cpp:48,512-519`, `StatsClient.cpp:48`). *(Liên quan tới `BUG-019` nếu API trả newline).* | Sửa `StatsClient::ParseSteamId` trim whitespace/newline (`BUG-019`); nếu API không có data thì thuộc dữ liệu ngoài/cấu hình `setStat`. | Không |
| #95 | `open` | P3-Low | Không (feature) | Đề xuất port sang Linux (trùng #8/#142/#166). | Ngoài phạm vi Windows hiện tại (`src/CMakeLists.txt:23-26`). | Không |
| #96 | `open` | P3-Low | Đã triển khai | Yêu cầu tích hợp CloudRedirect — đã triển khai tại `src/Utils/CloudRedirect/CloudRedirectHost.cpp` & `Hooks_NetPacket.cpp:966-1118` (nhưng issue chưa đóng). | Đã có sẵn trong mã nguồn (`[cloud]` trong `opensteamtool.example.toml:81-93`). | Không |
| #99 | `open` | P2-Medium | Phụ thuộc bên ngoài | Euro Truck Simulator 2 lỗi tải từ `steamrun`/`wudrm` hoặc bị rate-limit; tác giả khuyến nghị dùng `manifest.opensteamtool.com`. | Thuộc dịch vụ API bên ngoài (xem thêm #195/#197). | Không |
| #100 | `closed` (`completed`) | P3-Low | Không (feature) | Hỏi thêm game bằng `steam://install/appid` mà không cần file Lua. | Ngoài phạm vi. | Không |
| #101 | `closed` (`completed`) | P3-Low | Không phải bug | Game không tự cập nhật do người dùng gắn `setManifestid(...)` trong Lua (`Hooks_Manifest.cpp:48-62`). | Hành vi đúng của manifest pinning. | Không |
| #102 | `closed` (`completed`) | P2-Medium | Đã sửa | Sửa `setManifestid` khi Steam đang mở; báo cáo mở rộng sang lỗi mạng sau PR #109. | Đã đóng. | Không |
| #103 | `closed` (`completed`) | P3-Low | Đã sửa (#109) | Hỏi tính năng đổi tài khoản/chia sẻ auth — đã tích hợp ở #109. | Đã đóng. | Không |
| #104 | `closed` (`completed`) | P1-High | Đã sửa/giải thích | Denuvo `88500005` do hết hạn 30 phút hoặc Steam client tự yêu cầu lại ETicket (`RequestEncryptedAppTicket` đã chuyển từ NetPacket sang IPC tại `Hooks_IPC_ISteamUser.cpp:80-96` & `Hooks_IPC_ISteamUtils.cpp:50-91`). | Đã đóng. | Không |
| #106 | `closed` (`completed`) | P3-Low | Không (feature) | Đề xuất làm GUI — cộng đồng tự phát triển riêng. | Không phải bug. | Không |
| #107 | `closed` (`completed`) | P2-Medium | Phụ thuộc bên ngoài | `BUILD NOT SUPPORTED` trên Steam 1780352834 — user cập nhật DLL mới là chạy. | Đã đóng. | Không |
| #111 | `closed` (`completed`) | P2-Medium | Có thể liên quan CWD | Mở `steam.exe` không hiện giao diện đăng nhập (chạy nền) khi dùng hijack DLL. Có thể do `GetCurrentDirectoryPath()` (`dllmain.cpp:17`) hoặc `DllMain` deadlock/chặn trong `dwmapi`/`xinput1_4` (`BUG-005`, `BUG-007`). | Sửa `BUG-005` & `BUG-007`. | Không |
| #112 | `closed` (`completed`) | P3-Low | Không (feature) | Yêu cầu hỗ trợ tải Steam Workshop mod. | Ngoài phạm vi hiện tại. | Không |
| #113 | `open` | P3-Low | Đã triển khai | Trùng #96 (đề xuất CloudRedirect API — đã tích hợp vào `main`). | Có thể đóng sau khi xác nhận hoạt động. | Không |
| #114 | `closed` (`not_planned`) | P3-Low | Đã có `README_ZH.md` | Yêu cầu thêm README tiếng Trung — hiện repo đã có `README_ZH.md`. | Đã có. | Không |
| #115 | `closed` (`completed`) | P3-Low | Không phải bug | Cài Steam bị hỏng của người dùng, cài lại Steam là hết. | Không phải bug. | Không |
| #116 | `open` | P3-Low | Đã có `[cloud]` | Báo `STEAM CLOUD ERROR` cho game unlock khi chưa bật CloudRedirect (`CloudRedirectHost.cpp`). | Đã hỗ trợ tùy chọn `[cloud]` (CloudRedirect); cần cấu hình `cloud_redirect.dll`. | Không |
| #118 | `closed` (`completed`) | P3-Low | Không phải bug | Steam tính tổng dung lượng của mọi depot được khai báo trong `.lua` — hành vi chuẩn của Steam dựa theo `BuildDepotDependency`. | Không phải bug. | Không |
| #119 | `closed` (`completed`) | P3-Low | Không phải bug | Game có branch `public_beta` trùng Build ID với `public`. | Không phải bug. | Không |
| #120 | `open` | P1-High | **Có (xác nhận trong code)** | Denuvo fail (`8850000A`) trên Sniper Elite 4 (312660) & game cũ vì 2 lỗi thực sự trong code: (1) `ProtectionScan.cpp:255` áp `kMinPackedModuleBytes` (80 MB) lên cả file `.exe` chính (SE4 chỉ ~71 MB -> bị bỏ qua!), (2) `PE.cpp:154-158` (`Section::ContainsRva`) dùng `max(virtualSize, rawSize)` nên OEP RVA `0xF4C151` rơi nhầm vào section `.edata` (512B) thay vì section chứa OEP thực sự, và `TryLegacySectionString` bắt buộc phải có chuỗi ASCII `"DENUVO"` dù bản Denuvo cũ/mới obfuscate chuỗi này (`ProtectionScan.cpp:144-165,238-240`). | (1) Miễn ngưỡng 80 MB cho `executable` (`if (!executable && module.size < kMinPackedModuleBytes)` ở `ProtectionScan.cpp:255`); (2) Sửa `SectionContainingRva` / ưu tiên section có `rawSize > delta` (`RvaToOffset(oep)`); (3) Cân nhắc fallback `HasEncryptedTicket` hoặc cho phép `legacySection` khi `HasEncryptedTicket` tồn tại (ít false-positive). | Không |
| #122 | `closed` (`completed`) | P2-Medium | Phụ thuộc mạng | 3 popup `Unsupported Steam Version` / `IPC spec missing` do không kết nối được GitHub/jsDelivr (`RemoteToml.cpp:109-129`). | Không phải bug code. | Không |
| #123 | `closed` (`not_planned`) | P3-Low | Không (feature) | Đề xuất tạo Discord server. | Không phải bug. | Không |
| #124 | `open` | P2-Medium | Có (kiến trúc) | Mở Steam phải chờ lâu mới hiện game unlock trong Library. Nguyên nhân: `InitThread` tải đồng bộ tuần tự 3 file HTTP (`PatternLoader::Load` x2 + `IPCLoader::Load` x1 tại `dllmain.cpp:65-69`, mỗi timeout WinHTTP 5-10s nếu mirror 1 chết!), sau đó `InitFakeLicenseOnce` chỉ chạy khi `CheckAppOwnership` được gọi lần đầu (`Hooks_Package.cpp:98`) và phải đợi `ProcessPendingLicenseUpdates` PICS tải appinfo. | Tải cache-first hoặc song song hóa 3 lần `RemoteToml::Fetch` tại `dllmain.cpp:65-69` (xem thêm #160). | Không |
| #127 | `open` | P3-Low | Không phải bug (Steam behavior) | Trên cài đặt Steam sạch chưa có appinfo cache, phải bấm Install mới hiện dung lượng & ngôn ngữ (đặc biệt với game cần PICS token). Tác giả xác nhận đây là hành vi bình thường của Steam. | Không cần sửa code. | Không |
| #129 | `open` | P2-Medium | Thiếu thông tin | Không hoạt động trên Win 10 của một người dùng (không kèm log); tác giả gợi ý inject trực tiếp `OpenSteamTool.dll` thay vì hijack. | Thiếu bằng chứng tái hiện; kiểm tra `BUG-007` (CWD) có thể liên quan. | Không |
| #132 | `open` | P2-Medium | Có điều kiện | Game cũ Blur (42640) hiện hộp thoại CD-Key khi khởi chạy (`IClientUser::RequiresLegacyCDKey`). OpenSteamTool chưa hook method IPC `RequiresLegacyCDKey` / `GetLegacyGameKey` (`src/Steam/IPCMessages.steamd:113-136`). | Cần thêm khai báo & handler cho `RequiresLegacyCDKey` trong `IPCMessages.steamd` và `Hooks_IPC_ISteamUser.cpp` (cần metadata `steam-monitor`). | Không |
| #133 | `open` | P3-Low | Không (feature) | Yêu cầu hijack hộp thoại nhập CD-Key của Steam. | Đề xuất tính năng ngoài phạm vi sửa lỗi. | Không |
| #134 | `closed` (`completed`) | P3-Low | Không (tài liệu) | Hỏi cách ghim phiên bản thay thế `pinApp` — dùng `setManifestid`. | Đã đóng. | Không |
| #135 | `closed` (`completed`) | P2-Medium | Phụ thuộc bên ngoài | `Unsupported Steam Version` trên build 1782257239 trước khi `steam-monitor` cập nhật. | Đã đóng. | Không |
| #136 | `closed` (`duplicate`) | P2-Medium | Phụ thuộc bên ngoài | `manifest.opensteamtool.com` trả 403 Forbidden (server upstream). | Đã đóng (duplicate). | Không |
| #137 | `open` | P1-High | Có (xác nhận từ log) | Ở Offline Mode, game unlock không giải mã / không vào được. Xem log tại `ISSUES_SNAPSHOT.md:9485-9504`: `Hooks_Decryption` chỉ hook `ConfigStoreGetBinary` cho `DecryptionKey`, nhưng ở Offline Mode Steam gọi `CheckAppOwnership` / `GetAppData` / `nettickets` & `ConfigStore` có thể không có `PackageInfo` 0 được kích hoạt đúng hoặc PICS appinfo thiếu `bSkipFlag` (`Hooks_Misc.cpp:87-97` đã bị comment out tại dòng `112`!). | Kiểm tra lại cơ chế `GetOrAddAppData` (`bSkipFlag`) cho Offline Mode và kiểm tra `ConfigStoreGetBinary` trên dữ liệu log Offline Mode. | Không |
| #139 | `open` | P1-High | **Có (cùng gốc #120)** | Nhiều game Denuvo (cũ lẫn mới: Sonic Forces 637100, Planet Coaster 1, v.v.) lỗi `...012` (identity mismatch) dù đã có AppTicket/ETicket. Trực tiếp do `ProtectionScan.cpp:255` bỏ qua `.exe < 80MB` và thuật toán nhận diện OEP/legacy string bỏ sót như #120 (`ProtectionScan.cpp:144-240`). | Áp dụng bản vá tương tự #120 (bỏ giới hạn 80MB cho `.exe`, sửa `SectionContainingRva`, fallback `eticket` hoặc cải thiện heuristic Denuvo). | Không |
| #142 | `open` | P3-Low | Không (feature) | Đề xuất hỗ trợ Linux/Arch Linux (trùng #8/#95/#166). | Ngoài phạm vi Windows. | Không |
| #147 | `open` | P3-Low | Không (feature) | Đề xuất tùy chọn bỏ qua kết nối `api.steampowered.com` khi launch game. | Feature request. | Không |
| #149 | `open` | P2-Medium | Thiếu log | Fallout New Vegas (22380, SteamStub) không chạy — thiếu log/mô tả chi tiết kết quả ticket. | Cần kiểm tra bằng log Debug (có thể liên quan `ForgeLocalAppOwnershipTicket` từ AppID 7 khi user không có ticket AppID 7 trong ConfigStore). | Không |
| #150 | `open` | P1-High | **Có (nghi ngờ cao từ code)** | Không chơi được game Denuvo **bản quyền hợp lệ** khi cài `OpenSteamTool.dll`. Kiểm tra mã nguồn: (1) Nếu AppID có mặt trong `.lua`, `Hooks_Package.cpp:101` kiểm tra `pOwn->ExistInPackageNums > 1` — nếu tài khoản chỉ sở hữu game đó trong **1 package** (`ExistInPackageNums == 1`), `CheckAppOwnership` sẽ **ghi đè nhầm `PackageId = 0` và không gọi `MarkOwned`**, làm hỏng xác thực bản quyền thật! (2) Kể cả khi `IsOwned == true`, `DenuvoAuth.cpp:168-179` vẫn chạy cho `ctx.trackedApp` (`HasDepot(appId, false)`) và ghi đè registry `SteamID` (`DenuvoAuth.cpp:108-110`) nếu game có mặt trong `.lua`! | Trong `Hooks_Package.cpp:101`, kiểm tra gói thật (vd `pOwn->PackageId != kInjectedPackageId && pOwn->bOwnsLicense` hoặc `ExistInPackageNums >= 1` khi `PackageId != 0`) trước khi ghi đè; không kích hoạt `DenuvoAuth` cho app đã `IsOwned`. | Không |
| #151 | `open` | P1-High | Có (nhiều user xác nhận) | 3 vấn đề gộp: (1) Game Ubisoft (kể cả bản quyền, Watch Dogs 2, AC Shadows) & Monster Hunter Wilds không chạy khi có `OpenSteamTool.dll` -> nguyên nhân tiềm ẩn từ `Hooks_Package.cpp:101` (`ExistInPackageNums > 1` như #150), hoặc `VehCommon` `int3` race trên `SpawnProcess` (`VehCommon.cpp:41-71`, `Hooks_Misc.cpp:27`) khi game launcher spawn tiến trình con; (2) Workshop 0B (chưa hỗ trợ tải Workshop key `.vdf`); (3) Game 2K Denuvo lỗi E12 (liên quan `DenuvoAuth.cpp:104-111` đóng cửa sổ auth sớm ở handshake 2 như tác giả thừa nhận ở #120 comment 1 cho game 2K dùng chung 1 pipe!). | Sửa race `VehCommon` + sửa nhận diện `IsOwned` trong `Hooks_Package.cpp:101` + xem xét `DenuvoAuth` cho trường hợp pipe đơn 2K; phần Workshop thuộc feature ngoài phạm vi. | Không |
| #152 | `open` | P2-Medium | Có | Khởi chạy `steam://launch/<appid>` trễ 5–6 giây. Có 2 nguyên nhân trong code: (1) Khi khởi chạy qua URI protocol, thư mục làm việc (`CWD`) có thể khác, hoặc quá trình `CheckAppOwnership` -> `TryInitFakeLicenseOnce` -> `ProcessPendingLicenseUpdates` (`Hooks_Package.cpp:29,72`) bị gọi đồng bộ; (2) `GetCurrentDirectoryPath()` (`dllmain.cpp:17`) có thể hỏng hoàn toàn nếu Steam chưa chạy và được URI handler gọi với CWD = `System32` hoặc thư mục khác! | Dùng `GetModuleDirectory(selfModule)` thay `GetCurrentDirectoryPath()` (`BUG-007`). | Không |
| #155 | `closed` (`completed`) | P3-Low | Không (feature) | Đề xuất hỗ trợ cấu hình Auth Session Ticket (`AuthenticateUserTicket`). | Đã đóng. | Không |
| #156 | `open` | P3-Low | Không (feature) | Đề xuất tự khóa lại thành tựu sau khi lấy schema từ donor SteamID. | Feature request. | Không |
| #157 | `open` (`reopened`) | P2-Medium | Phụ thuộc bên ngoài | `Unsupported Steam Version` trên build 1766451605 / 1782866176 do thiếu TOML trên `steam-monitor`. | Dữ liệu upstream ngoài repo. | Không |
| #158 | `open` | P2-Medium | **Có (xác nhận 100% trong code)** | Không bật được `-onlinefix` trên game đã sở hữu (bản quyền). Tại `src/Hook/Hooks_Misc.cpp:31`: `if (LuaConfig::HasDepot(appId) && ...)` gọi `HasDepot` với tham số mặc định `checkOwned = true`, nên game sở hữu (`IsOwned == true`) bị bỏ qua dù có trong Lua hay không! | Sửa điều kiện tại `Hooks_Misc.cpp:31` thành `if (appId != k_uAppIdInvalid && cmdLine && HasExactFlag(cmdLine, "-onlinefix"))` (hoặc `HasDepot(appId, false)` tùy chính sách: cho phép cả game sở hữu). | Không (nhưng cần xác nhận chính sách có cho phép `-onlinefix` trên mọi game không cần `addappid` không) |
| #159 | `open` | P3-Low | Không (feature) | Yêu cầu hỗ trợ Steam Input Community Layouts cho game unlock. | Feature request. | Không |
| #160 | `open` | P2-Medium | Có (cùng gốc #124) | Khởi động máy lần đầu mở Steam phải đợi 1–2 phút game unlock mới hiện (do `RemoteToml` tải tuần tự 3 file + `TryInitFakeLicenseOnce` đợi lần gọi `CheckAppOwnership` đầu tiên + `ProcessPendingLicenseUpdates`). | Song song hóa / cache-first cho `RemoteToml::Fetch` (`dllmain.cpp:65-69`) để giảm độ trễ mạng khởi động. | Không |
| #161 | `open` | P3-Low | **Có (xác nhận trong code)** | Cảnh báo CMake `Policy CMP0218` và `cmake_minimum_required < 3.10` ở `src/cmake/Protobuf.cmake:31-35` khi build với CMake mới. | Cập nhật `src/cmake/Protobuf.cmake:31-35` dùng `cmake_policy(SET CMP0218 NEW)` nếu tồn tại hoặc bỏ đặt `CMAKE_WARN_DEPRECATED` khi không cần. | Không |
| #162 | `open` | P2-Medium | Thiếu log | Hello Kitty Island Adventure (Denuvo) không chạy — thiếu file log và Lua config. | Thiếu dữ liệu; có thể cùng nguyên nhân #120/#139. | Không |
| #163 | `closed` (`completed`) | P3-Low | Không (tài liệu) | Người dùng chưa biết cách sử dụng sau khi chép DLL. | Đã đóng. | Không |
| #164 | `open` | P2-Medium | Phụ thuộc bên ngoài | "No Internet Connection" khi tải game (cộng đồng dùng `manifest.lua` thay endpoint). | Phụ thuộc API manifest ngoài (xem #195/#197). | Không |
| #165 | `open` | P3-Low | Không (feature) | Hỏi hỗ trợ macOS (Apple Silicon). | Ngoài phạm vi Windows. | Không |
| #166 | `open` | P3-Low | Không (feature) | Yêu cầu hỗ trợ Linux (trùng #8/#95/#142). | Ngoài phạm vi Windows. | Không |
| #167 | `open` | P3-Low | Không (spam/chat) | Hỏi thăm tác giả. | Không phải bug. | Không |
| #168 | `open` | P2-Medium | Phụ thuộc bên ngoài | Ngừng hoạt động sau cập nhật Steam 1784669098 (thiếu TOML từ `steam-monitor`). | Upstream metadata ngoài repo. | Không |
| #169 | `open` | P2-Medium | Phụ thuộc bên ngoài | Lỗi kết nối mạng lấy manifest trên Steam v1784669098 / v1788652215. | Phụ thuộc upstream API / xem #195/#197. | Không |
| #171 | `open` | P2-Medium | Có thể do TOML/Defender | Báo 3 popup lỗi khi mới cài, sau đó xóa/tạo `opensteamtool.toml` hoặc tắt Defender thì hết. Lưu ý: nếu `opensteamtool.toml` có `[remote] url_template` sai mẫu sẽ tắt toàn bộ remote fetch (`RemoteToml.cpp:62-66`). | Giữ `RemoteToml.cpp` tự fallback mặc định khi `url_template` không hợp lệ thay vì tắt hẳn remote (`return {}`)? Đáng cân nhắc. | Không |
| #174 | `open` | P3-Low | Thiếu thông tin | Game tải phiên bản cũ — khả năng cao do `setManifestid` trong file Lua người dùng. | Không có bằng chứng bug code. | Không |
| #176 | `open` | P2-Medium | Phụ thuộc bên ngoài | Báo Error 86 / mất signature sau update Steam; comment xác nhận sau khi `steam-monitor` cập nhật pattern thì chạy lại bình thường. | Upstream metadata ngoài repo. | Không |
| #177 | `open` | P2-Medium | Phụ thuộc bên ngoài | Steam 1785787573 cập nhật không tải được TOML (bị chặn GitHub ở TQ, cache cũ không khớp). | Upstream metadata / mạng người dùng. | Không |
| #179 | `closed` (`completed`) | P2-Medium | Đã đóng | `-onlinefix` thấy phòng nhưng không join được (đã đóng bởi tác giả/hệ thống). | Không đủ log. | Không |
| #180 | `open` | P3-Low | Không (tài liệu) | Hỏi link tải `extract_tickets.exe` (đã có trong release v1.4.7). | Không phải bug. | Không |
| #181 | `open` | P2-Medium | Thiếu log | `-onlinefix` không mời được bạn trong game Peak qua Spacewar (480). | Giới hạn cơ chế AppID 480 của Steam matchmaking / thiếu log. | Không |
| #182 | `closed` (`completed`) | P3-Low | Thiếu thông tin | Báo "A lots of bugs" chỉ kèm ảnh, thiếu log. | Đã đóng. | Không |
| #185 | `open` | P3-Low | Không (feature) | Đề xuất tùy chỉnh AppID khác 480 cho `-onlinefix <appid>`. | Feature request (có breaking change/thiết kế mới). | Có |
| #186 | `open` | P3-Low | Không (release) | Yêu cầu tạo bản Release mới chứa `CloudRedirect` đã merge trên `main`. | Quy trình phát hành, không phải bug code. | Không |
| #187 | `closed` (`completed`) | P3-Low | Không | Hỏi về trang `drm.steam.run` của SteamTools. | Không phải bug. | Không |
| #188 | `open` | P3-Low | Không (feature) | Đề xuất IPC/CLI tự động cài game không hiện dialog chọn ổ đĩa. | Feature request. | Không |
| #189 | `open` | P2-Medium | Phụ thuộc bên ngoài | `steamclient64.dll` cập nhật chưa có signature trên `steam-monitor`. | Upstream metadata ngoài repo. | Không |
| #190 | `open` | P3-Low | Không (feature) | Đề xuất hỗ trợ thêm ID cho Inventory/MTX/Subs trong manifest. | Feature request. | Không |
| #194 | `open` | P2-Medium | Phụ thuộc bên ngoài | Hỏi vì sao API tự động manifest bị chặn sau update Steam 09/09/2026 (Valve chặn request code ẩn danh). | Dịch vụ API ngoài repo. | Không |
| #195 | `open` | P1-High | Phụ thuộc bên ngoài | "No Internet Connection" hàng loạt sau bản Steam 1788652215 (09/09/2026) do Valve chặn cấp `manifest_request_code` ẩn danh ở `manifest.opensteamtool.com` / `wudrm` / `steamrun` (`ManifestClient.cpp:51-55`). | Giao thức Steam phía server thay đổi; cần API bên ngoài mới hoặc người dùng cung cấp qua `manifest.lua`. | Không |
| #197 | `open` | P1-High | Phụ thuộc bên ngoài | Chi tiết log lỗi `Access Denied` khi gọi `GetManifestRequestCode` cho 4 GID trên build 1788652215 (`ManifestClient.cpp:51-55`). | Cùng nguyên nhân với #195 (Valve khóa anonymous manifest request code trên server). | Không |
| #198 | `open` | P2-Medium | Phụ thuộc bên ngoài | `steamui.dll` không load được pattern do mạng/upstream trên build 10.98.63.35. | Upstream metadata / mạng. | Không |
| #202 | `closed` (`completed`) | P3-Low | Không | Hỏi tải game macOS bằng Steam console trên Windows. | Không phải bug OST. | Không |
| #205 | `open` | P2-Medium | Phụ thuộc bên ngoài | Thiếu pattern cho build 1788652215 trên `OpenSteam001/steam-monitor`. | Upstream metadata ngoài repo. | Không |
| #208 | `open` | P2-Medium | Phụ thuộc bên ngoài | Pattern cho Steam update 2026-10-14 (build 1791918634). | Upstream metadata ngoài repo. | Không |
| #209 | `closed` (`completed`) | P2-Medium | Phụ thuộc bên ngoài | Trùng #208 (pattern build 1791918634). | Đã đóng. | Không |
| #210 | `open` | P2-Medium | Phụ thuộc bên ngoài | Trùng #205 (build 1788652215 thiếu metadata). | Upstream metadata ngoài repo. | Không |
| #213 | `open` | P2-Medium | Phụ thuộc bên ngoài | Trùng #208 (build 1791918634 thiếu metadata). | Upstream metadata ngoài repo. | Không |
| #214 | `open` | P2-Medium | Phụ thuộc bên ngoài | `Unsupported Steam Version` cho `steamui.dll` trên build 1791918634. | Upstream metadata ngoài repo. | Không |
| #215 | `open` | P3-Low | Không | Chia sẻ mẹo xóa thư mục `package` khi Steam bị fatal error. | Không phải bug OST. | Không |
| #216 | `open` | P2-Medium | Phụ thuộc bên ngoài | `signature file not found for steamclient64.dll` trên build 1791918634. | Upstream metadata ngoài repo. | Không |
| #219 | `open` | P2-Medium | Phụ thuộc bên ngoài | Thiếu TOML trên `steam-monitor` cho build 1792618285. | Upstream metadata ngoài repo. | Không |
| #220 | `open` | P2-Medium | Phụ thuộc bên ngoài | Trùng #208/#214 (build 1791918634 thiếu pattern/IPC). | Upstream metadata ngoài repo. | Không |
| #222 | `open` | P3-Low | Không | Windows Defender báo nhận nhầm (false positive) `Trojan:Win32/Suschil!rfn` trên file zip phát hành sẵn (do kỹ thuật DLL hijack + Detours). | Không phải bug mã nguồn. | Không |
| #223 | `open` | P2-Medium | Phụ thuộc bên ngoài | `IPC spec file not found` trên Steam build 1792618285. | Upstream metadata ngoài repo. | Không |
| #224 | `open` | P2-Medium | Phụ thuộc bên ngoài | Thiếu signature trên build 1793235415 / 1794424036. | Upstream metadata ngoài repo. | Không |
| #225 | `open` | P2-Medium | Thiếu log | Không mở được Aion 2 (cũng trên build 1792618285 thiếu IPC spec). | Upstream metadata / game launcher riêng. | Không |
| #226 | `open` | P2-Medium | Phụ thuộc bên ngoài | Trùng #223 (`Unsupported Steam Version` / `IPC spec missing` build 1792618285). | Upstream metadata ngoài repo. | Không |
| #227 | `open` | P3-Low | Phụ thuộc bên ngoài | Đóng góp hướng dẫn/dữ liệu IPC spec cho build 1792618285 vì `steam-monitor` ngừng cập nhật 2 tháng. | Repo metadata ngoài (`steam-monitor`). | Không |
| #228 | `open` | P2-Medium | Phụ thuộc bên ngoài | Thiếu signature cho build 1794013917. | Upstream metadata ngoài repo. | Không |
| #229 | `open` | P2-Medium | Phụ thuộc bên ngoài | Trùng #223 (IPC spec thiếu cho build 1792618285). | Upstream metadata ngoài repo. | Không |
| #232 | `open` | P2-Medium | Phụ thuộc bên ngoài | Thiếu signature `steamui.dll` cho build 1792618285. | Upstream metadata ngoài repo. | Không |
| #237 | `open` | P1-High | Phụ thuộc Steam mới | Trên Steam build 1794424036 (11/2026), mọi game unlock hiển thị dung lượng 0 bytes khi cài (trừ khi thêm 1 game free vào tài khoản để kích hoạt refresh). Nhiều khả năng do Steam cập nhật cấu trúc `CNetPacket`/`PackageInfo`/`BuildDepotDependency` hoặc thiếu pattern trên `steam-monitor` cho build này (như comment #243 chỉ ra `CNetPacket` layout mới ở PR #212 và `BuildSpawnEnvBlock` 6 tham số). | Cần kiểm tra ABI `Structs.h` (`CNetPacket`, `PackageInfo`, `DepotEntry`) trên Steam build 1794424036+ (không có binary Steam mới trong sandbox để RE). | Có thể |
| #238 | `open` | P2-Medium | Phụ thuộc bên ngoài | Trùng #223/#226 (IPC spec missing). | Upstream metadata ngoài repo. | Không |
| #239 | `open` | P2-Medium | Phụ thuộc bên ngoài | Thiếu IPC spec & signature trên build 1794536281. | Upstream metadata ngoài repo. | Không |
| #240 | `closed` (`completed`) | P2-Medium | Phụ thuộc Steam mới | Thành tựu không hiện và size 0B trên build 1794536281 (trùng #237/#239). | Đã đóng. | Không |
| #241 | `open` | P2-Medium | Phụ thuộc bên ngoài | Trùng #239 (Missing Signatures trên build 1794536281). | Upstream metadata ngoài repo. | Không |
| #242 | `open` | P1-High | **Có (xác nhận 100% trong code)** | Khi dùng `-onlinefix`, game lưu/đọc Steam Cloud vào `userdata\<uid>\480\remote\` thay vì `userdata\<uid>\<realAppId>\remote\`, làm mất hoặc ghi đè save thật! Nguyên nhân: `Hooks_Misc.cpp:34` đổi `pGameID` sang `480` nên mọi lời gọi IPC `IClientRemoteStorage` của game gửi `appId = 480`, trong khi `Hooks_IPC.cpp` chưa chặn/đổi `IClientRemoteStorage` về `realAppId`. | Thêm logic chuyển hướng `IClientRemoteStorage` `480 -> realAppId` trong `Hooks_IPC.cpp` (kiểm tra `EIPCInterface::IClientRemoteStorage` đã có trong `IPCMessages.steamd:30`), kết hợp hàm `GetOnlineFixRealAppId()` an toàn luồng từ `Hooks_Misc`. | Không |
| #243 | `open` | P2-Medium | Phụ thuộc bên ngoài | Thiếu signature trên build 1794536281 (kèm phân tích thay đổi `CNetPacket` và `BuildSpawnEnvBlock` 6-arg ở bản Steam mới). | Upstream metadata + theo dõi ABI Steam mới (`BuildSpawnEnvBlockV2` / `CNetPacket`). | Có thể |
| #244 | `open` | P3-Low | Không rõ / có thể là Steam behavior | Chọn experimental branch trong Properties -> Game Versions bị quay về Default sau khi restart Steam (chưa rõ do `Hooks_Manifest`/`Hooks_Package` hay Steam không lưu config cho appid từ package 0). | Cần kiểm tra bằng Debug log trên Steam thật. | Không |

*(Tổng cộng: **166/166 issues** đã được đối chiếu đầy đủ: #1–#10, #11–#21, #23–#25, #27–#29, #32–#35, #37–#39, #41–#42, #44–#50, #52–#53, #56, #62–#63, #67–#70, #72–#73, #76–#79, #81–#83, #85, #87–#91, #94–#96, #99–#104, #106–#107, #111–#116, #118–#120, #122–#124, #127, #129, #132–#137, #139, #142, #147, #149–#152, #155–#169, #171, #174, #176–#177, #179–#182, #185–#190, #194–#195, #197–#198, #202, #205, #208–#210, #213–#216, #219–#220, #222–#229, #232, #237–#244).*

---

## 4. Danh sách toàn bộ lỗi phát hiện thêm trong code (và các lỗi còn tồn đọng)

### Nhóm `P0-Critical` (Crash, Deadlock, Hỏng bộ nhớ / Bảo mật nghiêm trọng)

- **`BUG-001` (`P0-Critical`) — Loader-Lock Deadlock & Race Condition khi unload DLL (`DLL_PROCESS_DETACH`)**
  - **Vị trí:** `src/dllmain.cpp:93-114`, `src/Utils/Config/ConfigFileWatcher.cpp:144-150`, `src/Utils/Config/LuaFileWatcher.cpp:213-219`, `src/Utils/CloudRedirect/CloudRedirectHost.cpp:214-219`
  - **Điều kiện kích hoạt:** Thoát Steam hoặc gọi `FreeLibrary` (nhất là khi `InitThread` chưa chạy xong, hoặc khi tiến trình đang kết thúc với `pvReserved != nullptr`).
  - **Tác động:** Treo/deadlock toàn tiến trình Steam dưới Loader Lock (`g_watcherThread.join()` chờ luồng watcher vốn cần loader lock để thoát hoặc `spdlog` lock), hoặc race điều kiện giữa `InitThread` đang `Install()` và `CoreUnhook()` đang `Detach()`.
  - **Nguyên nhân gốc:** `DLL_PROCESS_DETACH` không kiểm tra `pvReserved != nullptr`, không chờ/hủy `InitThread`, và gọi `std::thread::join()` + `std::lock_guard<std::mutex>` + `LOG_INFO` ngay trong `DllMain`.
  - **Mẫu tương tự:** `Hooks_NetPacket.cpp:520-558` (`std::async` có thể tiếp tục chạy sau `DLL_PROCESS_DETACH`).
  - **Phương án sửa tối giản:** Trong `DLL_PROCESS_DETACH`, nếu `pvReserved != nullptr` thì đặt cờ atomic shutdown và `return TRUE` ngay (không `join()`, không lock, không `LOG_*`). Khi `pvReserved == nullptr`, đồng bộ cờ hủy với `InitThread` và hủy handle watch trước khi unhook.

- **`BUG-002` (`P0-Critical`) — Data Race nghiêm trọng trên `LuaConfig` và `lua_State* g_lua_state`**
  - **Vị trí:** `src/Utils/Config/LuaConfig.cpp:22-47,121-152,213-233,316-323,466-837`
  - **Điều kiện kích hoạt:** Khi `LuaFileWatcher::WatcherThread` hoặc `ConfigFileWatcher::WatcherThread` gọi `ParseFile`/`UnloadFile`/`ReloadDirectories` đồng thời với bất kỳ hook thread nào gọi `HasDepot`, `GetDecryptionKey`, `GetAccessToken`, `GetManifestOverrides`, `CallManifestFetchCode[_ex]`, `MarkOwned`.
  - **Tác động:** Hỏng cấu trúc nội bộ `std::unordered_map` / `std::unordered_set`, hỏng stack `lua_State*` (Lua không thread-safe), gây crash ngẫu nhiên (nhất là khi thêm/xóa nhiều file `.lua` — liên quan #69/#89).
  - **Nguyên nhân gốc:** Toàn bộ biến trạng thái và `g_lua_state` không có mutex; `GetManifestOverrides()` (`LuaConfig.cpp:526-528`) trả về `const&` trực tiếp tới map mutable.
  - **Phương án sửa tối giản:** Thêm `std::recursive_mutex` (hoặc `std::shared_mutex` + mutex riêng cho `g_lua_state`) bảo vệ mọi hàm public/internal trong `LuaConfig`; đổi `GetManifestOverrides()` trả về bản sao theo giá trị (`std::unordered_map<uint64_t, ManifestOverride>`).

- **`BUG-003` (`P0-Critical`) — Data Race trên toàn bộ buffer/pool/state toàn cục trong `Hooks_NetPacket.cpp`**
  - **Vị trí:** `src/Hook/Hooks_NetPacket.cpp:29-48,85-124,212,247,282-288,609-628,749-882,1282-1354`
  - **Điều kiện kích hoạt:** Steam gửi và nhận gói tin trên nhiều thread mạng khác nhau, hoặc `oRecvPkt` gọi đệ quy khi giải nén `k_EMsgMulti`.
  - **Tác động:** Ghi đè chéo `g_NewBody`, `g_NewHdr`, `g_SendNewBody`, cờ `g_NeedReplace*`/`g_SuppressSend`, chỉ số ring-buffer `g_RecvPacketPoolIdx`/`g_SendPacketPoolIdx`, `g_JobIdToAppId`, và `g_InjectPkt`/`g_RPKvsByAppId`, gây gửi/nhận sai protobuf hoặc crash.
  - **Nguyên nhân gốc:** Dùng biến global dùng chung thay vì biến cục bộ/`thread_local` + mutex cho các cấu trúc chia sẻ cross-thread (`g_JobIdToAppId`, `RichPresence`, pool).
  - **Phương án sửa tối giản:** Chuyển `g_NewBody`/`g_NewHdr`/`g_SendNewBody` và cờ replace/suppress thành struct cục bộ truyền theo lời gọi (hoặc `thread_local`); bọc `g_RecvPacketPool`/`g_SendPacketPool`, `g_JobIdToAppId` (kèm TTL prune), và `Hooks_NetPacket_RichPresence` state bằng mutex.

- **`BUG-004` (`P0-Critical`) — Null-pointer dereference & Ngoại lệ C++ không bắt qua C ABI trong `Hooks_Decryption.cpp`**
  - **Vị trí:** `src/Hook/Hooks_Decryption.cpp:16-34`
  - **Điều kiện kích hoạt:** Steam gọi `ConfigStoreGetBinary(..., KeyName, ...)` với `KeyName == nullptr`, hoặc `KeyName` có dạng `"\DecryptionKey"` (`last == 0`), hoặc phần trước `\DecryptionKey` không phải số nguyên hợp lệ (vd `"foo\\bar\\DecryptionKey"`), hoặc có ký tự nối sau `"\\DecryptionKeyX"`.
  - **Tác động:** `std::string(nullptr)` -> UB/crash; `last - 1` -> underflow `size_t::max`; `std::stoul` ném `std::invalid_argument`/`std::out_of_range` không có `try/catch` thoát qua hook `__fastcall` làm **`std::terminate()` sập Steam**.
  - **Phương án sửa tối giản:** Kiểm tra `if (KeyName)` trước khi tạo `std::string_view`; dùng `ends_with("\\DecryptionKey")` (kiểm tra `last > 0`); thay `std::stoul` bằng `OSTPlatform::Numbers::ParseUInt32`.

- **`BUG-005` (`P0-Critical`) — Nạp DLL & Khởi tạo XInput không đồng bộ dưới Loader Lock trong proxy DLLs**
  - **Vị trí:** `src/dwmapi/dwmapi.cpp:115-126,136`, `src/xinput1_4/xinput1_4.cpp:35-61,66-119,137-138`
  - **Điều kiện kích hoạt:** `DllMain(DLL_PROCESS_ATTACH)` của `dwmapi.dll`/`xinput1_4.dll` gọi trực tiếp `LoadLibraryA("OpenSteamTool.dll")` (và `LoadRealXInput()` gọi `LoadLibraryA`), hoặc hai thread game/Steam cùng gọi `XInputGetState` lần đầu khi `g_hRealXInput` đang được gán dở.
  - **Tác động:** Nếu `OpenSteamTool.dll` nằm ở CWD khác hay bị lỗi phụ thuộc, hoặc nhiều thread đua nhau trong `LoadRealXInput()` (`g_hRealXInput = LoadLibraryA(...)` gán trước khi các con trỏ `o_XInput*` được gán ở dòng 45-59!), thread khác thấy `g_hRealXInput != nullptr` nhưng `o_XInputGetState == nullptr` -> trả về `ERROR_DEVICE_NOT_CONNECTED` giả (lỗi tay cầm) hoặc crash khi load lồng nhau dưới loader lock.
  - **Phương án sửa tối giản:** Trong `xinput1_4.cpp`, dùng `std::call_once` cho `LoadRealXInput()`; trong cả `dwmapi.cpp` và `xinput1_4.cpp`, tìm đường dẫn `OpenSteamTool.dll` theo thư mục của chính module (`GetModuleFileNameW` trên `hModule`) bằng `LoadLibraryW` (nhưng tránh dùng `std::string` không cần thiết). *(Lưu ý: `OpenSteamTool.dll` `DllMain` đã spawn worker thread ngay nên an toàn hơn, nhưng việc gọi `LoadLibrary` theo đường dẫn đầy đủ giúp không phụ thuộc CWD).*

- **`BUG-006` (`P0-Critical`) — Tắt xác thực TLS & thiếu SHA-256 khi tải Lua 5.5.0 trong CMake**
  - **Vị trí:** `src/cmake/Lua.cmake:14`, `src/cmake/Detours.cmake:13`
  - **Điều kiện kích hoạt:** Lần đầu chạy CMake configure khi `.deps/lua-src` chưa tồn tại.
  - **Tác động:** `TLS_VERIFY OFF` không có `URL_HASH` cho phép tấn công MITM chèn mã độc vào `lua-5.5.0.tar.gz` trong quá trình build. `Detours.cmake` dùng `GIT_TAG main` có thể kéo code thay đổi bất ngờ.
  - **Phương án sửa tối giản:** Bỏ `TLS_VERIFY OFF` và thêm `URL_HASH SHA256=...` chính thức của `lua-5.5.0.tar.gz` (nếu có thể xác minh hash chuẩn, hoặc bật `TLS_VERIFY ON`); ghim commit SHA cụ thể cho `Detours` nếu phù hợp.

---

### Nhóm `P1-High` (Crash tiềm ẩn, Hỏng dữ liệu/trạng thái, Sai nghiệp vụ chính)

- **`BUG-007` (`P1-High`) — Dùng `GetCurrentDirectoryPath()` làm Steam Install Path & giới hạn `MAX_PATH = 260` + lệch UTF-8/ACP**
  - **Vị trí:** `src/dllmain.cpp:17,21-26`, `src/dllmain.h:30-37`, `src/Utils/Config/Config.cpp:84,98`, `src/Utils/Config/LuaConfig.cpp:687-696,709-712`, `src/Utils/SteamMetadata/RemoteToml.cpp:92-95,133,149,155`, `src/Utils/Logging/Log.cpp:29-30`
  - **Điều kiện kích hoạt:** Mở Steam qua shortcut có Working Directory khác thư mục Steam, mở qua `steam://launch/...` (#152), hoặc cài Steam ở đường dẫn dài > 260 ký tự / chứa ký tự Unicode (tiếng Trung, Việt, Nga...).
  - **Tác động:** Không tìm thấy `steamclient64.dll` / `steamui.dll` / `config/lua` / `opensteamtool.toml`; ghi/đọc sai đường dẫn do truyền `std::string` UTF-8 thẳng vào `std::filesystem::path(const std::string&)` (coi là ACP trên Windows) và `sprintf_s(..., 260, ...)`.
  - **Phương án sửa tối giản:** Lấy `steamInstallPath` từ `OSTPlatform::DynamicLibrary::GetModuleDirectory(selfModule)` (thay vì `GetCurrentDirectoryPath()`), thay buffer `char[260]` bằng `std::string`/`std::filesystem::path`, và dùng `Encoding::Utf8ToWide` mỗi khi tạo `std::filesystem::path` từ `std::string` UTF-8 (nhất quán với `Injection.cpp:32-36` và `DirectoryWatch.cpp:65`).

- **`BUG-008` (`P1-High`) — `Hooks_Misc::OnSpawnProcessHit`: Null dereference `pGameID`, race trên `g_OnlineFixRealAppId`, bắt nhầm substring `-onlinefix`, và không reset trạng thái**
  - **Vị trí:** `src/Hook/Hooks_Misc.cpp:17,26-39,139-142`
  - **Điều kiện kích hoạt:** `SpawnProcess` được gọi với `pGameID == nullptr`, hoặc tham số dòng lệnh chứa `-onlinefix2` / `--onlinefix`, hoặc game `-onlinefix` thoát rồi chơi Spacewar (480) thật, hoặc 2 thread truy cập `g_OnlineFixRealAppId` cùng lúc.
  - **Tác động:** Crash trong VEH nếu `pGameID == nullptr`; kích hoạt nhầm OnlineFix trên flag khác; race condition `g_OnlineFixRealAppId`; `g_GameNameCache` (`Hooks_Misc.cpp:18,158-180`) cũng không có mutex.
  - **Phương án sửa tối giản:** Kiểm tra `if (!pGameID) return;`; dùng khớp token chính xác `HasExactFlag(cmdLine, "-onlinefix")`; đổi `g_OnlineFixRealAppId` thành `std::atomic<AppId_t>`; bảo vệ `g_GameNameCache` bằng `std::mutex`.

- **`BUG-009` (`P1-High`) — `Hooks_NetPacket_UserStats::HandleRecv_GetUserStatsResponse` ghi đè `const pBody` và ép `eresult = OK` cho MỌI app (kể cả app chưa cấu hình)**
  - **Vị trí:** `src/Hook/Hooks_NetPacket.cpp:291-317`
  - **Điều kiện kích hoạt:** Bất kỳ phản hồi `Player.GetUserStats#1` (eMsg 147) nào đi qua `RecvPkt` — kể cả game sở hữu thật hoặc game thất bại/không khớp `g_JobIdToAppId`.
  - **Tác động:** (1) `hdrMsg.set_eresult(k_EResultOK)` và `g_NeedReplaceHdr = true` xảy ra **trước** kiểm tra `if (!hasAppId || !LuaConfig::HasDepot(appId))` ở dòng 306, làm biến mọi lỗi thành công giả trên các game không unlock! (2) `resp.SerializeToArray(const_cast<uint8*>(pBody), cbBody)` ghi trực tiếp vào buffer `const` của Steam (chính là BUG-02 của Issue #41 còn sót).
  - **Phương án sửa tối giản:** Di chuyển kiểm tra `hasAppId && LuaConfig::HasDepot(appId)` lên đầu hàm trước khi sửa `hdrMsg`, và serialize `resp` vào buffer mới (`NewBody`) thay vì `const_cast<uint8*>(pBody)`.

- **`BUG-010` (`P1-High`) — `VehCommon` & `Trap`: Không an toàn đa luồng, gọi `spdlog` trong VEH, và hỏng persistent `int3` nếu lệnh đầu là jump/call/ret**
  - **Vị trí:** `src/OSTPlatform/Windows/Trap.cpp:10-54,125-159`, `src/Utils/HookSupport/VehCommon.h:25-28,96-99`, `src/Utils/HookSupport/VehCommon.cpp:6,31-80`
  - **Điều kiện kích hoạt:** Hai luồng cùng chạm persistent `int3` (`SpawnProcess`), hoặc `AddVectoredHandler` / `Arm` / `DisarmAll` chạy đồng thời với ngoại lệ, hoặc một hàm được hook persistent có lệnh máy đầu tiên là `jmp`/`call`/`ret` (RIP nhảy ra ngoài `[target, target+15]`), hoặc `VehThunk` ghi log `spdlog` khi một thread khác đang giữ heap lock / logger lock.
  - **Tác động:** Thread B bỏ lỡ hook trong lúc Thread A đang single-step; `IsPostInt3Step` trượt khi lệnh đầu là branch dẫn tới `EXCEPTION_SINGLE_STEP` không được xử lý và crash tiến trình; deadlock hiếm gặp do `spdlog` trong VEH.
  - **Phương án sửa tối giản:** Thêm khóa/snapshot an toàn cho `g_sites` (hoặc atomic/SRWLOCK không cấp phát heap trong VEH), bỏ `OSTP_LOG_TRACE` nóng trong `VehThunk`, và lưu `threadId` đang single-step (hoặc ghi nhận trạng thái bước đơn) thay vì chỉ kiểm tra `rip` trong `(target, target+15]`.

- **`BUG-011` (`P1-High`) — `Hooks_Package`: Thiếu đồng bộ trên `g_pInjectedPackageInfo->AppIdVec`, mất thay đổi khi init muộn, và nhận diện nhầm app bản quyền có 1 package**
  - **Vị trí:** `src/Hook/Hooks_Package.cpp:15-18,76-88,91-115,137-204`
  - **Điều kiện kích hoạt:** (1) Người dùng sửa/xóa `.lua` (watcher thread gọi `NotifyLicenseChanged` sửa `pPkg->AppIdVec`) trong khi Steam main thread gọi `CheckAppOwnership` / `InitFakeLicenseOnce` / duyệt `AppIdVec`; (2) Hot-reload xảy ra trước khi `g_pInjectedPackageInfo` được capture (`NotifyLicenseChanged` return sớm sau khi `TakePendingRemovals()`/`TakePendingAdditions()` đã xóa sạch hàng đợi!); (3) Game bản quyền hợp lệ có mặt trong Lua nhưng tài khoản chỉ có `ExistInPackageNums <= 1` (`Hooks_Package.cpp:101`).
  - **Tác động:** Crash/corrupt `CUtlVector` của Steam; mất cập nhật thư viện nếu sửa Lua ngay lúc mới mở Steam; xung đột với game bản quyền (#150/#151).
  - **Phương án sửa tối giản:** Thêm mutex bảo vệ state trong `Hooks_Package`; chỉ gọi `TakePending*` khi `g_pInjectedPackageInfo` đã sẵn sàng (hoặc đồng bộ lại toàn bộ `GetAllDepotIds()` lúc `InitFakeLicenseOnce`); trong `CheckAppOwnership`, kiểm tra `result && pOwn->PackageId != kInjectedPackageId && pOwn->bOwnsLicense` (hoặc `ExistInPackageNums > 1` khi Package 0 đã tiêm).

- **`BUG-012` (`P1-High`) — `Hooks_NetPacket`: Thiếu kiểm tra kích thước buffer trước `SerializeToArray`, thiếu null check `pPacket`, và `g_JobIdToAppId` leak + race**
  - **Vị trí:** `src/Hook/Hooks_NetPacket.cpp:212,247,254-255,282-288,349-350,1332`
  - **Điều kiện kích hoạt:** Gói `GetUserStats` / `ClientGetUserStats` > `kMaxBodySize` (65536), gói tin nhận về `pPacket == nullptr`, hoặc server không trả lời `Player.GetUserStats#1`.
  - **Tác động:** Buffer overflow khi `SerializeToArray`; crash nếu `pPacket == nullptr`; leak `g_JobIdToAppId` và data race giữa send/recv threads.
  - **Phương án sửa tối giản:** Thêm kiểm tra `> kMaxBodySize`, kiểm tra `if (!pPacket) return oRecvPkt(pThis, pPacket);`, thêm mutex + TTL cleanup cho `g_JobIdToAppId`.

- **`BUG-013` (`P1-High`) — `RemoteToml`: Ghi đè local cache hợp lệ bằng phản hồi HTTP 200 hỏng và ghi file không atomic**
  - **Vị trí:** `src/Utils/SteamMetadata/RemoteToml.cpp:132-145`
  - **Điều kiện kích hoạt:** Captive portal (Wi-Fi công cộng/DNS hijack) hoặc mirror trả HTTP 200 với trang HTML lỗi hoặc TOML bị cắt cụt/rỗng bảng.
  - **Tác động:** Ghi đè xóa mất bản cache `.toml` đang hoạt động tốt trước đó; ngoài ra ghi trực tiếp bằng `std::ofstream` không atomic dễ hỏng file nếu crash giữa chừng.
  - **Phương án sửa tối giản:** Thêm bước validate (hoặc giao callback kiểm tra TOML hợp lệ/không rỗng) trước khi ghi cache, và ghi qua file tạm `.tmp` rồi `rename` atomic.

- **`BUG-014` (`P1-High`) — `RemoteProcess::InjectLibrary`: Use-after-free bộ nhớ tiến trình game khi `WaitForSingleObject` timeout**
  - **Vị trí:** `src/OSTPlatform/Windows/RemoteProcess.cpp:225-264`
  - **Điều kiện kích hoạt:** `LoadLibraryW` trong tiến trình game mất quá 10 giây (`kRemoteLoadTimeoutMs = 10000`, ví dụ DLL hook có `DllMain` nặng hoặc game đang tạm dừng).
  - **Tác động:** `WaitForSingleObject` trả về `WAIT_TIMEOUT`, hàm return sớm kích hoạt `ScopeExit` gọi `VirtualFreeEx(..., MEM_RELEASE)` giải phóng `remotePath` **trong khi remote thread trong game vẫn đang đọc chuỗi đường dẫn đó** -> Access Violation / crash game!
  - **Phương án sửa tối giản:** Chỉ gọi `VirtualFreeEx` khi thread đã kết thúc (`WAIT_OBJECT_0`) hoặc `CreateRemoteThread`/`WriteProcessMemory` thất bại; nếu `WAIT_TIMEOUT`, cố tình giữ trang nhớ (1 page nhỏ) để tránh làm crash game.

- **`BUG-015` (`P1-High`) — `Hooks_IPC_ISteamUser::HandlerPost_IClientUser_GetEncryptedAppTicket`: Tính sai `newCapacity` và `m_Put` trên `CUtlBuffer`**
  - **Vị trí:** `src/Hook/Hooks_IPC_ISteamUser.cpp:108-120`, `src/Hook/Hooks_Misc.cpp:144-155`
  - **Điều kiện kích hoạt:** Khi Steam trả về buffer `pWrite` có `Capacity()` lớn hơn `m_Put` (rất phổ biến vì `CUtlBuffer` cấp phát theo bội số grow) khi `GetEncryptedAppTicket` thất bại (size ban đầu nhỏ).
  - **Tác động:** `newCapacity = pWrite->Capacity() + ticketSize` và `EnsureBufferCapacity(..., true)` gán `m_Put = newCapacity`, làm `pWrite->m_Put` bị phình to hơn kích thước thông điệp thực tế (`sizeof(IPCResponseHeader) + sizeof(bool) + sizeof(uint32) + ticketSize`), gửi thêm rác cuối buffer IPC cho game.
  - **Phương án sửa tối giản:** Tính `neededPut = sizeof(IPCMessages::detail::IPCResponseHeaderLayout) + sizeof(bool) + sizeof(uint32) + ticketSize` (hoặc kích thước tối thiểu của `GetEncryptedAppTicketResp`) và đặt `m_Put = neededPut` sau `EnsureBufferCapacity`.

- **`BUG-016` (`P1-High`) — `Hooks_Manifest::BuildDepotDependency` bỏ qua `pSharedDepotInfo`**
  - **Vị trí:** `src/Hook/Hooks_Manifest.cpp:48-62`
  - **Điều kiện kích hoạt:** Game sử dụng `sharedinstall` / `depotfromapp` (depot nằm trong `pSharedDepotInfo` thay vì `pDepotInfo`) nhưng người dùng cấu hình `setManifestid(...)`.
  - **Tác động:** Manifest GID/size của shared depot không được ghi đè.
  - **Phương án sửa tối giản:** Áp dụng vòng lặp patch lên cả `pDepotInfo` và `pSharedDepotInfo` qua một helper dùng chung.

- **`BUG-017` (`P1-High`) — `LuaConfig`: `LuaHeadersToWstr` crash trên giá trị/key không phải chuỗi, `lua_http_get`/`post` cắt cụt byte NUL, `ParseFile` nuốt lỗi cú pháp & hỏng với BOM**
  - **Vị trí:** `src/Utils/Config/LuaConfig.cpp:107-119,127,145,209-212,344-353,378-387,457-463,632-669,695,735-760`
  - **Điều kiện kích hoạt:**
    1. Gọi `http_get(url, { [1] = 123 })` hoặc `{ flag = true }` -> `lua_tostring` trả `nullptr` -> `std::string(nullptr)` crash!
    2. HTTP response chứa `\0` -> `lua_pushstring` cắt cụt tại byte 0.
    3. File `.lua` có UTF-8 BOM hoặc lỗi cú pháp ở dòng 2 của block `function ... end` -> vòng `getline` + `luaL_loadstring` kẹt ở `LUA_ERRSYNTAX` đến hết file, bỏ qua mọi dòng hợp lệ phía sau và chỉ báo `"incomplete statement at end of file"`.
    4. Xóa 1 trong 2 file `.lua` chia sẻ cùng `DepotId`: key của file bị xóa vẫn còn trong `DepotKeySet`; `AccessTokenSet`/`StatSteamIdSet`/`PinnedApps` không bao giờ được gỡ khi `UnloadFile`; `addappid` / `setAppTicket` / `setETicket` không kiểm tra ký tự hex hợp lệ (`0-9a-fA-F`) hay độ dài chẵn; file `.LUA` viết hoa bị `CollectLuaFiles` bỏ qua.
  - **Phương án sửa tối giản:** Dùng `lua_isstring` + `lua_tolstring` an toàn trong `LuaHeadersToWstr` (bảo toàn khóa kiểu số bằng `lua_type == LUA_TSTRING`); dùng `lua_pushlstring`; đọc toàn bộ file (loại BOM nếu có) và `luaL_loadbufferx` một lần (hoặc tách câu lệnh an toàn, ưu tiên giữ khả năng báo lỗi theo dòng mà không nuốt phần còn lại nếu có thể — thực tế `luaL_loadbufferx` toàn file đúng chuẩn Lua và báo rõ `file:line: msg` ngay cả lỗi trong hàm!); kiểm tra hex nghiêm ngặt; theo dõi per-file đầy đủ cho key/token/stat; so sánh `.extension()` không phân biệt hoa thường; reset `g_hasManifestCodeFuncEx = false` trong `Cleanup()`.

---

### Nhóm `P2-Medium` (Logic biên, Tài nguyên, Độ tin cậy vừa)

- **`BUG-018` (`P2-Medium`) — `Hooks_SteamUI`: So sánh `AppStateFlags == k_EAppStateUninstalled` thay vì bitmask**
  - **Vị trí:** `src/Hook/Hooks_SteamUI.cpp:78-82`
  - **Điều kiện kích hoạt:** App có nhiều cờ trạng thái kết hợp trong `AppStateFlags` (là bitmask `EAppState` ở `Enums.h:1659-1689`) hoặc đang cài đặt (`OwnershipFlags` bị xóa kể cả khi app đang cài).
  - **Tác động:** `g_removedAppIds` có thể không được thêm đúng khi gỡ `.lua`, hoặc xóa nhầm `OwnershipFlags` của app đang cài dở.
  - **Phương án sửa tối giản:** Kiểm tra `(pApp->AppStateFlags & k_EAppStateUninstalled) != 0` và chỉ xóa `OwnershipFlags` / thêm `g_removedAppIds` đúng theo điều kiện chưa cài đặt.

- **`BUG-019` (`P2-Medium`) — `StatsClient::ParseSteamId` & `ManifestClient::ParsePlainUint`: Xử lý khoảng trắng/rác không nhất quán**
  - **Vị trí:** `src/Utils/SteamMetadata/StatsClient.cpp:20-25`, `src/Utils/SteamMetadata/ManifestClient.cpp:17-33`
  - **Điều kiện kích hoạt:** API `stats.opensteamtool.com/{appid}` trả về `"76561198028121353\n"` (có `\n` / khoảng trắng cuối), hoặc manifest API trả `" 12345"` / `"12345abc"`.
  - **Tác động:** `StatsClient` từ chối kết quả hợp lệ từ server do `Numbers::ParseUInt64` không trim `\r\n`/space; `ManifestClient::ParsePlainUint` chấp nhận `"123abc"` thành `123` hoặc lỗi với khoảng trắng đầu.
  - **Phương án sửa tối giản:** Trim whitespace đầu/cuối trước khi parse bằng `Numbers::ParseUInt64`.

- **`BUG-020` (`P2-Medium`) — `ConfigFileWatcher` & `LuaFileWatcher`: Busy-spin 100% CPU khi `WaitAny` trả `Failed`, không reset `g_running` khi mở watch thất bại, và lỗi đường dẫn `/` vs `\\`**
  - **Vị trí:** `src/Utils/Config/ConfigFileWatcher.cpp:87-93,106-112`, `src/Utils/Config/LuaFileWatcher.cpp:94,149-152,164-172`
  - **Điều kiện kích hoạt:** Thư mục đang theo dõi bị xóa/unmount giữa chừng (`WaitStatus::Failed`), hoặc mọi thư mục không mở được lúc `Start()`, hoặc `[lua].paths` dùng dấu `/` (`"D:/my-steam-config/lua"` trong `opensteamtool.example.toml:70`).
  - **Tác động:** Vòng lặp vô hạn không nghỉ ngốn 100% 1 core CPU; `g_running` kẹt `true`; `dir + "\\" + change.relativePath` tạo path `"D:/.../lua\\foo.lua"` không khớp khóa `"D:/.../lua/foo.lua"` trong `g_fileDepots`, khiến `UnloadFile`/`ParseFile` tạo bản ghi trùng lặp không gỡ được depot cũ!
  - **Phương án sửa tối giản:** Đặt `g_running = false` khi thoát sớm; thoát hoặc backoff sleep ngắn khi `WaitStatus::Failed`; chuẩn hóa đường dẫn qua `std::filesystem::path` (`lexically_normal()` UTF-8) ở cả `CollectLuaFiles` và `ToFileChanges`.

- **`BUG-021` (`P2-Medium`) — `OSTPlatform::Http::Execute`: Cắt cụt im lặng > 256 KiB, trả `ok = true` khi đọc dở dang, và lỗi `ParseUrl`**
  - **Vị trí:** `src/OSTPlatform/Windows/Http.cpp:25-58,148-179`
  - **Điều kiện kích hoạt:** URL có query không có `/` (`https://host?a=1`), IPv6 literal (`http://[::1]:8080/...`), URL non-ASCII, hoặc response > 256 KiB, hoặc mất kết nối giữa chừng lúc `WinHttpReadData`.
  - **Tác động:** `r.ok` vẫn là `true` dù body bị cắt cụt (khiến parser nhận dữ liệu hỏng hoặc ghi cache lỗi); `ParseUrl` tách sai `host` khi không có `/` trước `?`/`#` hoặc có `:` trong IPv6.
  - **Phương án sửa tối giản:** Sửa `ParseUrl` xử lý `?`/`#`, `[ipv6]:port`, và `Encoding::Utf8ToWide`; trả `ok = false` nếu `WinHttpQueryDataAvailable` / `WinHttpReadData` thất bại hoặc vượt giới hạn kích thước.

- **`BUG-022` (`P2-Medium`) — `OSTPlatform::DirectoryWatch`: Giới hạn 64 handle ở `WaitForMultipleObjects` và thiếu kiểm tra biên `FILE_NOTIFY_INFORMATION`**
  - **Vị trí:** `src/OSTPlatform/Windows/DirectoryWatch.cpp:130-143,160-190`
  - **Điều kiện kích hoạt:** Cấu hình > 64 thư mục trong `[lua].paths`, hoặc buffer `ReadDirectoryChangesW` chứa bản ghi có `NextEntryOffset`/`FileNameLength` vượt quá `bytesReturned`.
  - **Tác động:** `WaitForMultipleObjects` thất bại với `ERROR_INVALID_PARAMETER`; nguy cơ đọc vượt biên bộ nhớ nếu offset không hợp lệ.
  - **Phương án sửa tối giản:** Kiểm tra chặt biên offset + `FileNameLength` theo `bytesReturned` trong `Drain()`; giới hạn hoặc báo rõ nếu số watch vượt `MAXIMUM_WAIT_OBJECTS` (64).

- **`BUG-023` (`P2-Medium`) — `OSTPlatform::Hash::Sha256OfFile`: Chỉ mở `FILE_SHARE_READ`**
  - **Vị trí:** `src/OSTPlatform/Windows/Hash.cpp:22`
  - **Điều kiện kích hoạt:** File DLL mục tiêu đang được tiến trình khác mở với quyền ghi/xóa share (khác với `PE.cpp:30` và `ByteSearch.cpp:67` đã dùng `FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE`).
  - **Tác động:** `CreateFileW` thất bại với `ERROR_SHARING_VIOLATION`, làm `PatternLoader`/`IPCLoader` thất bại không hash được DLL.
  - **Phương án sửa tối giản:** Thêm `FILE_SHARE_WRITE | FILE_SHARE_DELETE` đồng nhất với `PE.cpp`.

- **`BUG-024` (`P2-Medium`) — `PatternLoader`: RVA không kiểm tra biên module image & `ScanModule` quét cả vùng không đọc được**
  - **Vị trí:** `src/Utils/SteamMetadata/PatternLoader.cpp:78-98,238-243`
  - **Điều kiện kích hoạt:** File pattern TOML chứa RVA >= `SizeOfImage`, hoặc module có trang bảo vệ `PAGE_NOACCESS`/`PAGE_GUARD` trong khoảng `SizeOfImage`.
  - **Tác động:** `FindPattern` trả con trỏ ngoài module dẫn tới Access Violation khi Detour/VEH ghi byte `0xCC` hoặc nhảy vào; `ScanModule` có thể chạm vùng chưa commit.
  - **Phương án sửa tối giản:** Kiểm tra `entry.rva < image->size` khi phân giải RVA; trong `ScanModule` chỉ quét các section/trang đọc được (hoặc kiểm tra `VirtualQuery` trong `OSTPlatform::Memory`).

- **`BUG-025` (`P2-Medium`) — `Config::Load`: Ép kiểu `int64_t` -> `uint32_t` âm cho timeout và gọi `ManifestClient::SetProvider` ngoài lock**
  - **Vị trí:** `src/Utils/Config/Config.cpp:105-112,169-170`
  - **Điều kiện kích hoạt:** Người dùng điền `timeout_*_ms = -1` hoặc số lớn > `UINT32_MAX` trong `opensteamtool.toml`.
  - **Tác động:** Wrap-around thành ~49 ngày timeout.
  - **Phương án sửa tối giản:** Clamp hoặc kiểm tra `0 <= *val <= UINT32_MAX`.

- **`BUG-026` (`P2-Medium`) — `CloudRedirectHost`: Rò rỉ handle DLL khi lỗi init và đồng bộ thiếu khi `Initialize` lỗi**
  - **Vị trí:** `src/Utils/CloudRedirect/CloudRedirectHost.cpp:121-125,135-139`
  - **Điều kiện kích hoạt:** `cloud_redirect.dll` thiếu export bắt buộc hoặc `CR_InitCloudSave` trả `false`.
  - **Tác động:** `g_module = nullptr` mà không giải phóng thư viện đã nạp (`FreeLibrary` qua `OSTPlatform::DynamicLibrary::Unload`), giữ khóa file `cloud_redirect.dll` trên đĩa.
  - **Phương án sửa tối giản:** Thêm `DynamicLibrary::Unload` vào `OSTPlatform` và gọi khi init thất bại.

- **`BUG-027` (`P2-Medium`) — `ManifestClient::FetchManifestRequestCode`: Giữ `g_mutex` trong suốt thời gian chạy Lua & WinHTTP**
  - **Vị trí:** `src/Utils/SteamMetadata/ManifestClient.cpp:112-131`
  - **Điều kiện kích hoạt:** Steam tải nhiều depot cùng lúc (nhiều task `std::async` gọi `FetchManifestRequestCode`).
  - **Tác động:** Toàn bộ yêu cầu HTTP/Lua bị tuần tự hóa (N depot × timeout mỗi request), gây quá hạn 12s ở `Hooks_NetPacket_Manifest::HandleRecv` (góp phần vào #11/#124).
  - **Phương án sửa tối giản:** Chỉ lock `g_mutex` khi đọc/đổi con trỏ `g_active`, giải phóng lock trước khi gọi Lua hoặc `OSTPlatform::Http::Execute`.

- **`BUG-028` (`P2-Medium`) — `PipeManager` & `DenuvoAuth`: Không có lock và map tăng trưởng không giới hạn**
  - **Vị trí:** `src/Pipe/PipeManager.cpp:17`, `src/Pipe/Features/DenuvoAuth/DenuvoAuth.cpp:143-144`
  - **Điều kiện kích hoạt:** Nếu Steam xử lý IPC handshake trên nhiều worker thread hoặc phiên chạy dài mở nhiều tiến trình/pipe.
  - **Tác động:** Data race tiềm ẩn trên `g_processes`, `g_processAuth`, `g_pipeProcess` và rò rỉ bộ nhớ chậm theo số tiến trình từng mở.
  - **Phương án sửa tối giản:** Thêm mutex cục bộ (copy snapshot/nhả lock trước khi gọi `ScanProtection`) và dọn entry cũ theo giới hạn kích thước/trạng thái tiến trình.

---

### Nhóm `P3-Low` (Lỗi nhỏ, Cảnh báo build, CLI UX, Code hygiene)

- **`BUG-029` (`P3-Low`) — `Protobuf.cmake`: Cảnh báo policy `CMP0218` và `cmake_minimum_required < 3.10`**
  - **Vị trí:** `src/cmake/Protobuf.cmake:31-35`
  - **Điều kiện kích hoạt:** Chạy `cmake -S src -B build` trên CMake hiện đại (trùng Issue #161).
  - **Phương án sửa tối giản:** Kiểm tra `if(POLICY CMP0218)` / dùng `-Wno-dev` hoặc loại bỏ set `CMAKE_WARN_DEPRECATED` khi không cần thiết.

- **`BUG-030` (`P3-Low`) — `SteamCredentialStore.cpp`: Giả định `bytes` luôn chẵn và luôn >= `sizeof(wchar_t)` khi bỏ null terminator**
  - **Vị trí:** `src/OSTPlatform/Windows/SteamCredentialStore.cpp:173-175,243-245`
  - **Điều kiện kích hoạt:** Giá trị Registry `REG_SZ` bất thường có độ dài lẻ hoặc không kết thúc bằng NUL (mặc dù `RegGetValueW` thường thêm NUL).
  - **Phương án sửa tối giản:** Kiểm tra `while (!raw.empty() && raw.back() == L'\0') raw.pop_back();` thay vì `chars - 1`.

- **`BUG-031` (`P3-Low`) — `extract_tickets.cpp`: Chặn `WaitForExit()` khi chạy bằng CLI arg, thiếu `ReleaseUser`, và chỉ dùng ANSI registry/path**
  - **Vị trí:** `tools/extract_tickets/extract_tickets.cpp:47-126,435,450`
  - **Điều kiện kích hoạt:** Gọi `extract_tickets.exe 1361510` từ script tự động (bị treo chờ Enter), hoặc cài Steam ở thư mục non-ASCII.
  - **Phương án sửa tối giản:** Chỉ gọi `WaitForExit()` khi không truyền `argc >= 2`; gọi `client->ReleaseUser(pipe, user)` trước `BReleaseSteamPipe(pipe)`; hỗ trợ đường dẫn Unicode (`W` API).

- **`BUG-032` (`P3-Low`) — `AppTicket.cpp`: Đọc `signatureOffset` và `steamID` bằng ép kiểu con trỏ trực tiếp không kiểm tra biên/căn chỉnh**
  - **Vị trí:** `src/Utils/Tickets/AppTicket.cpp:69-74,164-169`
  - **Điều kiện kích hoạt:** Ticket bị cắt ngắn hoặc lệch cấu trúc lưu trong registry.
  - **Phương án sửa tối giản:** Dùng `std::memcpy` thay `reinterpret_cast<const uint32/uint64_t*>`, kiểm tra `signatureOffset < totalSize`.

- **`BUG-033` (`P3-Low`) — Trùng lặp `Stopwatch.h` & mã chết không sử dụng**
  - **Vị trí:** `src/OSTPlatform/include/Stopwatch.h` vs `src/Utils/Support/Stopwatch.h`; `Hooks_CallBack.cpp`, `Hooks_KeyValues.cpp`, `Hooks_NetPacket_ETicket`.
  - **Phương án sửa tối giản:** Ghi nhận (giữ tối giản, không refactor lan man ngoài phạm vi).

---

## 5. Kế hoạch sửa lỗi theo thứ tự ưu tiên (dành cho Giai đoạn 2)

> **Lưu ý về môi trường build/kiểm chứng:** Máy hiện tại chưa cài MSVC (`cl.exe` / Visual Studio 2022) mà chỉ có MSYS2 `g++`/`clang++` + `cmake` + `ninja`. Trước khi bước vào Giai đoạn 2, hoặc sẽ kiểm tra xem có bản MSVC ẩn nào không, hoặc cần xác nhận cách chạy unit test (có thể viết unit test C++20 thuần cho logic nền tảng/parser/NetPacket/LuaConfig biên dịch qua `clang++`/`g++`, và kiểm tra tính khả thi build full Windows DLL nếu có MSVC/Windows SDK).

Thứ tự xử lý dự kiến:
1. **`P0-Critical`:** `BUG-001` (DllMain detach/loader-lock) → `BUG-002` (LuaConfig thread-safety) → `BUG-003` (Hooks_NetPacket globals/pool race) → `BUG-004` (Hooks_Decryption null/`stoul`) → `BUG-005` (xinput1_4/dwmapi thread-safety & module-dir load) → `BUG-006` (Lua.cmake TLS_VERIFY).
2. **`P1-High`:** `BUG-007` (Steam path via ModuleDirectory + UTF-8 paths) → `BUG-008` (Hooks_Misc `pGameID` null, `-onlinefix` exact flag, atomic) → `BUG-009` (UserStats `eresult` & `const_cast`) → `BUG-010` (VehCommon/Trap thread-safety & VEH logging/SingleStep) → `BUG-011` (Hooks_Package lock + `IsOwned` check cho #150/#151) → `BUG-012` (NetPacket bounds/null/`g_JobIdToAppId`) → `BUG-013` (RemoteToml atomic + validate cache) → `BUG-014` (RemoteProcess UAF on timeout) → `BUG-015` (GetEncryptedAppTicket buffer `m_Put`) → `BUG-016` (Hooks_Manifest `pSharedDepotInfo`) → `BUG-017` (LuaConfig parsing/hex/headers/BOM/Cleanup).
3. **GitHub Issues (các issue mở tái hiện được trong mã nguồn, chưa trùng hết ở trên):**
   - **#120 & #139:** `ProtectionScan.cpp` (miễn ngưỡng 80MB cho `.exe`) & `PE.cpp` (`SectionContainingRva` ưu tiên section có raw data hợp lệ cho OEP).
   - **#242:** Chuyển hướng `IClientRemoteStorage` `480 -> realAppId` cho `-onlinefix` (`Hooks_IPC.cpp`, `Hooks_Misc`).
   - **#158:** Cho phép `-onlinefix` hoạt động với game đã sở hữu (`Hooks_Misc.cpp:31`) *(cần xác nhận ở Cổng 1 nếu có thay đổi hành vi)*.
   - **#79:** Xem xét reset `bBorrowed`/`bLicenseLocked` trong `Hooks_Package.cpp` cho Family Sharing.
   - **#150 / #151:** Đã xử lý phần nguyên nhân từ `Hooks_Package` & `VehCommon`.
   - **#32 & #237 & #137:** Cần đánh giá thận trọng (xem mục điểm mơ hồ / breaking change ở Cổng 1).
4. **`P2-Medium`:** `BUG-018` → `BUG-019` → `BUG-020` → `BUG-021` → `BUG-022` → `BUG-023` → `BUG-024` → `BUG-025` → `BUG-026` → `BUG-027` → `BUG-028`.
5. **`P3-Low`:** `BUG-029` (#161) → `BUG-030` → `BUG-031` → `BUG-032`.
