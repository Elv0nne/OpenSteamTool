# FILE_INVENTORY.md

- **Tổng số file tracked (`git ls-files`):** 154
- **Commit gốc:** `2a08b0bfdc96c9e3f75df20f3f37bc8d8c09ee3a`

| File | Vai trò | Số dòng | Phạm vi đã đọc | Trạng thái (DONE/SKIP) | Ghi chú |
|---|---|---:|---|---|---|
| `.gitattributes` | Cấu hình line-ending và kiểu binary cho Git | 35 | L1-L35 | DONE |  |
| `.github/ISSUE_TEMPLATE/bug_report.yml` | Mẫu issue báo lỗi | 93 | L1-L93 | DONE |  |
| `.github/ISSUE_TEMPLATE/config.yml` | Cấu hình issue templates (tắt blank issues) | 1 | L1-L1 | DONE |  |
| `.github/ISSUE_TEMPLATE/documentation.yml` | Mẫu issue tài liệu | 46 | L1-L46 | DONE |  |
| `.github/ISSUE_TEMPLATE/feature_request.yml` | Mẫu issue đề xuất tính năng | 45 | L1-L45 | DONE |  |
| `.github/ISSUE_TEMPLATE/game_compatibility.yml` | Mẫu issue tương thích game | 82 | L1-L82 | DONE |  |
| `.github/workflows/ci.yml` | GitHub Actions CI build Debug & Release | 40 | L1-L40 | DONE |  |
| `.github/workflows/main.yml` | GitHub Actions workflow phát hành Release | 81 | L1-L81 | DONE |  |
| `.github/workflows/tools.yml` | GitHub Actions build host tools | 36 | L1-L36 | DONE |  |
| `.gitignore` | Danh sách bỏ qua của Git | 23 | L1-L23 | DONE |  |
| `LICENSE` | Giấy phép GNU GPLv3 | 674 | L1-L674 | DONE |  |
| `README.md` | Tài liệu dự án (tiếng Anh) | 270 | L1-L270 | DONE |  |
| `README_ES.md` | Tài liệu dự án (tiếng Tây Ban Nha) | 264 | L1-L264 | DONE |  |
| `README_ZH.md` | Tài liệu dự án (tiếng Trung) | 271 | L1-L271 | DONE |  |
| `build.bat` | Script build CMake/MSVC/Ninja trên Windows | 50 | L1-L50 | DONE |  |
| `docs/logo-1024.png` | Tài nguyên ảnh logo 1024px | 0 | - | SKIP | Binary PNG (72360 bytes) |
| `docs/logo-128.png` | Tài nguyên ảnh logo 128px | 0 | - | SKIP | Binary PNG (8018 bytes) |
| `docs/logo-512.png` | Tài nguyên ảnh logo 512px | 0 | - | SKIP | Binary PNG (34078 bytes) |
| `docs/logo-animated.svg` | Logo SVG động | 92 | L1-L92 | DONE |  |
| `docs/logo-static.svg` | Logo SVG tĩnh | 22 | L1-L22 | DONE |  |
| `opensteamtool.example.toml` | File cấu hình mẫu TOML | 101 | L1-L101 | DONE |  |
| `src/CMakeLists.txt` | Cấu hình CMake chính của OpenSteamTool và hijack DLLs | 184 | L1-L184 | DONE |  |
| `src/Hook/HookMacros.h` | Macro định nghĩa/cài đặt/gỡ Detour hook và resolve hàm | 96 | L1-L96 | DONE |  |
| `src/Hook/HookManager.cpp` | Điều phối cài đặt/gỡ bỏ tất cả hook SteamUI & SteamClient | 49 | L1-L49 | DONE |  |
| `src/Hook/HookManager.h` | Header của HookManager | 17 | L1-L17 | DONE |  |
| `src/Hook/Hooks_CallBack.cpp` | Hook SendCallbackToPipe (chưa sửa callback nào) | 29 | L1-L29 | DONE |  |
| `src/Hook/Hooks_CallBack.h` | Header Hooks_CallBack | 7 | L1-L7 | DONE |  |
| `src/Hook/Hooks_Decryption.cpp` | Hook ConfigStoreGetBinary cung cấp depot decryption key và đọc ConfigStore | 83 | L1-L83 | DONE |  |
| `src/Hook/Hooks_Decryption.h` | Header Hooks_Decryption | 11 | L1-L11 | DONE |  |
| `src/Hook/Hooks_IPC.cpp` | Hook IPCProcessMessage, parse handshake & điều phối IPC pre/post handler | 170 | L1-L170 | DONE |  |
| `src/Hook/Hooks_IPC.h` | Header Hooks_IPC | 36 | L1-L36 | DONE |  |
| `src/Hook/Hooks_IPC_ISteamUser.cpp` | IPC post-handler cho IClientUser (GetSteamID, AppTicket, ETicket) | 137 | L1-L137 | DONE |  |
| `src/Hook/Hooks_IPC_ISteamUser.h` | Header Hooks_IPC_ISteamUser | 5 | L1-L5 | DONE |  |
| `src/Hook/Hooks_IPC_ISteamUtils.cpp` | IPC post-handler cho IClientUtils (GetAppID, GetAPICallResult) | 103 | L1-L103 | DONE |  |
| `src/Hook/Hooks_IPC_ISteamUtils.h` | Header Hooks_IPC_ISteamUtils | 5 | L1-L5 | DONE |  |
| `src/Hook/Hooks_KeyValues.cpp` | Hook KeyValues::ReadAsBinary (đã comment out khỏi HookManager) | 59 | L1-L59 | DONE |  |
| `src/Hook/Hooks_KeyValues.h` | Header Hooks_KeyValues | 7 | L1-L7 | DONE |  |
| `src/Hook/Hooks_Manifest.cpp` | Hook BuildDepotDependency ghi đè manifest GID/size | 81 | L1-L81 | DONE |  |
| `src/Hook/Hooks_Manifest.h` | Header Hooks_Manifest | 6 | L1-L6 | DONE |  |
| `src/Hook/Hooks_Misc.cpp` | Hook SpawnProcess/OptedInMask/BuildSpawnEnvBlock (OnlineFix), VEH capture, EnsureBufferCapacity | 182 | L1-L182 | DONE |  |
| `src/Hook/Hooks_Misc.h` | Header Hooks_Misc | 30 | L1-L30 | DONE |  |
| `src/Hook/Hooks_NetPacket.cpp` | Hook BBuildAndAsyncSendFrame & RecvPkt (AccessToken, UserStats, Manifest, RichPresence, OnlineFix, FamilySharing, Cloud) | 1374 | L1-L700, L701-L1374 | DONE |  |
| `src/Hook/Hooks_NetPacket.h` | Header Hooks_NetPacket | 6 | L1-L6 | DONE |  |
| `src/Hook/Hooks_Package.cpp` | Hook CheckAppOwnership & tiêm package 0, đồng bộ Lua hot-reload | 205 | L1-L205 | DONE |  |
| `src/Hook/Hooks_Package.h` | Header Hooks_Package | 14 | L1-L14 | DONE |  |
| `src/Hook/Hooks_SteamUI.cpp` | Hook steamui.dll (PurchasedTime, xóa app khỏi Library UI) | 129 | L1-L129 | DONE |  |
| `src/Hook/Hooks_SteamUI.h` | Header Hooks_SteamUI | 15 | L1-L15 | DONE |  |
| `src/Hook/PendingAPICalls.cpp` | Lưu tạm SteamAPICall_t -> AppId cho RequestEncryptedAppTicket | 34 | L1-L34 | DONE |  |
| `src/Hook/PendingAPICalls.h` | Header PendingAPICalls | 12 | L1-L12 | DONE |  |
| `src/OSTPlatform/CMakeLists.txt` | CMake cho thư viện tĩnh OSTPlatform | 53 | L1-L53 | DONE |  |
| `src/OSTPlatform/Encoding.cpp` | Chuyển đổi UTF-8 <-> UTF-16 qua Win32 API | 62 | L1-L62 | DONE |  |
| `src/OSTPlatform/Linux/.gitkeep` | File giữ chỗ cho backend Linux tương lai | 5 | L1-L5 | DONE |  |
| `src/OSTPlatform/Log.cpp` | Cài đặt sink log cho OSTPlatform | 20 | L1-L20 | DONE |  |
| `src/OSTPlatform/Numbers.cpp` | Parser số nguyên thập phân/hex nghiêm ngặt | 102 | L1-L102 | DONE |  |
| `src/OSTPlatform/Windows/ByteSearch.cpp` | Tìm kiếm mẫu byte (BMH) trong bộ nhớ và file overlapped | 271 | L1-L271 | DONE |  |
| `src/OSTPlatform/Windows/Detour.cpp` | Wrapper Microsoft Detours | 45 | L1-L45 | DONE |  |
| `src/OSTPlatform/Windows/Dialog.cpp` | Hiển thị hộp thoại cảnh báo MessageBoxA | 11 | L1-L11 | DONE |  |
| `src/OSTPlatform/Windows/DirectoryWatch.cpp` | Theo dõi thư mục bất đồng bộ qua ReadDirectoryChangesW | 192 | L1-L192 | DONE |  |
| `src/OSTPlatform/Windows/DynamicLibrary.cpp` | LoadLibraryW, GetModuleHandleW, lấy đường dẫn thư mục/file | 127 | L1-L127 | DONE |  |
| `src/OSTPlatform/Windows/Handles.h` | RAII wrapper cho Win32 HANDLE/HKEY/MapView/ScopeExit | 150 | L1-L150 | DONE |  |
| `src/OSTPlatform/Windows/Hash.cpp` | Tính SHA-256 file bằng Windows BCrypt | 115 | L1-L115 | DONE |  |
| `src/OSTPlatform/Windows/Http.cpp` | HTTP/HTTPS client dùng WinHTTP | 193 | L1-L193 | DONE |  |
| `src/OSTPlatform/Windows/Memory.cpp` | GetModuleImage & WriteExecutableByte (VirtualProtect) | 51 | L1-L51 | DONE |  |
| `src/OSTPlatform/Windows/NtAbi.h` | Định nghĩa struct PEB/NtQuery* để đọc env process khác | 72 | L1-L72 | DONE |  |
| `src/OSTPlatform/Windows/PE.cpp` | Parser PE32/PE32+ đọc section và export table | 367 | L1-L367 | DONE |  |
| `src/OSTPlatform/Windows/Process.cpp` | Truy vấn thông tin process, đọc env từ PEB, liệt kê module | 364 | L1-L364 | DONE |  |
| `src/OSTPlatform/Windows/RemoteProcess.cpp` | Phát hiện kiến trúc & inject DLL qua CreateRemoteThread | 279 | L1-L279 | DONE |  |
| `src/OSTPlatform/Windows/SteamCredentialStore.cpp` | Đọc/ghi AppTicket/ETicket/SteamID/ActiveUser trong Windows Registry | 257 | L1-L257 | DONE |  |
| `src/OSTPlatform/Windows/Thread.cpp` | Tạo detached thread Win32 | 41 | L1-L41 | DONE |  |
| `src/OSTPlatform/Windows/Trap.cpp` | Quản lý Vectored Exception Handler (VEH) cho x64 | 161 | L1-L161 | DONE |  |
| `src/OSTPlatform/include/ByteSearch.h` | Public header trừu tượng hóa OS của OSTPlatform | 20 | L1-L20 | DONE |  |
| `src/OSTPlatform/include/Detour.h` | Public header trừu tượng hóa OS của OSTPlatform | 10 | L1-L10 | DONE |  |
| `src/OSTPlatform/include/Dialog.h` | Public header trừu tượng hóa OS của OSTPlatform | 9 | L1-L9 | DONE |  |
| `src/OSTPlatform/include/DirectoryWatch.h` | Public header trừu tượng hóa OS của OSTPlatform | 64 | L1-L64 | DONE |  |
| `src/OSTPlatform/include/DynamicLibrary.h` | Public header trừu tượng hóa OS của OSTPlatform | 23 | L1-L23 | DONE |  |
| `src/OSTPlatform/include/Encoding.h` | Public header trừu tượng hóa OS của OSTPlatform | 11 | L1-L11 | DONE |  |
| `src/OSTPlatform/include/Hash.h` | Public header trừu tượng hóa OS của OSTPlatform | 10 | L1-L10 | DONE |  |
| `src/OSTPlatform/include/Http.h` | Public header trừu tượng hóa OS của OSTPlatform | 25 | L1-L25 | DONE |  |
| `src/OSTPlatform/include/Log.h` | Public header trừu tượng hóa OS của OSTPlatform | 45 | L1-L45 | DONE |  |
| `src/OSTPlatform/include/Memory.h` | Public header trừu tượng hóa OS của OSTPlatform | 19 | L1-L19 | DONE |  |
| `src/OSTPlatform/include/Numbers.h` | Public header trừu tượng hóa OS của OSTPlatform | 51 | L1-L51 | DONE |  |
| `src/OSTPlatform/include/PE.h` | Public header trừu tượng hóa OS của OSTPlatform | 86 | L1-L86 | DONE |  |
| `src/OSTPlatform/include/Process.h` | Public header trừu tượng hóa OS của OSTPlatform | 30 | L1-L30 | DONE |  |
| `src/OSTPlatform/include/RemoteProcess.h` | Public header trừu tượng hóa OS của OSTPlatform | 31 | L1-L31 | DONE |  |
| `src/OSTPlatform/include/SteamCredentialStore.h` | Public header trừu tượng hóa OS của OSTPlatform | 33 | L1-L33 | DONE |  |
| `src/OSTPlatform/include/Stopwatch.h` | Public header trừu tượng hóa OS của OSTPlatform | 18 | L1-L18 | DONE |  |
| `src/OSTPlatform/include/Thread.h` | Public header trừu tượng hóa OS của OSTPlatform | 13 | L1-L13 | DONE |  |
| `src/OSTPlatform/include/Trap.h` | Public header trừu tượng hóa OS của OSTPlatform | 38 | L1-L38 | DONE |  |
| `src/Pipe/Features/DenuvoAuth/DenuvoAuth.cpp` | Máy trạng thái cửa sổ xác thực Denuvo theo pipe handshake | 202 | L1-L202 | DONE |  |
| `src/Pipe/Features/DenuvoAuth/DenuvoAuth.h` | Header DenuvoAuth | 15 | L1-L15 | DONE |  |
| `src/Pipe/Features/DenuvoAuth/ProtectionScan.cpp` | Quét module PE tìm dấu hiệu Denuvo (OEP pattern / legacy section) | 364 | L1-L364 | DONE |  |
| `src/Pipe/Features/DenuvoAuth/ProtectionScan.h` | Header ProtectionScan | 54 | L1-L54 | DONE |  |
| `src/Pipe/Features/Injection/Injection.cpp` | Tiêm DLL tùy chọn theo kiến trúc vào tiến trình game | 80 | L1-L80 | DONE |  |
| `src/Pipe/Features/Injection/Injection.h` | Header Injection | 10 | L1-L10 | DONE |  |
| `src/Pipe/PipeManager.cpp` | Điều phối Pipe handshake, cache ProcessSnapshot | 90 | L1-L90 | DONE |  |
| `src/Pipe/PipeManager.h` | Header PipeManager | 12 | L1-L12 | DONE |  |
| `src/Pipe/PipeTypes.h` | Kiểu định danh ProcessKey, PipeKey, PipeContext | 79 | L1-L79 | DONE |  |
| `src/Pipe/ProcessInspector.cpp` | Kiểm tra thông tin process & biến môi trường SteamAppId/SteamGameId | 94 | L1-L94 | DONE |  |
| `src/Pipe/ProcessInspector.h` | Header ProcessInspector | 78 | L1-L78 | DONE |  |
| `src/Steam/Callback.h` | Struct Steam callback (EncryptedAppTicketResponse_t, AppLicensesChanged_t) | 31 | L1-L31 | DONE |  |
| `src/Steam/Enums.h` | Các enum Steam nội bộ (EResult, EMsg, EAppState, v.v.) | 1782 | L1-L700, L701-L1400, L1401-L1782 | DONE |  |
| `src/Steam/IPCMessages.steamd` | IDL định nghĩa giao thức và method Steam IPC | 148 | L1-L148 | DONE |  |
| `src/Steam/Structs.h` | Layout struct nội bộ Steam (CUtlVector, CUtlBuffer, PackageInfo, KeyValues, CPipeClient...) | 419 | L1-L419 | DONE |  |
| `src/Steam/Types.h` | Typedef nguyên thủy Steam | 37 | L1-L37 | DONE |  |
| `src/Utils/CloudRedirect/CloudRedirectHost.cpp` | Nạp và điều phối cloud_redirect.dll | 221 | L1-L221 | DONE |  |
| `src/Utils/CloudRedirect/CloudRedirectHost.h` | Header CloudRedirectHost | 52 | L1-L52 | DONE |  |
| `src/Utils/Config/Config.cpp` | Đọc và quản lý cấu hình opensteamtool.toml | 252 | L1-L252 | DONE |  |
| `src/Utils/Config/Config.h` | Header Config | 75 | L1-L75 | DONE |  |
| `src/Utils/Config/ConfigFileWatcher.cpp` | Theo dõi thay đổi opensteamtool.toml để hot-reload | 152 | L1-L152 | DONE |  |
| `src/Utils/Config/ConfigFileWatcher.h` | Header ConfigFileWatcher | 8 | L1-L8 | DONE |  |
| `src/Utils/Config/LuaConfig.cpp` | Nhúng Lua 5.5, parse script .lua, quản lý depot/key/token/manifest/ticket/stat | 839 | L1-L450, L451-L839 | DONE |  |
| `src/Utils/Config/LuaConfig.h` | Header LuaConfig | 43 | L1-L43 | DONE |  |
| `src/Utils/Config/LuaFileWatcher.cpp` | Theo dõi thay đổi file .lua để hot-reload | 221 | L1-L221 | DONE |  |
| `src/Utils/Config/LuaFileWatcher.h` | Header LuaFileWatcher | 9 | L1-L9 | DONE |  |
| `src/Utils/HookSupport/VehCommon.cpp` | Quản lý INT3 breakpoint mềm & single-step qua VEH | 89 | L1-L89 | DONE |  |
| `src/Utils/HookSupport/VehCommon.h` | Header và macro CAPTURE_THIS_FUNC / ARM_INT3 / ARM_CAPTURE | 171 | L1-L171 | DONE |  |
| `src/Utils/Logging/Log.cpp` | Khởi tạo spdlog đa module và platform log sink | 135 | L1-L135 | DONE |  |
| `src/Utils/Logging/Log.h` | Header Log và macro LOG_* | 73 | L1-L73 | DONE |  |
| `src/Utils/Logging/LogModules.def` | Bảng X-macro khai báo các module logger | 29 | L1-L29 | DONE |  |
| `src/Utils/SteamMetadata/IPCLoader.cpp` | Tải/parse TOML metadata các method IPC | 215 | L1-L215 | DONE |  |
| `src/Utils/SteamMetadata/IPCLoader.h` | Header IPCLoader | 35 | L1-L35 | DONE |  |
| `src/Utils/SteamMetadata/ManifestClient.cpp` | Lấy manifest request code qua Lua hoặc HTTP API upstream | 132 | L1-L132 | DONE |  |
| `src/Utils/SteamMetadata/ManifestClient.h` | Header ManifestClient | 29 | L1-L29 | DONE |  |
| `src/Utils/SteamMetadata/PatternLoader.cpp` | Tải/parse TOML pattern và tìm RVA/signature trong module | 291 | L1-L291 | DONE |  |
| `src/Utils/SteamMetadata/PatternLoader.h` | Header PatternLoader | 18 | L1-L18 | DONE |  |
| `src/Utils/SteamMetadata/RemoteToml.cpp` | Tải file TOML từ GitHub/jsDelivr/custom mirror với fallback cache | 180 | L1-L180 | DONE |  |
| `src/Utils/SteamMetadata/RemoteToml.h` | Header RemoteToml | 22 | L1-L22 | DONE |  |
| `src/Utils/SteamMetadata/StatsClient.cpp` | Truy vấn stats.opensteamtool.com lấy SteamID gợi ý cho thành tựu | 74 | L1-L74 | DONE |  |
| `src/Utils/SteamMetadata/StatsClient.h` | Header StatsClient | 11 | L1-L11 | DONE |  |
| `src/Utils/SteamMetadata/SteamDiagnostics.cpp` | Thu thập build ID, SHA-256 DLL và hiện popup cảnh báo | 106 | L1-L106 | DONE |  |
| `src/Utils/SteamMetadata/SteamDiagnostics.h` | Header SteamDiagnostics | 17 | L1-L17 | DONE |  |
| `src/Utils/Support/FnvHash.h` | Hàm băm FNV-1a 32-bit compile-time | 14 | L1-L14 | DONE |  |
| `src/Utils/Support/Stopwatch.h` | Bộ đếm thời gian elapsed ms | 18 | L1-L18 | DONE |  |
| `src/Utils/Tickets/AppTicket.cpp` | Đọc/ghi/giả mạo AppOwnershipTicket và đọc ETicket/SteamID | 172 | L1-L172 | DONE |  |
| `src/Utils/Tickets/AppTicket.h` | Header AppTicket | 49 | L1-L49 | DONE |  |
| `src/cmake/Detours.cmake` | FetchContent Microsoft Detours | 53 | L1-L53 | DONE |  |
| `src/cmake/FetchCache.cmake` | Cấu hình cache FetchContent vào .deps/ | 59 | L1-L59 | DONE |  |
| `src/cmake/LogMacros.cmake` | Sinh header ost_log_macros.h từ LogModules.def | 57 | L1-L57 | DONE |  |
| `src/cmake/Lua.cmake` | FetchContent Lua 5.5.0 | 26 | L1-L26 | DONE |  |
| `src/cmake/OpenSteamToolBuildInfo.h.in` | Template header chứa OPENSTEAMTOOL_VERSION | 3 | L1-L3 | DONE |  |
| `src/cmake/Protobuf.cmake` | FetchContent Protobuf v3.15.3 | 48 | L1-L48 | DONE |  |
| `src/cmake/Spdlog.cmake` | FetchContent spdlog v1.17.0 | 26 | L1-L26 | DONE |  |
| `src/cmake/Tomlplusplus.cmake` | FetchContent tomlplusplus v3.4.0 | 17 | L1-L17 | DONE |  |
| `src/dllmain.cpp` | Entry point OpenSteamTool.dll, khởi tạo worker thread & teardown | 114 | L1-L114 | DONE |  |
| `src/dllmain.h` | Header tổng hợp và biến đường dẫn toàn cục | 42 | L1-L42 | DONE |  |
| `src/dwmapi/dwmapi.cpp` | Proxy/hijack DLL dwmapi.dll nạp OpenSteamTool.dll vào steam.exe | 147 | L1-L147 | DONE |  |
| `src/proto/steam_messages.proto` | Định nghĩa protobuf các gói tin Steam sử dụng trong hook | 475 | L1-L475 | DONE |  |
| `src/xinput1_4/xinput1_4.cpp` | Proxy/hijack DLL xinput1_4.dll nạp OpenSteamTool.dll vào steam.exe | 142 | L1-L142 | DONE |  |
| `src/xinput1_4/xinput1_4.def` | File export định nghĩa hàm và ordinal cho xinput1_4.dll | 15 | L1-L15 | DONE |  |
| `tools/CMakeLists.txt` | CMake cho ipc_codegen và extract_tickets | 18 | L1-L18 | DONE |  |
| `tools/cmake/IPCCodegen.cmake` | Helper CMake chạy ipc_codegen | 42 | L1-L42 | DONE |  |
| `tools/extract_tickets/extract_tickets.cpp` | Công cụ CLI trích xuất AppTicket và ETicket từ tài khoản sở hữu game | 453 | L1-L453 | DONE |  |
| `tools/extract_tickets/steam.h` | Khai báo tối giản các interface ISteam* cho extract_tickets | 125 | L1-L125 | DONE |  |
| `tools/ipc_codegen/ipc_codegen.cpp` | Trình biên dịch IDL .steamd sang header C++ IPCMessages.gen.h | 1197 | L1-L600, L601-L1197 | DONE |  |

**Tổng kết kiểm kê:** DONE = 151, SKIP = 3, Tổng = 154
