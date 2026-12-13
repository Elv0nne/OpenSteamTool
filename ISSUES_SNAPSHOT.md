# ISSUES_SNAPSHOT.md

- **Repository:** `OpenSteam001/OpenSteamTool`
- **Base Commit SHA:** `2a08b0bfdc96c9e3f75df20f3f37bc8d8c09ee3a`
- **Snapshot Time (UTC):** `2026-12-13T16:11:28Z`
- **Total Issues:** 166 (Open: 78, Closed: 88)
- **Pull Requests (excluded from issues list):** 57
- **Total Issue/PR Comments fetched:** 804
- **X-RateLimit-Remaining:** `45`

---

## Issue #1: About Automatic Manifest Download

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `oohu123`
- **Created:** `2026-05-01T18:50:16Z` | **Updated:** `2026-05-03T12:33:56Z` | **Closed:** `2026-05-03T12:33:56Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/1

### Body

Auto-downloading manifests via the Manifest API (https://manifest.steam.run/) seems to work sometimes, but it’s unavailable most of the time. Are there any alternative solutions?
I know I can get a value from http://gmrc.wudrm.com/manifest/5171593554476275804, then use that value to download the manifest source file from Steam’s official CDN at:http://steampipe.akamaized.net/depot/4283361/manifest/5171593554476275804/5/882670618055004070
However, this source file appears to be encrypted, and it won’t work if I simply rename it to a manifest file.

### Comments (7)

#### Comment 1 by `s-teamplus` at `2026-05-01T21:08:31Z`

to me this work for a long time as authcode for my manifest but i stop used it like 1y ago when are a .top domain ~ see in this manifest files is the same has files dic and sha for each file and binary keep with PK start

#### Comment 2 by `OpenSteam001` at `2026-05-02T02:09:04Z`

I’ll provide an optional configuration for fetching the manifest request code in the next version
regarding manifest parsing and file format, you can refer to [https://github.com/SteamRE/DepotDownloader](url)

#### Comment 3 by `pvzcxw` at `2026-05-02T05:16:08Z`

本来获取的清单文件就是加密的,而进行解密正是depot key所应该干的事情,也就是lua应该干的事情,如果他本来就已经解密，那么就不需要lua了

#### Comment 4 by `OpenSteam001` at `2026-05-02T06:56:40Z`

@oohu123 try v1,3,1,it provides an optional configuration 
https://github.com/OpenSteam001/OpenSteamTool#configuration-optional

#### Comment 5 by `pvzcxw` at `2026-05-02T15:10:31Z`

The original API has been discontinued. APIs starting with "G" are now available.

#### Comment 6 by `Temlpe` at `2026-05-02T19:01:09Z`

> 试试v1、3、1，它提供了一个可选配置 https://github.com/OpenSteam001/OpenSteamTool#configuration-optional
@OpenSteam001 
I created opensteamtool.example.toml in the Steam directory and changed url = "steamrun" to url = "wudrm", but the test still failed to request the manifest to download the game. After checking the log, I found that it was still using steamrun even though I changed it to wudrm. The log information is as follows:
[2026-05-03 02:58:33.642] [debug] [tid=17724] [WinHttp.cpp:56 WinHttp::Execute()] https://manifest.steam.run/api/manifest/2209242309541667001  (timeout: resolve=5000 connect=5000 send=10000 recv=10000)
[2026-05-03 02:58:34.975] [info] [tid=17724] [WinHttp.cpp:116 WinHttp::Execute()] https://manifest.steam.run/api/manifest/2209242309541667001 - HTTP 502  (15 bytes)
[2026-05-03 02:58:34.975] [warning] [tid=17724] [WinHttp.cpp:119 WinHttp::Execute()] https://manifest.steam.run/api/manifest/2209242309541667001 - unexpected HTTP 502  body=error code: 502


#### Comment 7 by `OpenSteam001` at `2026-05-03T01:03:27Z`

@Temlpe  it's not `opensteamtool.example.toml`,we need to rename it as `opensteamtool.toml`

---

## Issue #2: winhttp.dll conflict with renamed Koalageddon version.dll 

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `SAMURAI-99`
- **Created:** `2026-05-01T22:47:51Z` | **Updated:** `2026-05-04T16:25:40Z` | **Closed:** `2026-05-04T16:23:21Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/2

### Body

steam doesn't load the dlls i don't know if the problem is from me or not, i did everything right, made Lua folder in config placed the .lua files in lua folder, and still don't work

### Comments (19)

#### Comment 1 by `OpenSteam001` at `2026-05-02T01:47:18Z`

Try using the debug version and check whether a log file is generated.
If there’s no log file, it might mean that dwmapi isn’t working on your system.
If a log file is generated, please share its contents so we can take a closer look.

#### Comment 2 by `SAMURAI-99` at `2026-05-02T16:31:32Z`

> Try using the debug version and check whether a log file is generated. If there’s no log file, it might mean that dwmapi isn’t working on your system. If a log file is generated, please share its contents so we can take a closer look.

if the tool makes the log file in the same path as steam, i didn't find it, so steam doesn't like load it or the dlls don't load itself, i use system informer to see if the dlls get loaded and none of them get's loaded, used both normal and debug version

(im on win 11 latest version)

#### Comment 3 by `OpenSteam001` at `2026-05-03T01:09:04Z`

> > Try using the debug version and check whether a log file is generated. If there’s no log file, it might mean that dwmapi isn’t working on your system. If a log file is generated, please share its contents so we can take a closer look.
> 
> if the tool makes the log file in the same path as steam, i didn't find it, so steam doesn't like load it or the dlls don't load itself, i use system informer to see if the dlls get loaded and none of them get's loaded, used both normal and debug version
> 
> (im on win 11 latest version)

yeah,it seems like dwmapi can't be hijacked in your pc,can you use any dl hijack scanner to get the list of hijacked dlls on your PC?

#### Comment 4 by `SAMURAI-99` at `2026-05-03T01:32:16Z`

> > > Try using the debug version and check whether a log file is generated. If there’s no log file, it might mean that dwmapi isn’t working on your system. If a log file is generated, please share its contents so we can take a closer look.
> > 
> > 
> > if the tool makes the log file in the same path as steam, i didn't find it, so steam doesn't like load it or the dlls don't load itself, i use system informer to see if the dlls get loaded and none of them get's loaded, used both normal and debug version
> > (im on win 11 latest version)
> 
> yeah,it seems like dwmapi can't be hijacked in your pc,can you use any dl hijack scanner to get the list of hijacked dlls on your PC?

i'll check it out

#### Comment 5 by `SAMURAI-99` at `2026-05-03T01:49:34Z`

> > > Try using the debug version and check whether a log file is generated. If there’s no log file, it might mean that dwmapi isn’t working on your system. If a log file is generated, please share its contents so we can take a closer look.
> > 
> > 
> > if the tool makes the log file in the same path as steam, i didn't find it, so steam doesn't like load it or the dlls don't load itself, i use system informer to see if the dlls get loaded and none of them get's loaded, used both normal and debug version
> > (im on win 11 latest version)
> 
> yeah,it seems like dwmapi can't be hijacked in your pc,can you use any dl hijack scanner to get the list of hijacked dlls on your PC?

steamtools seems to be able to hijack it, tho your dll doesn't work on it.

#### Comment 6 by `OpenSteam001` at `2026-05-03T02:07:21Z`

steamtools uses both dwmapi and xinput4_1 for hijacking, and I want to figure out which one is actually taking effect.if you delete xinput4_1,the hijack still works?

#### Comment 7 by `SAMURAI-99` at `2026-05-03T02:25:37Z`

> steamtools uses both dwmapi and xinput4_1 for hijacking, and I want to figure out which one is actually taking effect.if you delete xinput4_1,the hijack still works?

removed xinput1_4.dll and steamtools stopped working, if im not wrong i think steamtools are inside xinput1_4.dll because it's 600KB+, also i noticed that dwmapi.dll doesn't load  when you use steamtools, and when you check the loaded dlls in steam the xinput1_4.dll that are loaded are from Microsoft not the one in steamtools

#### Comment 8 by `OpenSteam001` at `2026-05-03T02:29:11Z`

okay,i will add xinput1_4 as an additional hijack method in the next update

#### Comment 9 by `SAMURAI-99` at `2026-05-03T02:30:12Z`

> okay,i will add xinput1_4 as an additional hijack method in the next update

k, i'll test it when it's up

#### Comment 10 by `OpenSteam001` at `2026-05-04T04:07:36Z`

@SAMURAI-99 please try the latest version

#### Comment 11 by `SAMURAI-99` at `2026-05-04T15:44:41Z`

> [@SAMURAI-99](https://github.com/SAMURAI-99) please try the latest version

tried it, it's still the same, it doesn't load, i'll try to figure it out

#### Comment 12 by `OpenSteam001` at `2026-05-04T15:53:36Z`

> > [@SAMURAI-99](https://github.com/SAMURAI-99) please try the latest version
> 
> tried it, it's still the same, it doesn't load, i'll try to figure it out

has steam loaded our xinput1_4.dll?

#### Comment 13 by `SAMURAI-99` at `2026-05-04T15:59:08Z`

> > > [@SAMURAI-99](https://github.com/SAMURAI-99) please try the latest version
> > 
> > 
> > tried it, it's still the same, it doesn't load, i'll try to figure it out
> 
> has steam loaded our xinput1_4.dll?

ok so i managed to get it to work, turns out if you use [Koalageddon](https://github.com/KA4I/Koalageddon) with OpenSteamTool only Koalageddon will work and steamtools will not work, so i had to remove Koalageddon from steam then use steamtools, if you can add support for Koalageddon that will be nice, 

here what Koalageddon uses

version.dll (i rename it to winhttp.dll that's the reason why steamtools didn't work)
unlocker64.dll

#### Comment 14 by `SAMURAI-99` at `2026-05-04T16:01:29Z`

never mind, no need to add support for it, if i keep it at version.dll and never rename it to winhttp.dll then both will work

#### Comment 15 by `LazyPie12` at `2026-05-04T16:04:11Z`

Does this mean that xinput1_4.dll is completely unnecessary, and only dwmapi.dll is required?

#### Comment 16 by `OpenSteam001` at `2026-05-04T16:08:37Z`

> Does this mean that xinput1_4.dll is completely unnecessary, and only dwmapi.dll is required?

usually we don’t need it. But if you find that opensteamtool.dll fails to load, then xinput1_4.dll may be required. using both at the same time won’t cause any conflicts.

#### Comment 17 by `OpenSteam001` at `2026-05-04T16:10:37Z`

> never mind, no need to add support for it, if i keep it at version.dll and never rename it to winhttp.dll then both will work

just to confirm, do you mean there’s no need to add compatibility for Koalageddon at all and both can work properly together now?

#### Comment 18 by `SAMURAI-99` at `2026-05-04T16:15:23Z`

> > never mind, no need to add support for it, if i keep it at version.dll and never rename it to winhttp.dll then both will work
> 
> just to confirm, do you mean there’s no need to add compatibility for Koalageddon at all and both can work properly together now?

sometimes Koalageddon might be detectable by anti cheats so i rename it to winhttp.dll, and your steamtools uses winhttp, so if i rename it to winhttp.dll then steamtools will not work, so i have to keep it at version.dll (the Koalageddon not steamtools)


for short,
no need to add compatibility unless you wanna change the steamtools to something else not winhttp

#### Comment 19 by `OpenSteam001` at `2026-05-04T16:23:10Z`

> > > never mind, no need to add support for it, if i keep it at version.dll and never rename it to winhttp.dll then both will work
> > 
> > 
> > just to confirm, do you mean there’s no need to add compatibility for Koalageddon at all and both can work properly together now?
> 
> sometimes Koalageddon might be detectable by anti cheats so i rename it to winhttp.dll, and your steamtools uses winhttp, so if i rename it to winhttp.dll then steamtools will not work, so i have to keep it at version.dll (the Koalageddon not steamtools)
> 
> for short, no need to add compatibility unless you wanna change the steamtools to something else not winhttp

got it, I understand the conflict now.i  have no plan to abandon using winhttp now

---

## Issue #3: Game startup failed (error 54) due to missing app ticket

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `shoulder0`
- **Created:** `2026-05-02T03:45:26Z` | **Updated:** `2026-05-04T16:26:53Z` | **Closed:** `2026-05-03T12:34:09Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/3

### Body

ID1876890 starts normally on SteamTools, but testing dwmapi.dll and OpenSteamTool.dll prompts a startup failure error code 54

### Comments (3)

#### Comment 1 by `pvzcxw` at `2026-05-02T05:18:33Z`

看起来像是没有appid ticket导致，更新lua文件可能会起作用，steam tool能够正常启动，可能是因为它会从服务器进行修补或是什么别的这方面我不了解

#### Comment 2 by `OpenSteam001` at `2026-05-02T06:57:43Z`

@shoulder0  try v1.3.1,it provides a way to setAppTicket in lua

#### Comment 3 by `pvzcxw` at `2026-05-02T08:37:30Z`

The Steam Tool can automatically add tickets, but OpenSteamTools cannot. This results in some games being unable to seamlessly switch between different cores.

---

## Issue #4: After replacing the kernel and opening the forced shutdown, it failed to start normally

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `pvzcxw`
- **Created:** `2026-05-02T05:33:33Z` | **Updated:** `2026-05-10T04:30:44Z` | **Closed:** `2026-05-10T04:30:44Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/4

### Body

After replacing the kernel and opening Steam, all Steam processes will be forcibly closed when the Steam update progress bar pops up, resulting in an inability to start normally

### Comments (22)

#### Comment 1 by `OpenSteam001` at `2026-05-02T07:03:56Z`

 Could you provide more details?Are there any Lua configs under `<SteamDir>/config/lua/`?Do you have a debug log from OpenSteamTool?

#### Comment 2 by `pvzcxw` at `2026-05-02T08:09:25Z`

[2026-05-02 16:05:47.722] [info] [tid=5112] [Log.cpp:42 Log::Init()] Log initialised at D:\Steam\opensteamtool.log
[2026-05-02 16:05:47.722] [info] [tid=5112] [dllmain.cpp:25 InitThread()] OpenSteamTool init thread started

#### Comment 3 by `OpenSteam001` at `2026-05-02T08:28:02Z`

> [2026-05-02 16:05:47.722] [info] [tid=5112] [Log.cpp:42 Log::Init()] Log initialised at D:\Steam\opensteamtool.log [2026-05-02 16:05:47.722] [info] [tid=5112] [dllmain.cpp:25 InitThread()] OpenSteamTool init thread started

try the lateset version

#### Comment 4 by `pvzcxw` at `2026-05-02T14:45:48Z`

It's not necessarily impossible. Things will get better later.

#### Comment 5 by `pvzcxw` at `2026-05-02T14:47:13Z`

I don't know if this is related to him, but I also wanted to inquire about it. After running "setmanifest", there must be a 0 at the end; otherwise, Steam won't open. But we didn't have this habit originally. It feels a bit inconvenient. Is there any special meaning for this? If so, then I won't have asked.

#### Comment 6 by `OpenSteam001` at `2026-05-02T15:18:49Z`

> I don't know if this is related to him, but I also wanted to inquire about it. After running "setmanifest", there must be a 0 at the end; otherwise, Steam won't open. But we didn't have this habit originally. It feels a bit inconvenient. Is there any special meaning for this? If so, then I won't have asked.

the third arg in setmanifest is manifest_size,if the value is zero,steam will handle it, or we can assign it with the right value

#### Comment 7 by `pvzcxw` at `2026-05-02T15:24:35Z`

Without this zero, the device seems unable to start properly.If everything is handled by Steam, does that mean it's possible to come up with a solution for automatically adding this "0"?

#### Comment 8 by `OpenSteam001` at `2026-05-02T15:37:21Z`

> Without this zero, the device seems unable to start properly.If everything is handled by Steam, does that mean it's possible to come up with a solution for automatically adding this "0"?

it will be fixed in the next update.

#### Comment 9 by `pvzcxw` at `2026-05-02T15:40:00Z`

Thank you. This is the best kernel I have ever used. It is more complete and user-friendly than Greenluma, More stable than the Steam Tool,and your diligence is simply unbelievable.

#### Comment 10 by `OpenSteam001` at `2026-05-02T15:47:47Z`

> I don't know if this is related to him, but I also wanted to inquire about it. After running "setmanifest", there must be a 0 at the end; otherwise, Steam won't open. But we didn't have this habit originally. It feels a bit inconvenient. Is there any special meaning for this? If so, then I won't have asked.

could you share the `<steam>/opensteamtool/keyvalue.log`(don't forget to use the latest version) when Steam fails to start?also, please show me your lua script content for setmanifest.I need these to check what’s causing the issue.


#### Comment 11 by `pvzcxw` at `2026-05-02T15:54:22Z`

There is no function for version control written in the Lua file.

#### Comment 12 by `pvzcxw` at `2026-05-02T15:55:44Z`

Just a moment, I'll try to reproduce it again to see. This error didn't happen to me, but to a friend of mine.

#### Comment 13 by `pvzcxw` at `2026-05-02T16:03:57Z`

When this window pops up when starting Steam, all Steam processes are forcibly closed. 
[ opensteamtool.log]
[2026-05-02 23:57:25.256] [info] [tid=5112] [Log.cpp:42 Log::Init()] Log initialized at D:\Steam\opensteamtool.log
[2026-05-02 23:57:25.257] [info] [tid=5112] [dllmain.cpp:25 InitThread()] OpenSteamTool init thread started 
The content of [ keyvalue.log ] is empty. 
All the .lua files in config/lua only use the addappid() function.

https://test.fukit.cn/autoupload/f/55wiODWcs2V3Y3bwXVPMy9iO_OyvX7mIgxFBfDMDErs/20260503/GgSC/778X247/Image_1777737630876_900.png

#### Comment 14 by `OpenSteam001` at `2026-05-02T16:11:04Z`

> When this window pops up when starting Steam, all Steam processes are forcibly closed. [ opensteamtool.log] [2026-05-02 23:57:25.256] [info] [tid=5112] [Log.cpp:42 Log::Init()] Log initialized at D:\Steam\opensteamtool.log [2026-05-02 23:57:25.257] [info] [tid=5112] [dllmain.cpp:25 InitThread()] OpenSteamTool init thread started The content of [ keyvalue.log ] is empty. All the .lua files in config/lua only use the addappid() function.
> 
> https://test.fukit.cn/autoupload/f/55wiODWcs2V3Y3bwXVPMy9iO_OyvX7mIgxFBfDMDErs/20260503/GgSC/778X247/Image_1777737630876_900.png

have any leftover files from SteamTool or GreenLuma? Such as xinput4_1.dll 


#### Comment 15 by `pvzcxw` at `2026-05-02T16:15:13Z`

He said he didn't use greenluma at all. The Steam tool has been completely removed, at least that's what he said.

#### Comment 16 by `OpenSteam001` at `2026-05-02T16:24:36Z`

> When this window pops up when starting Steam, all Steam processes are forcibly closed. [ opensteamtool.log] [2026-05-02 23:57:25.256] [info] [tid=5112] [Log.cpp:42 Log::Init()] Log initialized at D:\Steam\opensteamtool.log [2026-05-02 23:57:25.257] [info] [tid=5112] [dllmain.cpp:25 InitThread()] OpenSteamTool init thread started The content of [ keyvalue.log ] is empty. All the .lua files in config/lua only use the addappid() function.
> 
> https://test.fukit.cn/autoupload/f/55wiODWcs2V3Y3bwXVPMy9iO_OyvX7mIgxFBfDMDErs/20260503/GgSC/778X247/Image_1777737630876_900.png

maybe something wrong in LoadDiversion , try the latest version https://github.com/OpenSteam001/OpenSteamTool/releases/tag/v1.3.2
and show me the main.log,the log show it's not the latest version

#### Comment 17 by `pvzcxw` at `2026-05-02T16:34:21Z`

After installing the new debug kernel, the issue persists as described, but the difference is that opensteamtool.log is no longer generated, and keyvalue.log is still empty as before.

#### Comment 18 by `OpenSteam001` at `2026-05-03T01:05:39Z`

> After installing the new debug kernel, the issue persists as described, but the difference is that opensteamtool.log is no longer generated, and keyvalue.log is still empty as before.

check the `<steam>/opensteamtool/` directory to find the log file
refer to https://github.com/OpenSteam001/OpenSteamTool#debug-logging

#### Comment 19 by `pvzcxw` at `2026-05-03T07:03:33Z`

[2026-05-03 15:01:41.727] [info] [tid=5088] (Log.cpp:53 Log:Init0} Log initialised at D:\Steam\opensteamtool

[2026-05-03 15:01:41.727) [info] [tid=5088] (dllmain.cpp:38 InitThread() OpenSteamTool init thread started

[2026-05-03 15:01:41.761) [info] [tid=5088] [dllmain.cpp:28 LoadDiversion(] Loaded diversion.dll from D:\Steam\bin\diversion.dll

[2026-05-03 15:01:41.761] [info] [tid=5088] [Config.cpp:58 Config::Load(] Config loaded: manifest.url=wudrm log.level=info

[2026-05-03 15:01:41.764] [info] [tid=5088] (Log.cpp:78 Log::InitModules(] Module loggers initialised at D:\Steam\opensteamtool level=2

#### Comment 20 by `OpenSteam001` at `2026-05-04T13:06:50Z`

> [2026-05-03 15:01:41.727] [info] [tid=5088] (Log.cpp:53 Log:Init0} Log initialised at D:\Steam\opensteamtool
> 
> [2026-05-03 15:01:41.727) [info] [tid=5088] (dllmain.cpp:38 InitThread() OpenSteamTool init thread started
> 
> [2026-05-03 15:01:41.761) [info] [tid=5088] [dllmain.cpp:28 LoadDiversion(] Loaded diversion.dll from D:\Steam\bin\diversion.dll
> 
> [2026-05-03 15:01:41.761] [info] [tid=5088] [Config.cpp:58 Config::Load(] Config loaded: manifest.url=wudrm log.level=info
> 
> [2026-05-03 15:01:41.764] [info] [tid=5088] (Log.cpp:78 Log::InitModules(] Module loggers initialised at D:\Steam\opensteamtool level=2

i need more details, please provide all the logs from the opensteamtool log directory.

#### Comment 21 by `GanXinn` at `2026-05-07T10:35:09Z`

In fact, if we keep continuously clicking on the Steam icon on the desktop, Steam will open normally.

#### Comment 22 by `pvzcxw` at `2026-05-09T10:49:09Z`

Someone has already raised the same issue as me. My friend said to refer to hers. She will add any other details under her issue. This issue can be closed.

---

## Issue #5: Are players allowed to unlock and play early using Lua or a corresponding key? As long as you have the key, you can unlock unreleased or deluxe edition games for early play.

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `B-I-A-O`
- **Created:** `2026-05-02T07:29:36Z` | **Updated:** `2026-05-02T09:03:54Z` | **Closed:** `2026-05-02T08:24:39Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/5

### Body

Are players allowed to unlock and play early using Lua or a corresponding key? As long as you have the key, you can unlock unreleased or deluxe edition games for early play.

### Comments (3)

#### Comment 1 by `OpenSteam001` at `2026-05-02T07:42:24Z`

I think we can do this. Referring to the code https://github.com/OpenSteam001/OpenSteamTool/blob/main/src/Hook/Hooks_Package.cpp#L28
we set the ReleaseState to Released permanently

#### Comment 2 by `B-I-A-O` at `2026-05-02T07:44:46Z`

Hopefully this feature will be implemented in future versions. You're awesome!

#### Comment 3 by `OpenSteam001` at `2026-05-02T07:59:23Z`

> Hopefully this feature will be implemented in future versions. You're awesome!

Sorry if my English isn’t clear — what I mean is this is already implemented, though it hasn’t been tested yet.
The hook at https://github.com/OpenSteam001/OpenSteamTool/blob/main/src/Hook/Hooks_Package.cpp#L28 permanently sets the ReleaseState to Released, so early unlock with the key should work.

---

## Issue #6: Could you consider adding a universal fake online status feature in the future

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `xu654`
- **Created:** `2026-05-03T03:49:42Z` | **Updated:** `2026-05-17T15:19:27Z` | **Closed:** `2026-05-17T15:19:27Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/6

### Body

Is it possible to add an online feature, where when launching the game via Steam, a specific parameter is added, then SteamAPI.dll is initialized using the AppID of the game Spacewar, and then the game is started? This is the traditional method of faking online by using the 480 AppID.

### Comments (2)

#### Comment 1 by `OpenSteam001` at `2026-05-03T04:01:22Z`

good idea,i will try it

#### Comment 2 by `Temlpe` at `2026-05-03T10:50:30Z`

Using the 480 AppID for network spoofing can cause some games to be unable to save progress, such as "Slay the Spire 2". 

---

## Issue #7: SteamLoad error: 40304302 i think steamstub is not working

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `hanahsong`
- **Created:** `2026-05-03T05:07:47Z` | **Updated:** `2026-05-04T11:43:17Z` | **Closed:** `2026-05-04T11:43:16Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/7

### Body

SteamLoad error: 40304302 i think steamstub is not working 

### Comments (2)

#### Comment 1 by `OpenSteam001` at `2026-05-03T05:13:34Z`

i need more details,at least share the  appid and your log file

#### Comment 2 by `hanahsong` at `2026-05-03T09:10:38Z`

wait ill upload im not now on pc, usually happen on games protected by steamstub like for example metal slug 3

---

## Issue #8: Can it be used for linux?

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `ghost`
- **Created:** `2026-05-03T11:17:53Z` | **Updated:** `2026-05-04T04:04:54Z` | **Closed:** `2026-05-04T04:04:54Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/8

### Body

If it can't be used for linux, will you add linux version?

### Comments (6)

#### Comment 1 by `OpenSteam001` at `2026-05-03T12:33:42Z`

I don't currently plan to implement this.

#### Comment 2 by `ghost` at `2026-05-03T13:19:08Z`

@OpenSteam001 There's no way to download games by steam with lua. I really need this.

#### Comment 3 by `pvzcxw` at `2026-05-03T14:04:49Z`

Linux also has another dedicated unlock kernel, which is also open source.

#### Comment 4 by `pvzcxw` at `2026-05-03T14:06:36Z`

it's name is "slssteam"

#### Comment 5 by `pvzcxw` at `2026-05-03T14:07:16Z`

https://github.com/AceSLS/SLSsteam

#### Comment 6 by `ghost` at `2026-05-03T23:18:15Z`

@pvzcxw  It can't download games by steam.

---

## Issue #9: AppId 513710 or 949230 is not Running.

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `GanXinn`
- **Created:** `2026-05-03T12:19:21Z` | **Updated:** `2026-05-06T05:04:45Z` | **Closed:** `2026-05-06T05:04:45Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/9

### Body

I find the OpenSteamTools.dll can‘t provide services for steam game, for example Scum & Cities:2.
The frist if steamer have basic game but not some dlc than can't connect server.
The second if steamer not have basic game, running view blue brid background & tips "Var(title) Failed to get user stats".

but OpenSteamTools‘s logs is common.

### Comments (8)

#### Comment 1 by `GanXinn` at `2026-05-03T12:26:22Z`

It seems that there are not just these two games. There are also many games that mostly support online play. When users have the standard version of the game ready, simply adding DLC for the game using OpenSteamTools.dll will cause the game to fail to connect to the server properly.

#### Comment 2 by `OpenSteam001` at `2026-05-03T12:32:54Z`

what's  the content of your lua script

#### Comment 3 by `GanXinn` at `2026-05-03T12:43:14Z`

addappid(949230);
addappid(949231, 0, "eadf0796a624164bd8838fc14a95bd34b9c41e87048bbb4a23b86f0b77c1fb67");
setManifestid(949231, "6417973219256484918", 0);
addappid(2887600);
addappid(2427746, 0, "0942886d7a2f91351b71e76ac8bb8f6f6aa4379ded6936690fb219345679a50b");
setManifestid(2427746, "3599726097608043890", 0);
addappid(2427745, 0, "3ab8a19fe1ec5a750b6a807a30203880c99504c321500a7e64e18c361e7cce0f");
setManifestid(2427745, "3710823592724179000", 0);
addappid(2427744);
addappid(2427742, 0, "10f591eaa4714450e076677b7e7769008213ced4a34ee7d8680ab9e56ef4fe49");
setManifestid(2427742, "7552307450690748413", 0);
addappid(2427741, 0, "d2166f8c2e87ec7b0900a190c9cc19ee010fdd65fd616e23a0f5e7c86ab7f6b4");
setManifestid(2427741, "438974973343020455", 0);
addappid(2427740);
addappid(2427731);
addappid(2427730);
addappid(3350700);
addappid(3055080, 0, "e39253ba495db02d1cb4cd69a6b9a7aba7b0d9439b2ee13cea0d153364b73267");
setManifestid(3055080, "7368325153196266226", 0);
addappid(3055040, 0, "3b44a007515e566327cfc4ed209b8c71ffe4789a4a12fe3659caae3bf23440d3");
setManifestid(3055040, "1717807990026297671", 0);
addappid(3054840, 0, "02aead37a548fa148998bd2698389d9b497ba84680d8a1ca3116bb3c79208415");
setManifestid(3054840, "4418427781040991518", 0);
addappid(2945640, 0, "e1c2ffe0f3139d1e9dcce3914e56e42316024a30f289013e5b0a76181bf18325");
setManifestid(2945640, "8533092457037685235", 0);
addappid(2945630, 0, "948d67b9b3f9a86527dbc70fb2c69ddb3163cbba5f848c838a600ba5c1ab760f");
setManifestid(2945630, "2449260315622315362", 0);
addappid(2945610, 0, "bbe5da829bb0f945cca502394f4e116a571e24dc9d17942e537ba40cca9e5edd");
setManifestid(2945610, "2993533374734752647", 0);
addappid(3535990);
addappid(2427743, 0, "b69c0f20602c6d566bb0b1fc34738968384c495c701d6c514a95eb71d13b0a2b");
setManifestid(2427743, "6492682286361914639", 0);
addappid(3740440);
addappid(3579760, 0, "e2d84887eb4a063ad947d4415584043d4f5e19246605264ede10f1381feeaef7");
setManifestid(3579760, "2124768731922674455", 0);
addappid(3579790, 0, "fb3b8ff0129675b1fe8d56df96c57967abd116ed3a9493c3aa9198fd48872e7e");
setManifestid(3579790, "3152829517946950614", 0);
addappid(3579800, 0, "6f9f1c7e0ed9f74492f3e3ee9d52d48e9e5fe3b9164e4eb5d728603b34cc23da");
setManifestid(3579800, "1296127626803180328", 0);
addappid(3579810, 0, "8c30a42cd78c0000dac3bec7719e272506de74f660f54a8af7c88fd46666f8e1");
setManifestid(3579810, "7298211655948922027", 0);
addappid(3579770, 0, "02d4d058fada73b743578f08a8e299d2629ff9c0e0c6d9e91c02c84767f3d89d");
setManifestid(3579770, "6480230126968480766", 0);
addappid(3579780, 0, "1328cd2de8813ed99054ca606fe3beabb146c94e93576b9f539eeec0fe6247f8");
setManifestid(3579780, "4134300156493126872", 0);
addappid(3579820, 0, "b3cdc2b0984a50cd02e4bed24d6689dbab0f8abfc30513718d774d6f2d36d635");
setManifestid(3579820, "8038891213862972712", 0);
addappid(3579830, 0, "4da3896587e0ac89aa98ffd0073c5938c251bc528711e9691e862d787a5dd738");
setManifestid(3579830, "524071386827207299", 0);
setAppticket(949230, "6800000004000000b746143001001001ee7b0e004bf015b70c1fa8c000000000109cba69904bd66901008a830d00090056a22a0000007a9f36000000849f36000000ac9f36000000b69f360000006a17420000009c1742000000ce17420000000018420000000000864d3476cb632d58001c178fb1a2edc7491351a5b89eb988e9ad69b4153fde10e2867b7c8334ba9dd8f087135805cd78daa192bd95ebf8ff5466916b042e2210710718c5f2066b6788b2207979eac6d1483d3e7f206f7d77489f3f285baf711d5ca506341d0e4f3139964203b9a363bf398ef1fe09a963ee7c6af899a7f24300");
addappid(919680, 0, "903d006bb149ccbe1ab4f9dbbad34150079380811c9c78b3cfa5c1505ad889ae");
setManifestid(919680, "6252294094855435400", 0);
addappid(1643210, 0, "9e747e8f5cf60151ff0c48ce9eb2bb1977b88052fbb610f1a0ae88d28d001194");
setManifestid(1643210, "8526987047835682522", 0);
addappid(1990860);
addappid(2321800);
addappid(2371620);
addappid(2517160);
addappid(2517170);
addappid(2651720);
addappid(2651740);
addappid(2651750);
addappid(3596770, 0, "ca8672e87bb66a5095fa0d3bd263d23d78ee88ee808938b6b0df4c0abbbb0cd2");
setManifestid(3596770, "4482977239842637557", 0);
addappid(2841840);
addappid(4062860);
addappid(513710, 0, "490737566db1c843800690df604ab8b78b767a46299e85da9971068c309e5447");
setManifestid(513710, "4489053399482449897", 0);
addappid(513711, 0, "a4217026617fd23bbc1b544c3160c7c7e5157bc3cfcd825b8dbd1c6d0513c3b4");
setManifestid(513711, "8053859966929214465", 0);
addappid(3792580);
addappid(4139450);
addappid(4369750);
addappid(413150);
addappid(413151, 0, "ff71699a17787b798d901cb27398556eb69a498b690b4392b2ffedcacc1019ff");
setManifestid(413151, "1289391404978285152", 0);
addappid(413152, 0, "c65e7919242bdcb29efd9551af381e9b6f5d828ac7382cec83f1d8459aaf3fdf");
setManifestid(413152, "2235726939199153098", 0);
addappid(413153, 0, "d1e04015717ef68e43064bd29a027c3309b47bd156d0494c7d4dff56a971e3c7");
setManifestid(413153, "4264972535478467767", 0);
addappid(440820);

here there

#### Comment 4 by `OpenSteam001` at `2026-05-03T12:46:59Z`

alright, I will fix this in the next version. please test it in the upcoming release.

#### Comment 5 by `GanXinn` at `2026-05-03T12:47:43Z`

Also, do you have any sponsorship channels available here? I would like to offer financial support for your technology to assist with the continuation of your work.

#### Comment 6 by `OpenSteam001` at `2026-05-03T12:55:10Z`

I really appreciate your kindness, but I don't have any plans for sponsorship or donations at the moment.

#### Comment 7 by `GanXinn` at `2026-05-03T13:02:10Z`

OK. If there are any changes to the plan, you can leave a message here at any time.

#### Comment 8 by `OpenSteam001` at `2026-05-04T04:05:30Z`

@GanXinn please try the latest version

---

## Issue #10: my friend, how to use the function of the achiechivement?

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `hg94692208`
- **Created:** `2026-05-03T14:30:54Z` | **Updated:** `2026-05-04T13:07:02Z` | **Closed:** `2026-05-04T13:07:02Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/10

### Body

Is this feature under development?

### Comments (3)

#### Comment 1 by `OpenSteam001` at `2026-05-04T02:16:40Z`

yeah,in the next update,we can retrive stats by spoofing steamid 

#### Comment 2 by `OpenSteam001` at `2026-05-04T03:34:56Z`

> > yeah,in the next update,we can retrive stats by spoofing steamid
> 
> Is it same as steamtools, just a local achiemevent?

right now, achievement cloud sync has to wait until the cloud save issue is fixed.

#### Comment 3 by `OpenSteam001` at `2026-05-04T04:10:09Z`

year,It’s within my plans.



---

## Issue #11: Debug Version Fails to Unlock Game

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `Temlpe`
- **Created:** `2026-05-03T16:30:28Z` | **Updated:** `2026-05-12T05:09:47Z` | **Closed:** `2026-05-12T05:09:47Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/11

### Body

[opensteamtool.zip](https://github.com/user-attachments/files/27321050/opensteamtool.zip)

The tested title is Train Sim World® 6. This game has over 150 DLCs and requires a large number of manifest requests. During the download process, there was no progress after a long wait, and Steam eventually crashed. The attachments include Lua files and program logs.
The manifest uses steamrun.

### Comments (23)

#### Comment 1 by `Temlpe` at `2026-05-03T18:03:50Z`

My current Lua script may fail to download the game properly. You can test with another Lua script for the same game.
This game is Train Sim World® 6, APPID: 3656800

#### Comment 2 by `OpenSteam001` at `2026-05-04T02:12:51Z`

can you send me the 3656800.lua file

#### Comment 3 by `Temlpe` at `2026-05-04T04:51:20Z`

> 你能把3656800.lua文件发给我吗？

[3656800.zip](https://github.com/user-attachments/files/27330040/3656800.zip)

#### Comment 4 by `Temlpe` at `2026-05-04T05:03:32Z`

I just tested using v1.4.0 to unlock 3656800.lua, but it still crashes and exits unexpectedly during downloading.

#### Comment 5 by `OpenSteam001` at `2026-05-04T05:11:20Z`

on my PC, my logs show that after requesting many manifests, I get 403 forbidden by wudrm.
can you send me your current log file?


#### Comment 6 by `Temlpe` at `2026-05-04T05:19:10Z`

My log is in the first reply at the top, in the file named opensteamtool.zip, which has already been uploaded.

#### Comment 7 by `OpenSteam001` at `2026-05-04T05:29:37Z`

> My log is in the first reply at the top, in the file named opensteamtool.zip, which has already been uploaded.

that comes from old version,i need the log file comes from the latest version

#### Comment 8 by `Temlpe` at `2026-05-04T12:30:36Z`

Since using the-Debug version to unlock 3656800.lua and downloading the game crash flash back, I cannot unlock any more games using the-Debug version, and there is no such problem using the-Release version. This is the log that the-Debug version cannot unlock the game.

[opensteamtool.zip](https://github.com/user-attachments/files/27358563/opensteamtool.zip)

#### Comment 9 by `OpenSteam001` at `2026-05-04T13:01:33Z`

> Since using the-Debug version to unlock 3656800.lua and downloading the game crash flash back, I cannot unlock any more games using the-Debug version, and there is no such problem using the-Release version. This is the log that the-Debug version cannot unlock the game.
> 
> [opensteamtool.zip](https://github.com/user-attachments/files/27358563/opensteamtool.zip)

have you tried using the debug opensteamtool.dll with release versions of dwmapi.dll and xinput1_4.dll?does it still not unlock properly?maybe i should add more logs
btw,you should open steam console and run the app_status cmd to check the license status, instead of just relying on what the steam library shows.

#### Comment 10 by `Temlpe` at `2026-05-04T13:21:15Z`


Yes, it still cannot unlock properly. However, it works fine and unlocks successfully when using the release versions of all DLL files.

] app_status 3656800
AppID 3656800 (Train Sim World® 6): 
 - release state: released (Legacy Free Sub,)
 - owner account: 0
 - install state: uninstalled
 - user config: "internal"
{
	"DisabledDLC"		"3663860,3663680,3663670"
	"language"		"schinese"
}
 
] app_status 955900
AppID 955900 (Amazing Cultivation Simulator): 
 - release state: released (Legacy Free Sub,)
 - owner account: 0
 - install state: Fully Installed,
 - install dir: "E:\SteamLibrary\steamapps\common\AmazingCultivationSimulator"
 - mounted depots: 
   955901 : 2.14 GB (manifest 1652931289589496880)
   1446730 : 378.30 KB (manifest 8455975255050325821)
   1701600 : 278.60 KB (manifest 6746209964332676910)
 - size on disk: 2145617619 bytes, BuildID 17074448
 - update started: Thu Jan  1 08:00:00 1970, staged: 13/13 MB 100%, downloaded: 9/9 MB 100% - 0 KB/s
 - update state:  ( No Error )
 - user config: "UserConfig"
{
	"language"		"schinese"
}



#### Comment 11 by `OpenSteam001` at `2026-05-04T14:00:50Z`

debug or release version?Legacy Free Sub means we successfully unlock,but it just doesn't show up in the library, just like Spacewar (480).you can still install it via steam://install/3656800

#### Comment 12 by `Temlpe` at `2026-05-04T14:04:52Z`

After testing, Steam:// install/3656800 cannot be installed, showing no license.

My current situation is that debug cannot unlock the game, release it can unlock the game normally, so it is very strange


#### Comment 13 by `OpenSteam001` at `2026-05-04T16:14:51Z`

i will add more diagnostic logs in the next version. as for the manifest request issue, i haven’t found a better solution for now.

#### Comment 14 by `OpenSteam001` at `2026-05-06T05:31:40Z`

@Temlpe please try the latest version

#### Comment 15 by `Temlpe` at `2026-05-06T08:20:58Z`

[log.zip](https://github.com/user-attachments/files/27431316/log.zip)

This is the log I got using the latest version of debug. I still cannot unlock the game using debug version at present.

#### Comment 16 by `OpenSteam001` at `2026-05-06T09:02:28Z`

found what's causing the unlock failure, i will try to fix it in the next update.
just to confirm, does the latest release build still crash for you during download?

#### Comment 17 by `Temlpe` at `2026-05-06T10:19:38Z`

It will not crash and can be downloaded normally. It is very good.

#### Comment 18 by `OpenSteam001` at `2026-05-11T12:05:43Z`

@Temlpe please try the latest version and see if the issue is fixed.

#### Comment 19 by `Temlpe` at `2026-05-11T15:40:43Z`

<img width="700" height="350" alt="Image" src="https://github.com/user-attachments/assets/9a5f6f40-08fc-4a1e-b494-88c0728fa341" />

The debug version can unlock the game, but there will always be a reminder of an unexpected error (0x 3056) when Steam starts.
The log has been uploaded to opensteamtool.zip.
[opensteamtool.zip](https://github.com/user-attachments/files/27602250/opensteamtool.zip)

#### Comment 20 by `Temlpe` at `2026-05-11T15:51:13Z`

@OpenSteam001 
There is no problem. This error is reported because my steam file was tampered with by other applications. Now it has returned to normal and the problem I fed back has been solved.

#### Comment 21 by `OpenSteam001` at `2026-05-11T15:56:59Z`

does the unexpected error pop up before the steam window appears, or after steam has fully loaded into its main interface?what happens after you click on this option?

#### Comment 22 by `Temlpe` at `2026-05-11T15:59:03Z`

> does the unexpected error pop up before the steam window appears, or after steam has fully loaded into its main interface?what happens after you click on this option?

The reason has been found out, because my Steam file was tampered with by other applications, which is not the problem caused by OpenSteamTool. I have restored the Steam file to normal.

#### Comment 23 by `OpenSteam001` at `2026-05-11T16:00:22Z`

got it,glad to hear the issue is resolved 

---

## Issue #12: Are there any plans for future versions to make importing Lua configuration files take effect without restarting Steam?

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `B-I-A-O`
- **Created:** `2026-05-04T11:41:16Z` | **Updated:** `2026-05-05T07:14:51Z` | **Closed:** `2026-05-04T12:58:05Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/12

### Body

Are there any plans for future versions to make importing Lua configuration files take effect without restarting Steam?

### Comments (3)

#### Comment 1 by `OpenSteam001` at `2026-05-04T12:05:50Z`

no plans for this.

#### Comment 2 by `B-I-A-O` at `2026-05-04T12:08:22Z`

Okay, thank you for your reply.


#### Comment 3 by `idkjace` at `2026-05-05T07:14:51Z`

i've done this, you mean when adding lua to the folder it will instantly appear on library right?

---

## Issue #13: Endpoint down.

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `Midrags`
- **Created:** `2026-05-04T16:08:48Z` | **Updated:** `2026-05-06T05:31:14Z` | **Closed:** `2026-05-06T05:31:14Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/13

### Body

The endpoint for manifest.steam.run is down, doesn't work anymore.

### Comments (1)

#### Comment 1 by `OpenSteam001` at `2026-05-04T16:12:22Z`

refer to https://github.com/OpenSteam001/OpenSteamTool#configuration-optional
you can set the url to wudrm

---

## Issue #14: setManifestid doesn't work correctly.

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `JackRipper-Rips`
- **Created:** `2026-05-04T17:56:58Z` | **Updated:** `2026-05-22T05:06:40Z` | **Closed:** `2026-05-06T15:35:09Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/14

### Body

When having lua's with setManifestid for depots in them they still show as having an update available.

I have managed to get one game to stay on a version by editing the lua to remove the setManifestid and add it back, but this doesn't seem to work for all apps.

### Comments (7)

#### Comment 1 by `OpenSteam001` at `2026-05-05T01:16:31Z`

i will switch the implementation method in the next update

#### Comment 2 by `OpenSteam001` at `2026-05-06T05:24:24Z`

please try the latest version

#### Comment 3 by `JackRipper-Rips` at `2026-05-06T12:51:40Z`

Is it supposed to auto pin based on the lua?

All games that were added at some point have a setManifestid line, most including the size but they are all showing an update available.

I somehow managed to make stardew valley become fixed with the older version but I can't replicate it on other games or figure out why it actually worked for this game. I also cannot get it to detect an update at this point either.

#### Comment 4 by `OpenSteam001` at `2026-05-06T14:04:53Z`

I’ve used the simple pinApp(appid) function in Lua for manual pinning. It can lock a game and hide the "update available" status.

But from my previous tests, auto-pinning based purely on the Lua script may break game integrity validation. Also, the "update available" label showing up doesn’t mean an actual game update will be applied. Many games still have their manifest locked in the background even with this status displayed — this behavior is actually normal.

If you actually succeed in updating a version-locked game by clicking the update button, please let me know.

If my understanding is incorrect, please let me know what your expected behavior or scenario is.

#### Comment 5 by `JackRipper-Rips` at `2026-05-06T14:39:09Z`

I have to apologize, It seems from further testing that the 'update' was actually a downgrade back to the version in the lua... It seems that original tools had updated the games and the shown update that was there and being applied was actually forcing back to the version from the lua.

It was hard to notice on many games as they do not specifically list a game version, but just tried back and forward with Necesse and stardew valley using multiple different luas and depot manifest gid's and all seems to be working.

The only actual 'issue' I can see is that regardless of the build/gid specified and downloaded steam always indicates the latest build is installed. This is obviously visual only.

This now matches the expected behavior (if the update is blocked it shouldn't display/force anything in order to play)

#### Comment 6 by `OpenSteam001` at `2026-05-06T15:35:09Z`

glad to hear everything is now working as expected.

#### Comment 7 by `darkesth2o` at `2026-05-22T05:06:40Z`

i just came across this topic. I was able to disable the lock and was able to update the game in steam. Is that suppose to be possible?

---

## Issue #15: Denuvo errors.

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `eden-clyxe`
- **Created:** `2026-05-06T01:20:24Z` | **Updated:** `2026-05-07T08:03:17Z` | **Closed:** `2026-05-07T08:03:17Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/15

### Body

Is it common if Denuvo error is still appearing even if the LUA has been added and the game has been downloaded?

What are the possible solutions for this?

### Comments (1)

#### Comment 1 by `OpenSteam001` at `2026-05-06T05:04:56Z`

denuvo requires appownershipticket and encryptedappticket

---

## Issue #16: the fake games has been updated, but than Steam download page view No internet connection

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `GanXinn`
- **Created:** `2026-05-06T05:00:31Z` | **Updated:** `2026-05-07T08:03:47Z` | **Closed:** `2026-05-07T08:03:47Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/16

### Body

the new question, the fake games has been updated, but than Steam download page view No internet connection, must be uninstall the fake game only than can it was replay download. we try use the new ticket & manifest & Key, still the same.

### Comments (1)

#### Comment 1 by `OpenSteam001` at `2026-05-06T05:24:12Z`

please try the latest version

---

## Issue #17: After using it, why does Steam sometimes fail to open, and only after clicking many times can it be opened?

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `G9963`
- **Created:** `2026-05-06T05:14:08Z` | **Updated:** `2026-05-06T05:27:02Z` | **Closed:** `2026-05-06T05:27:02Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/17

### Body

After using it, why does Steam sometimes fail to open, and only after clicking many times can it be opened?

### Comments (2)

#### Comment 1 by `OpenSteam001` at `2026-05-06T05:17:44Z`

i need more details and logs to check this since I can’t reproduce it.

#### Comment 2 by `G9963` at `2026-05-06T05:19:42Z`

第一次写入数据是可以的，但当第二次写入数据时，就会出现 Steam 无法打开的现象。

---

## Issue #18: Multiple Clicks Required to Launch Steam

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `G9963`
- **Created:** `2026-05-06T05:27:57Z` | **Updated:** `2026-06-02T09:00:08Z` | **Closed:** `2026-06-02T09:00:08Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/18

### Body

After using it, why does Steam sometimes fail to open, and only after clicking many times can it be opened?
Writing data once is fine, but when writing data a second time, the phenomenon of Steam not opening occurs.

### Comments (22)

#### Comment 1 by `OpenSteam001` at `2026-05-06T05:34:24Z`

i don’t know what you mean by Writing data.please use the latest debug version of opensteamtool and send the logs from the opensteamtool folder.

#### Comment 2 by `G9963` at `2026-05-07T00:34:32Z`

<img width="597" height="476" alt="Image" src="https://github.com/user-attachments/assets/899dda8a-33c8-4c5f-a205-93991e340551" />

Now a new problem has appeared: the size is not displayed during download

#### Comment 3 by `OpenSteam001` at `2026-05-07T01:32:30Z`

please share your lua file

#### Comment 4 by `G9963` at `2026-05-07T06:20:19Z`

addappid(227300, 0, "4efc6eb3aea74680b954e5b88327ec42ef52984cb390f9dc905aab42a4ae6652");
setManifestid(227300, "6948696437249566049", 0);
addappid(1056760, 0, "1e46ab2ee8de2d7e67a7c961d64814862e8323729f0be7deeb7f9ac75820e83e");
setManifestid(1056760, "1539667470157916022", 0);
addappid(1056761, 0, "0407379a627760ba025f05a1d3ea50ce1bb0dfc7b8491b768b688b225e05e2c4");
setManifestid(1056761, "4671341810091804714", 0);
addappid(1068290, 0, "1107c219b4ea21a4ac372e06a6a62dec61bcd18479e1ac038b0a6ad52cb6a3c8");
setManifestid(1068290, "1067637122708666818", 0);
addappid(1117140, 0, "416b302255b34e7a36475012121166f0bdeeabec65ad6819ac2f7f36535d041f");
setManifestid(1117140, "7178260226727326542", 0);
addappid(1159030, 0, "7817bf09d17d1f4323c498b4dfba69731fe237a79c1880d2d5d5ffa631795084");
setManifestid(1159030, "1121503996381158582", 0);
addappid(1209460, 0, "f0e1ecc5f7ea5b844363c51ecf8ba76ab4f0166bbbb36f93e51a45134426a924");
setManifestid(1209460, "6703643347519484958", 0);
addappid(1209461, 0, "b7f8219f8fed4e94ff74b2b35e16da761eea7fd3e9ef505d77a90e4208cd050a");
setManifestid(1209461, "3324815250320656782", 0);
addappid(1299530, 0, "b2782485e3ba8e8c186d72a545cc77af9a7f535768efd8f7be77f8486ac1e6fa");
setManifestid(1299530, "2379835362999603702", 0);
addappid(1415700, 0, "4e2401eead464d941dad26b180105b715e5d5116066c00176789f32001b6ad59");
setManifestid(1415700, "4489366073136472613", 0);
addappid(1650650, 0, "18a31f4193d242da5acc55e09f2959070cfe4a0260c63766f4b90962382a4f26");
setManifestid(1650650, "923355335401043994", 0);
addappid(1704460, 0, "38c81d058e71a846f9021921aa37ddd348f9af87fd48670737deef33385cc2f9");
setManifestid(1704460, "5696023247663018301", 0);
addappid(1918370, 0, "33151097e4f013798a168cca80b589372225a7ac4c36f618632464a0f38629d2");
setManifestid(1918370, "657377999788582318", 0);
addappid(1967640, 0, "12ad16eb6961ac01cbbb168c905eef4913188ee2ff7ee94083de1399ea9a1b08");
setManifestid(1967640, "8368596210107716972", 0);
addappid(1967650, 0, "8ef5c45e8e7037babf87a4985e6dbff0963fe9fbce85cea103fec9e58701335d");
setManifestid(1967650, "739091211669558842", 0);
addappid(2004210, 0, "c9d6379e66ca8737ffb17de5f52a289094a0fef253746a049d15576d849d6235");
setManifestid(2004210, "8520980875780472701", 0);
addappid(2193220, 0, "b215faf14c32591707fbef62e913ce317843165ca9b2927ccd681a0509c2b817");
setManifestid(2193220, "3225902090318410395", 0);
addappid(227301, 0, "1baf18f6181ad3f9ce663dab07f93ba0f3f5194c82b64785e4cd9f63f3a56b28");
setManifestid(227301, "5999309292463677197", 0);
addappid(227302, 0, "edfb6f81d8ec91175145051344fdf788840b2235df88cca912a7602de47f54af");
setManifestid(227302, "4332931460395733383", 0);
addappid(227310, 0, "b06666dc044784f4331b6572132630cb7b36fd1c83688aa215f808fc8460729d");
setManifestid(227310, "5041085221802867622", 0);
addappid(2371170, 0, "1fcd77106389d142c555008bba4ce9bff600547c679de34c5193180067dbc949");
setManifestid(2371170, "5017340455997296962", 0);
addappid(2455690, 0, "aaca7608313f96a5a2ce8adc1e5ad98340690c6f2ed4c506d4efc67be45c2f31");
setManifestid(2455690, "7895863578875893287", 0);
addappid(2569750, 0, "27584c1ad2058a5cc6660a7728f2a7d7901d9ed31f8f6fe15d4500aac2554d32");
setManifestid(2569750, "7050590935326206917", 0);
addappid(2579670, 0, "ef02b23e6509e898231b08901860784e12be5be0480fec8e271171d7c79c1528");
setManifestid(2579670, "1464287371127825179", 0);
addappid(258460, 0, "a3f49706464f613855bdb86f4aa8ad16370390f18c059398495dbd76e22bae01");
setManifestid(258460, "7921356351300426751", 0);
addappid(2611740, 0, "72f023418f51891b17a771cd733b110c092a6a17d8dddbecc476f0fdc506fcfd");
setManifestid(2611740, "5009768597697504470", 0);
addappid(266930, 0, "f4d470f5465831a9dd38238f63c9cb1dc198f2c71fbfd95ec811c3d536083afb");
setManifestid(266930, "3283532009505007756", 0);
addappid(266931, 0, "e7e3ea706608c68f2c98adad6195b9e99224b03a061dab06708283110249b71e");
setManifestid(266931, "4309460561061129218", 0);
addappid(2780800, 0, "3e7a55f4a90a70ff249cbab7994485d13859bfb8922f22265b09b21f4b25b19c");
setManifestid(2780800, "6125692916729941617", 0);
addappid(2833100, 0, "c4a281a6503a6911a8ed7f583a3bcfcd95738ed8f9302533c3fc53a24199ed5e");
setManifestid(2833100, "5415401881972765138", 0);
addappid(292320, 0, "90f9db92d02b768332a169e698883316b4f8390294a000dbb728bf8db4bb6ea6");
setManifestid(292320, "6527425934994182475", 0);
addappid(2932420, 0, "1bb65d2da60e4acf76f3539c02dc2a89ca727e99a4276f7c7dc3084abe451f46");
setManifestid(2932420, "8290080232077515320", 0);
addappid(297790, 0, "0233fe7dd02c1e88ba24e3f1d37532b77a850bf9ab456d7ebc6277b8a40360ef");
setManifestid(297790, "8979825731496411430", 0);
addappid(297791, 0, "59ec65b036441b6041336c12e035f557aa24ec9a76339b833b97eea3bc599f5f");
setManifestid(297791, "7907072597469392319", 0);
addappid(297792, 0, "bdfd47562c2dbc16d82fd2874062d5ec0719c39f0e4651a024750b36efb56aeb");
setManifestid(297792, "2957245413978440635", 0);
addappid(297793, 0, "6884199428ed7ac5db8a1c7fce8fff2dfe0b9c64f83bc5e2c5983a055e7b31a3");
setManifestid(297793, "2905133123341935477", 0);
addappid(301180, 0, "1392869053d38e8512ccf586fafc2dcf914a4a7e5eb73c11b4ce7a5f0dbc19a6");
setManifestid(301180, "380357946844704080", 0);
addappid(3034940, 0, "6169b53b430db7a91db51a83ed73aa01c33f330c9f34ce1c67742a678b43b561");
setManifestid(3034940, "2502892389353986377", 0);
addappid(3034950, 0, "97726a24a42f14c92d1be5d998742e20c7dfaebe3c517719c0406100e472dbc1");
setManifestid(3034950, "3942582452463801047", 0);
addappid(3035040, 0, "265987b6be428d11dfc1ce48fabe6cd08e1382d83f8f4fea2b873f5bf04413cc");
setManifestid(3035040, "230683164030405047", 0);
addappid(304020, 0, "da29a5daa49c3470f56dd4cac21ad1ad4e1b4a3fa9c9d0ba84936ec1b14f81ec");
setManifestid(304020, "7623190349550009080", 0);
addappid(304140, 0, "3eda1b6792cc2682797d1c86e5d38cb50fa601d5f2f62d367ab00b03254e23a9");
setManifestid(304140, "8467607110335293908", 0);
addappid(304210, 0, "ca10ce279520e0e9a9d898a436497106b4dbb5afd82e990c56309ea5f6ea7f16");
setManifestid(304210, "4860658739016211282", 0);
addappid(304211, 0, "0aca8cf58b08cbc0381262d0e6ba19d5dccb4aebd904243553cb8fab44358890");
setManifestid(304211, "5999359468502785165", 0);
addappid(304212, 0, "e4eb05d826bd438b1cf3adbd187291b77b593745a3d9cb20a415c85cfc380bb6");
setManifestid(304212, "5397445266170240609", 0);
addappid(304213, 0, "faf0dd632893269bcc953ed6acba65f4cc31d09fbf7ba4d52c73e21bf5f5f5d2");
setManifestid(304213, "4371874931215817064", 0);
addappid(304214, 0, "884afba8823c2c7f29594929bea51b3b4d104c94d1eed509f7cbb74e6879a4b9");
setManifestid(304214, "5664607073299318301", 0);
addappid(318500, 0, "d4684f2f1f482c5946d5ee03422739c055a78754c205f6817efe66c40a028bd0");
setManifestid(318500, "7202789966674546018", 0);
addappid(318510, 0, "70f48e349fc6d019a92411b5390a3ca0ea301ced3b96a234ce62b843a9aaf5a2");
setManifestid(318510, "7992617693705249682", 0);
addappid(318511, 0, "a2af29b1f466408287baa92fe53a054c5edee9ad5bbcbbd31c518a6af9664281");
setManifestid(318511, "4628475804235513753", 0);
addappid(318520, 0, "2c83753aedd232b4abaadc6192612fb42037a951ffd0c5a7704f6049f90e6fc0");
setManifestid(318520, "5568977514805005034", 0);
addappid(318521, 0, "e86fdf8ee51e4b5f471c801c2685c034bf527852dd45e2b7875a1148bad09920");
setManifestid(318521, "483676476628106674", 0);
addappid(347190, 0, "6e38118275d80be4547dbc47591536f9115b7371c9740190eb84e9b28ea2cf4a");
setManifestid(347190, "2376290245923035824", 0);
addappid(347210, 0, "c6f97f2a29f4373af3f5f4288de1c7652edaf2ccdc83d19b0908abdb920699c7");
setManifestid(347210, "8538423298506949843", 0);
addappid(347211, 0, "3e727c3f2459b02345df4ba755343cc85e568f11e00d2921a6ae7a3eaaea80ea");
setManifestid(347211, "8493126685151868489", 0);
addappid(347212, 0, "d45d628eb639b8998835fd40634312e5b41366ab44f7041d4e712934c6687753");
setManifestid(347212, "280180584531605044", 0);
addappid(347213, 0, "891169b29f28bd734fcd67f7711d95cbb9d6f8ebf9a9dfe0bbd257a4b0505ccb");
setManifestid(347213, "1648858371444446407", 0);
addappid(388470, 0, "a729fbd028cfa164dba072e2c6c9ee3c1766f0c59f99b4a208f3e8e3b87e2702");
setManifestid(388470, "4716220128845186726", 0);
addappid(388471, 0, "f3a39ad83fc8e32da3e0cb5795388a19c1b9ffa33408f14dbc6a8d00324f5d08");
setManifestid(388471, "763490717740367964", 0);
addappid(388472, 0, "aeb199820883929e63403f977bbc64a9074e190bc15e9c63c69c62b207828d8c");
setManifestid(388472, "5261877216088621057", 0);
addappid(388474, 0, "77991e467d4682641e5ce0cecec31522985864eb6fb73ed256452da4406a536e");
setManifestid(388474, "7023847166734251609", 0);
addappid(388475, 0, "ab0619b51d856c6c0de489a9bb68bc90dd7719b154438352d22ca0d3cb19bcb1");
setManifestid(388475, "5508406148406286721", 0);
addappid(388476, 0, "87711c8a894df742f5b3b2bef8de98b514577fd683c89d40d2341bcfef24ddef");
setManifestid(388476, "5959653895141705458", 0);
addappid(388477, 0, "68c0c97eb4e09492c0a3e486fb76265f9e16869ccbb5dda4bf6d4025d075724c");
setManifestid(388477, "318719124303882667", 0);
addappid(388478, 0, "37e441d79e75d5e2fc7af4075ea3afbb4309ce05a27fc63f81419867ee29cc84");
setManifestid(388478, "614205605403850615", 0);
addappid(388479, 0, "dbe25d6a318f8f1c1596ed31f20e1b46d80d8a8c6bd6132d1de4aacee59e3c4f");
setManifestid(388479, "2087101940542741745", 0);
addappid(461240, 0, "fa0637146d19b8b2d950139cf43a17d6e9cb310e1890e6b51bbd8c0dd7a86667");
setManifestid(461240, "7432566952650997396", 0);
addappid(461241, 0, "7646ba3063910ff501e7eaf351220bbca90e90966948eab097163537b4b4094e");
setManifestid(461241, "4905364748903397876", 0);
addappid(461242, 0, "55b64424abcb936aa720b487af255b65658fb43250fda2182e3e9a78db56eeae");
setManifestid(461242, "5400260333145696346", 0);
addappid(461243, 0, "ec1615229bc77d971fe9d99fddb9ea4208b87edad45b7d374724592b13409b73");
setManifestid(461243, "7217290017793550202", 0);
addappid(461244, 0, "5179b4667e35b10483b6e4d6e920cae7aa1466119c369d60f817daf39a182b6b");
setManifestid(461244, "8722492570923931470", 0);
addappid(461245, 0, "d8594320bae45917c8c163c392d336c6b2434a7864476f0a362522a401769aeb");
setManifestid(461245, "627390679225060384", 0);
addappid(461246, 0, "478e411d19999bd79bb97f6bdfd26bcde124255f77758980b6b1eb5b941ebee3");
setManifestid(461246, "6215803422112305490", 0);
addappid(461247, 0, "85e8e82506156b32a06db9dcc41e42060f78434b047c7ce8e24b9757efe117fd");
setManifestid(461247, "2564821458389052219", 0);
addappid(461248, 0, "170a233de5371a3103a336b9e16c8af6af2231301cbe72d3c95defa393526e62");
setManifestid(461248, "9211433779081099616", 0);
addappid(461249, 0, "1d99a3412d2a4c03edeeeb15e8a0a8058556a2982f93ea3d90ded2a92c289dce");
setManifestid(461249, "1714236825747095403", 0);
addappid(526950, 0, "cc767e163423b6b03dc66f7c695212b4deb1978c89bb0000a4427db2a39bcf0d");
setManifestid(526950, "2333631855110248746", 0);
addappid(531130, 0, "2009ea02e74e2e3438c16df3475863ac4fea7a409bef60a339fad9781f1b3185");
setManifestid(531130, "3622358445296094469", 0);
addappid(531131, 0, "3cac01adc92d11de7a91d5e413a3762670847261f8cf7bb131faec3ba9b99db3");
setManifestid(531131, "620015009428909093", 0);
addappid(540720, 0, "b3f6c3fbc60c3b5ebafb8b7d8f80a3b1985e8958f41920fd4f12777d266a90f5");
setManifestid(540720, "1646764676298902558", 0);
addappid(540721, 0, "273635bd103f2ca132ec8ca31f65b805ee59b498741edeea4a037d62edb1f9e4");
setManifestid(540721, "5995400305895737089", 0);
addappid(558240, 0, "998330b0c6bf49c43a810186d568047bce0cca54226dec5195eaef5f1e06d997");
setManifestid(558240, "702960128756830977", 0);
addappid(558241, 0, "3f1d8d6a37ec6ac17285059ac7ffceaac561e83b78c5e3f8c19159393a0fcb1c");
setManifestid(558241, "7516040781686027632", 0);
addappid(558242, 0, "7748a8e37c27b371b7692d2ad50f4d210e8c3bb6683047a4b97774c89bfd247c");
setManifestid(558242, "5361107034067998893", 0);
addappid(558243, 0, "84f20ef511071ab8920d5d2a1396660e156023cfa9dbb74ab956dbc58fbeba8e");
setManifestid(558243, "7485045655295992031", 0);
addappid(558244, 0, "9719afc41fd0ac583693e96fb57d47629e70b466ed8e1ba653f9e584741551ff");
setManifestid(558244, "6097365672744115855", 0);
addappid(558245, 0, "78a96462ea125cfa8fcc98f7832146f9e1e8a3205a57b18773cd243b535f47ce");
setManifestid(558245, "553771190614744972", 0);
addappid(876980, 0, "cf85cedf09ec405f21338fce1cf9efa360710fd5be02c97420b2534d871680bd");
setManifestid(876980, "6406937035159279794", 0);
addappid(909640, 0, "93a0622d37996d65d3ebccfe109847c6be9118dcb5f980bb5d317d29c89f4616");
setManifestid(909640, "1919550032765055462", 0);
addappid(925580, 0, "aec0bb982622c145e437172016f65040db8b8d005d7de9ddff758f292f035ab1");
setManifestid(925580, "2696196522076457477", 0);
addappid(925650, 0, "754a3ef9021990cf28a11008df0387fb87e9b799e83ad10090edc69bf0bbc276");
setManifestid(925650, "135950957944302344", 0);
addappid(933610, 0, "ddec5ac79ef43babb022170583cf8dde89b8806caccfca75ead38d8adf53ee3f");
setManifestid(933610, "5991883449228130297", 0);
addappid(980590, 0, "e94dd3368f57beea8e661d243f7106b88befdd6e6f448810fa65a00de6a2300f");
setManifestid(980590, "3465626021269207986", 0);
addappid(980591, 0, "5f01151bee644c449f49705841a63539f3c18cface0c0475f004a8d766595ebf");
setManifestid(980591, "7545485906113247155", 0);
addappid(980592, 0, "6938e01c6c62fc7cf4492da3d71ae843704d183710e00f3f5b853dc6facd4d42");
setManifestid(980592, "3931725649050572730", 0);
addappid(2604420, 0, "322d1b2e394c5b4a188fffc43809b8f8c4bb9c260e14a27c24ea217a4cb26a0c");
setManifestid(2604420, "4168580481725037119", 0);
addappid(3323360, 0, "3759b4df13b1da02928e0a58473807f4ddc07f9b1f3513dff867458136e36715");
setManifestid(3323360, "6312086033646729789", 0);
addappid(3323350, 0, "f052b8b9da688d69eb6b7d9162ddf68fb0caa23dcb84a22cbf5f4125399db031");
setManifestid(3323350, "470794840861341618", 0);
addappid(3354860, 0, "7ab4299e2db99a337ec4ecbda76dcd0530766e8c3790e8a0419e98f8847fa833");
setManifestid(3354860, "3319782812285912884", 0);
addappid(3335300, 0, "2a256b173394ae795423eeb99d57400944ea92248ee22379541c4f63b5e5273c");
setManifestid(3335300, "803517503413443551", 0);
addappid(1456860, 0, "d686ee647b9eb5e7fcd89fd7c82e7b0d201e7ca7402129d7e2de233b8bffcf8e");
setManifestid(1456860, "61394928207200532", 0);
addappid(3872920, 0, "b8e6dce270a9c23586386a0b33b8815e9ca3dfaf0c0061353832ef483047ea1e");
setManifestid(3872920, "1123451156927013286", 0);
addappid(3977520, 0, "7aaa899d41f514cf7cb89c490327d090fd2b07fb94d058ead93b4656b71bb09b");
setManifestid(3977520, "6287716840700711608", 0);
addappid(2780810, 0, "c68b6cdbf16729474fb886f2a7d3a77f113ed7d4f606b0001144a95591035627");
setManifestid(2780810, "6257723139083764035", 0);
addappid(4159240, 0, "904248995cb6ad9e37ff4571f34b9b6a7f9ad213b63aed13fda017cd070c8bc0");
setManifestid(4159240, "2587848077194228934", 0);
addappid(2780810, 0, "c68b6cdbf16729474fb886f2a7d3a77f113ed7d4f606b0001144a95591035627");
setManifestid(2780810, "6257723139083764035", 0);
addappid(4159240, 0, "904248995cb6ad9e37ff4571f34b9b6a7f9ad213b63aed13fda017cd070c8bc0");
setManifestid(4159240, "2587848077194228934", 0);
addappid(4348650, 0, "91bb5110513cc294bb6c83abbc92ad36f742a1c2069803635f24322c383d5617");
setManifestid(4348650, "657738104977795892", 0);
setAppticket(270880, "a001000004000000a3a4025c010010012022040030a815b70605a8c000000000c5a7f9694557156a0100a68c00003d00ce6c06000000d86c06000000d96c06000000e26c06000000a67106000000469a06000000f6df060000007c130700000066f1070000004c4208000000d45508000000d491080000006aa60800000038fb0800000042780900000056720a00000072360c00000062850e000000beb00e000000787d0f000000706b10000000f0db10000000960811000000728b11000000b0bb110000007e74120000007f7412000000aade120000000a9a150000000b9a150000000c9a15000000965d16000000d08c16000000ecbe18000000ac5d190000004c121a0000003a3c1b00000088a21b000000c03b1d0000004a061e00000090f01f0000009a622100000072b7210000002a2c220000001e74220000003e1223000000306a24000000626a24000000c2d0260000003e72270000002643280000009ed42800000050812900000076ab29000000d0672c00000068a72c000000e4f72d000000202a2e0000006a013000000062ee31000000a2183b00000000008f0406a59c060a7d89f9eebf6f9e2d214547a1482770d7383cd294e7a5d8d1caabbb83a3f6ac00a13aa2ef50ed9e5f7d7d5ec374a93d85f68852943d02cb3e6a128638ca5b271aae23d9b62873c1bd3eadd2bf4435f481aaa5d85e32e0742a37780df0b45d6d3e0471c8686be6232d586184d0fa203b6f05fb273a504fa4c925");
addappid(949230);
addappid(949231, 0, "eadf0796a624164bd8838fc14a95bd34b9c41e87048bbb4a23b86f0b77c1fb67");
setManifestid(949231, "3842048280004794439", 0);
addappid(2887600);
addappid(2427746, 0, "0942886d7a2f91351b71e76ac8bb8f6f6aa4379ded6936690fb219345679a50b");
setManifestid(2427746, "3599726097608043890", 0);
addappid(2427745, 0, "3ab8a19fe1ec5a750b6a807a30203880c99504c321500a7e64e18c361e7cce0f");
setManifestid(2427745, "3710823592724179000", 0);
addappid(2427744);
addappid(2427742, 0, "10f591eaa4714450e076677b7e7769008213ced4a34ee7d8680ab9e56ef4fe49");
setManifestid(2427742, "7552307450690748413", 0);
addappid(2427741, 0, "d2166f8c2e87ec7b0900a190c9cc19ee010fdd65fd616e23a0f5e7c86ab7f6b4");
setManifestid(2427741, "438974973343020455", 0);
addappid(2427740);
addappid(2427731);
addappid(2427730);
addappid(3350700);
addappid(3055080, 0, "e39253ba495db02d1cb4cd69a6b9a7aba7b0d9439b2ee13cea0d153364b73267");
setManifestid(3055080, "7368325153196266226", 0);
addappid(3055040, 0, "3b44a007515e566327cfc4ed209b8c71ffe4789a4a12fe3659caae3bf23440d3");
setManifestid(3055040, "1717807990026297671", 0);
addappid(3054840, 0, "02aead37a548fa148998bd2698389d9b497ba84680d8a1ca3116bb3c79208415");
setManifestid(3054840, "4418427781040991518", 0);
addappid(2945640, 0, "e1c2ffe0f3139d1e9dcce3914e56e42316024a30f289013e5b0a76181bf18325");
setManifestid(2945640, "8533092457037685235", 0);
addappid(2945630, 0, "948d67b9b3f9a86527dbc70fb2c69ddb3163cbba5f848c838a600ba5c1ab760f");
setManifestid(2945630, "2449260315622315362", 0);
addappid(2945610, 0, "bbe5da829bb0f945cca502394f4e116a571e24dc9d17942e537ba40cca9e5edd");
setManifestid(2945610, "2993533374734752647", 0);
addappid(3535990);
addappid(2427743, 0, "b69c0f20602c6d566bb0b1fc34738968384c495c701d6c514a95eb71d13b0a2b");
setManifestid(2427743, "6492682286361914639", 0);
addappid(3740440);
addappid(3579760, 0, "e2d84887eb4a063ad947d4415584043d4f5e19246605264ede10f1381feeaef7");
setManifestid(3579760, "2124768731922674455", 0);
addappid(3579790, 0, "fb3b8ff0129675b1fe8d56df96c57967abd116ed3a9493c3aa9198fd48872e7e");
setManifestid(3579790, "3152829517946950614", 0);
addappid(3579800, 0, "6f9f1c7e0ed9f74492f3e3ee9d52d48e9e5fe3b9164e4eb5d728603b34cc23da");
setManifestid(3579800, "1296127626803180328", 0);
addappid(3579810, 0, "8c30a42cd78c0000dac3bec7719e272506de74f660f54a8af7c88fd46666f8e1");
setManifestid(3579810, "7298211655948922027", 0);
addappid(3579770, 0, "02d4d058fada73b743578f08a8e299d2629ff9c0e0c6d9e91c02c84767f3d89d");
setManifestid(3579770, "6480230126968480766", 0);
addappid(3579780, 0, "1328cd2de8813ed99054ca606fe3beabb146c94e93576b9f539eeec0fe6247f8");
setManifestid(3579780, "4134300156493126872", 0);
addappid(3579820, 0, "b3cdc2b0984a50cd02e4bed24d6689dbab0f8abfc30513718d774d6f2d36d635");
setManifestid(3579820, "8038891213862972712", 0);
addappid(3579830, 0, "4da3896587e0ac89aa98ffd0073c5938c251bc528711e9691e862d787a5dd738");
setManifestid(3579830, "524071386827207299", 0);
setAppticket(949230, "6800000004000000b746143001001001ee7b0e004bf015b70c1fa8c000000000109cba69904bd66901008a830d00090056a22a0000007a9f36000000849f36000000ac9f36000000b69f360000006a17420000009c1742000000ce17420000000018420000000000864d3476cb632d58001c178fb1a2edc7491351a5b89eb988e9ad69b4153fde10e2867b7c8334ba9dd8f087135805cd78daa192bd95ebf8ff5466916b042e2210710718c5f2066b6788b2207979eac6d1483d3e7f206f7d77489f3f285baf711d5ca506341d0e4f3139964203b9a363bf398ef1fe09a963ee7c6af899a7f24300");
addappid(3244820);
addappid(3244810);
addappid(3244800);
addappid(3106720);
addappid(2869680);
addappid(2701860);
addappid(2631430);
addappid(2532370);
addappid(2383430);
addappid(2299780);
addappid(2199075);
addappid(2199072);
addappid(2199015);
addappid(2199012);
addappid(2198874);
addappid(2198872);
addappid(2198870);
addappid(2198095);
addappid(2198092);
addappid(2198025);
addappid(2198015);
addappid(2198012);
addappid(2197822);
addappid(2197812);
addappid(2197811);
addappid(2197810);
addappid(2167630);
addappid(2064720);
addappid(1931910);
addappid(1843410);
addappid(1776430);
addappid(1608440);
addappid(1546670);
addappid(1463090);
addappid(1450350);
addappid(1433620);
addappid(1316840);
addappid(1252750);
addappid(1179710);
addappid(1164110);
addappid(1146830);
addappid(1108410);
addappid(1093700);
addappid(1076850);
addappid(1070170);
addappid(1052690);
addappid(1028270);
addappid(1011280);
addappid(986850);
addappid(939840);
addappid(894600);
addappid(854070);
addappid(767380);
addappid(766870);
addappid(706150);
addappid(695680);
addappid(640230);
addappid(630940);
addappid(622450);
addappid(619790);
addappid(602310);
addappid(579672);
addappid(579671);
addappid(579670);
addappid(518791, 0, "c56059a25b086342342b536c815b9903ee3faa35b8358fe7556346fe60a9081e");
setManifestid(518791, "7899478580988311711", 0);
addappid(518790);
addappid(3447720);
addappid(3570290);
addappid(3750770);
addappid(3992110);
addappid(4010590);
addappid(4089880);
addappid(4182010);
addappid(4424610);
setAppticket(518790, "b0000000040000000138fa5c0100100186ea070079f015b70c1fa8c000000000353d3869b5ec53690100d6da01001500c63009000000727f090000009ca00900000066c60a00000096b30b00000094b50b00000088a60d000000506e0f000000726e10000000bae910000000ce7f11000000e8171400000014e0150000006e2116000000ae9917000000d2201c000000568d21000000841723000000465e24000000243a29000000b0c92b0000000000a573af24508016a4e0f021a16a15f97ab37d65cfa659c06d8211eceb9583a6eab3e85f4aff452436c4776c7326e02399280b70406ae58116225b2347fae9b20a5aca401b8f11e2e4b75ca1c69685e32c5922ad3a798165ee0971897425428adab9072d9ebf7a6fad1e2dd3f66f1fafce138cebe9e61849a3105890b2c747ea6e");
addappid(1389240, 0, "92d27e4f52e9ec7547ee5b213071105eee7b704c8aaa61e51098abca033081e4");
setManifestid(1389240, "6194270555614897886", 0);
addappid(1557210, 0, "4e4e0259a9d1276c51cf25e39dc3b8f8acf122aec642241b2920496fe9ab38ed");
setManifestid(1557210, "6315795016103863846", 0);
addappid(1869820, 0, "d14b92623bd7ec9a4e8c26def44049b64b614ac5dbe8822812707a67b38db4fb");
setManifestid(1869820, "3624398688664380485", 0);
addappid(2141580, 0, "1126414cba4a5dbe17811159078c4bf3055d2df584a7119135c1bd7613568167");
setManifestid(2141580, "476719358558510148", 0);
addappid(2555420, 0, "3afb9654214bf6abcb1938bf98cb48558d345731d69900b5f0bcd5f7e34f8b3c");
setManifestid(2555420, "6024322305111837691", 0);
addappid(2805510, 0, "c5dd7667ae45fb08e12d30d48e2f0623ec69ca7b0c2276161b4c13a4ea69fdc5");
setManifestid(2805510, "2715792954579072523", 0);
addappid(813781, 0, "ce8298ca2efc0683b222f691a4739d2e7a33a2418cc32e2dcc407311c987854f");
setManifestid(813781, "6400287836003294924", 0);
addappid(813782, 0, "e6f13639534b2edaf810d4a1af39f20624ead52f4ba7b00ec2c3edb755d66327");
setManifestid(813782, "531379173848400761", 0);
addappid(813783, 0, "701c315757784a317ca0e6a17efe337fc8853ae3db1abf30f5963b3a83fe761c");
setManifestid(813783, "8547122694393480152", 0);
addappid(813784, 0, "c5b6f2e5e92ced339041521ca81e551da83be08d11e1f356cc727472874cf5c3");
setManifestid(813784, "278961939699150335", 0);
addappid(813787, 0, "54aa05c5560730b606814e6ebb9b8cdbe47aeeb3a74482103ad1a6f82ceb2d23");
setManifestid(813787, "3172067902980343375", 0);
addappid(1146440);
addappid(2672820);
addappid(2672810);
addappid(2672800);
addappid(813780);
addappid( 2805520);
addappid( 2805521);
addappid( 2805522);
addappid( 2805523);
addappid( 2805524);
addappid( 2805525);
addappid( 2805526);
addappid( 2805527);
addappid( 2805528);
addappid( 2805529);
addappid( 1039811);
addappid(3080080, 0, "b24e5821a0c8d8aab56fa3ada7f50339441a814929cf4b58320b7b5cf4258165");
setManifestid(3080080, "7877121728293283103", 0);
addappid(2805520, 0, "97586287ffb1bc2f715a3fc03b4ddbfa7eecf700567cc5ec768abecfe939a5fa");
setManifestid(2805520, "5695230427956361645", 0);
addappid(1039811);
addappid(1022223, 0, "9d07feaa6a31ab8db86dfe1e047eea93f57e7bdf8c2434457fcc4bd7dabdabd1");
setManifestid(1022223, "4839550048716471957", 0);
addappid(2805529, 0, "a426b94c8137ae44a66ffa702e54f6732990a69fd9af4e49883cf332b9a431ef");
setManifestid(2805529, "2371278887318982782", 0);
addappid(3793540, 0, "ebaaf7b55cf736e4858a9b02011f981a96ba36c536c847aeb32e8027bbb2309b");
setManifestid(3793540, "3214608178208482955", 0);
addappid(3793548, 0, "6d20eacb4434f74c9a94a74d61d03d55b7d59411585b6fe4034d8a6a6660bc10");
setManifestid(3793548, "8983777480359109297", 0);
addappid(3219700, 0, "d743ad95047497bc2bfb4b12ea6d0cc6019bb10fd142ffd9108850be11bc3224");
setManifestid(3219700, "8811091178409691358", 0);
addappid(1228810);
addappid(3219700, 0, "d743ad95047497bc2bfb4b12ea6d0cc6019bb10fd142ffd9108850be11bc3224");
setManifestid(3219700, "8811091178409691358", 0);
setAppticket(813780, "860000000400000059cce75101001001d46a0c00caf015b70c1fa8c000000000f5f6116975a62d69010091cb03000e00c3dd0f0000000ac012000000b83215000000dac217000000fc871c0000008cad200000001cfe26000000a0c828000000aac828000000b4c82800000006cf2a00000010cf2a00000090ff2e00000084e23900000000006ae3918df4245bf867a7cbaafcefbb5050fd3023353b04199f8adb43907d8dbdab7821eec88b92c6b7de02dcdbcb48328d7471b729c6634626ba099e125983dc31fc354dc620a1cb5b049ea59a171f1e3832bca4a17e59d1140b326ca02f60c16f4bd6b4de480db124b30fe866659cc105ce663e2e3e0605ffd478647404f07b");
addappid(850190);
addappid(850191, 0, "05fc8de1333cce70dc8b8f7f2e79735da8ba77bc8d8a05a2ab711bdda428c90f");
setManifestid(850191, "4414565134207187132", 0);
addappid(3708030);
addappid(2809180);
addappid(3299590);
addappid(3204290);
addappid(2666450);
addappid(4370220);

#### Comment 5 by `G9963` at `2026-05-07T06:22:45Z`

[manifest.log](https://github.com/user-attachments/files/27467795/manifest.log)

#### Comment 6 by `OpenSteam001` at `2026-05-07T08:03:08Z`

i will attempt to fix it

#### Comment 7 by `G9963` at `2026-05-07T10:19:47Z`

May I ask if you need me to provide any other information to you? For the two questions provided, is there anything else that needs to be added?

#### Comment 8 by `G9963` at `2026-05-07T10:32:05Z`

Thank you very much.

#### Comment 9 by `OpenSteam001` at `2026-05-07T11:00:56Z`

> After using it, why does Steam sometimes fail to open, and only after clicking many times can it be opened? Writing data once is fine, but when writing data a second time, the phenomenon of Steam not opening occurs.

is it still exist in the latest version?

#### Comment 10 by `G9963` at `2026-05-07T11:15:44Z`

> > 使用后，为什么Steam有时无法打开，只有多次点击后才能打开？写入一次数据没问题，但第二次写入时，就会出现Steam无法打开的现象。
> 
> 最新版本还存在吗？

I have already installed the latest version released yesterday, but the problem still exists.

#### Comment 11 by `OpenSteam001` at `2026-05-07T11:22:03Z`

to be honest,i understand that you have to click it many times to launch steam, but i don’t quite get what you mean by writing data once / writing data a second time.

#### Comment 12 by `G9963` at `2026-05-07T12:34:21Z`

Write data once / write again. I might have said it wrong, you can ignore it. Launching Steam requires multiple clicks. It would be even better if this could be fixed.

#### Comment 13 by `OpenSteam001` at `2026-05-07T15:40:52Z`

Can you check Task Manager after clicking Steam once? See if any Steam-related process is already running in the background.
Is it that Steam is actually taking a very long time to launch, so you feel like you have to click multiple times?

#### Comment 14 by `G9963` at `2026-05-07T17:02:40Z`

Thank you very much for your suggestion. The following are the test results.

1. When I double-click normally: Steam does not have this option in my computer manager, that is, it jumps to a small window like an update and it is gone.

2. When I have four or more times in a row: steam opens normally

#### Comment 15 by `pvzcxw` at `2026-05-09T10:53:17Z`

Regarding the 0kb issue, I think it's because the kernel doesn't download the manifest before the user clicks the download button, but only does so after the click. Steam tool unlocks all depots and downloads all manifests at startup, which also causes it to be very laggy when starting up.

#### Comment 16 by `G9963` at `2026-05-12T02:38:07Z`

<img width="563" height="434" alt="Image" src="https://github.com/user-attachments/assets/ed5078e2-80ce-48ad-945f-d013e3e62cdf" />

The issue where downloads show 0KB after pinning to the list is fixed in the new version — that’s working now. However, the problem where Steam requires multiple clicks to launch still persists.

#### Comment 17 by `G9963` at `2026-05-12T03:11:23Z`

I've discovered a few new issues:
1，App ID 916440: The log is completely normal, but the game cannot launch after fake adding to library.
2，A Steam Cloud status error appears after performing the fake library addition.

<img width="209" height="191" alt="Image" src="https://github.com/user-attachments/assets/aa586797-3967-4ca0-9c7a-53d875883fe1" />

#### Comment 18 by `OpenSteam001` at `2026-05-12T05:09:23Z`

To be honest, I haven’t yet found the root cause of the issue that requires multiple clicks to launch Steam.
I will download and test the game with AppID 916440.
As for the Steam Cloud status error, this will be addressed in a future update.

#### Comment 19 by `G9963` at `2026-05-12T07:27:00Z`

Thank you so much! I really appreciate your patience in answering my questions and guiding me step by step. You’ve helped me fix all the issues, and I’m truly grateful.

#### Comment 20 by `G9963` at `2026-05-16T16:58:42Z`

I have found two new problems.
The controller still cannot work normally when I use it for the game with ID 2246340 today.
Regarding game ID 2483910: After using the token, it can be unlocked normally without a family group. If there is a family group, it will only display the remaining usage time.

<img width="954" height="777" alt="Image" src="https://github.com/user-attachments/assets/70a9ff16-ef74-4ac8-9340-97c2aa8ef4f1" />

#### Comment 21 by `G9963` at `2026-06-01T07:44:50Z`

The issue of needing to click multiple times on Steam has been resolved.
App ID 916440: The log is completely normal, but the game cannot launch after fake adding to library.

#### Comment 22 by `OpenSteam001` at `2026-06-02T09:00:08Z`

@G9963 
Thanks for the feedback.

As for App ID 916440, sorry, I forgot about this due to my oversight. Could you please open a new issue specifically for App ID 916440 using the **Game Compatibility** template?


---

## Issue #19: Add Auto Denuvo Authorization Sharing for Legitimate Accounts

- **State:** `closed` (`completed`)
- **Labels:** enhancement
- **Author:** `youcon66`
- **Created:** `2026-05-07T12:37:31Z` | **Updated:** `2026-06-14T03:38:00Z` | **Closed:** `2026-06-14T03:38:00Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/19

### Body

I updated to the latest Steam version and OpenSteamTool-v1.4.1. I launched "Palworld" and the lua file is also the latest. However, when I started the game, it prompted an error. The game failed to start, with error code 54.，，I haven't found this issue in other games for the time being.

### Comments (11)

#### Comment 1 by `youcon66` at `2026-05-07T13:11:53Z`

[opensteamtool.zip](https://github.com/user-attachments/files/27480617/opensteamtool.zip)Submitted logs

#### Comment 2 by `youcon66` at `2026-05-07T13:12:14Z`

-- Palworld
-- Created: April 06, 2026 at 00:03:46 EDT
-- Total Depots: 3
-- Total DLCs: 0
-- Shared Depots: 2

-- MAIN APPLICATION
addappid(1623730, 1, "214e5bcf1036d2bc62193cf2bc15e148899db0ed4799c3a2c0d41f2490d136f5") -- Palworld
-- MAIN APP DEPOTS
addappid(1623731, 1, "7a422988135296505205dd489945d4b17ed7414734dd627744adac84aade7b73") -- Depot 1623731
setManifestid(1623731, "4946501175175680090", 32275242173)
-- SHARED DEPOTS (from other apps)
addappid(228989, 1, "ad69276eb476cf06c40312df7376d63deac0c838b9a2767005be8bb306ffb853") -- VC 2022 Redist (Shared from App 228980)
setManifestid(228989, "3514306556860204959", 39590283)
addappid(228990, 1, "44d8c45ce229a11c4f231a3d2a350eaf80b0d69a8af938ec7ccca720f694b0e8") -- DirectX Jun 2010 Redist (Shared from App 228980)
setManifestid(228990, "1829726630299308803", 102931551)

#### Comment 3 by `youcon66` at `2026-05-07T13:22:10Z`

<img width="937" height="365" alt="Image" src="https://github.com/user-attachments/assets/b05c9807-8685-43d9-90dc-36b5fca3df96" />

#### Comment 4 by `youcon66` at `2026-05-07T14:07:19Z`

<img width="988" height="366" alt="Image" src="https://github.com/user-attachments/assets/39f7a91b-6c7b-4000-b51a-6e9c7520bc63" />Also, a new issue has been discovered. When playing Dragon Quest VII Reimagined, I had previously used someone else's legitimate Steam account for this game and successfully entered the game once. However, when I switched to my own Steam account and started the game, it still prompted for authorization. This problem does not occur in other development projects like SteamTool. Please fix it.

#### Comment 5 by `OpenSteam001` at `2026-05-07T15:42:56Z`

> I updated to the latest Steam version and OpenSteamTool-v1.4.1. I launched "Palworld" and the lua file is also the latest. However, when I started the game, it prompted an error. The game failed to start, with error code 54.，，I haven't found this issue in other games for the time being.

steam stub requires AppOwnershipTicket, which can be set by setAppTicket in lua

#### Comment 6 by `OpenSteam001` at `2026-05-07T15:47:58Z`

> <img alt="Image" width="988" height="366" src="https://private-user-images.githubusercontent.com/282579370/588947720-39f7a91b-6c7b-4000-b51a-6e9c7520bc63.png?jwt=eyJ0eXAiOiJKV1QiLCJhbGciOiJIUzI1NiJ9.eyJpc3MiOiJnaXRodWIuY29tIiwiYXVkIjoicmF3LmdpdGh1YnVzZXJjb250ZW50LmNvbSIsImtleSI6ImtleTUiLCJleHAiOjE3NzgxNjg3NTcsIm5iZiI6MTc3ODE2ODQ1NywicGF0aCI6Ii8yODI1NzkzNzAvNTg4OTQ3NzIwLTM5ZjdhOTFiLTZjN2ItNDAwMC1iNTFhLTZlOWM3NTIwYmM2My5wbmc_WC1BbXotQWxnb3JpdGhtPUFXUzQtSE1BQy1TSEEyNTYmWC1BbXotQ3JlZGVudGlhbD1BS0lBVkNPRFlMU0E1M1BRSzRaQSUyRjIwMjYwNTA3JTJGdXMtZWFzdC0xJTJGczMlMkZhd3M0X3JlcXVlc3QmWC1BbXotRGF0ZT0yMDI2MDUwN1QxNTQwNTdaJlgtQW16LUV4cGlyZXM9MzAwJlgtQW16LVNpZ25hdHVyZT1jNzc3M2JlYmJlZTcyY2Q4NzE5YjZiZjk5MWE3NjhiZjM5MzU3NjEyYzdlNzNjOTVkYWI1NDViN2VhZWMwOWIzJlgtQW16LVNpZ25lZEhlYWRlcnM9aG9zdCZyZXNwb25zZS1jb250ZW50LXR5cGU9aW1hZ2UlMkZwbmcifQ.1dDuo5wGpLgrgrKqu6P4MEPtcFNb38SZRcPxtnVlZQs">Also, a new issue has been discovered. When playing Dragon Quest VII Reimagined, I had previously used someone else's legitimate Steam account for this game and successfully entered the game once. However, when I switched to my own Steam account and started the game, it still prompted for authorization. This problem does not occur in other development projects like SteamTool. Please fix it.

i will consider implementing additional denuvo authorization sharing. once a legitimate steam account completes the authorization, all other accounts will be able to launch and enter the game normally.but this won’t be implemented anytime soon.

#### Comment 7 by `youcon66` at `2026-05-07T18:11:20Z`

> > 我更新到了最新的Steam版本和OpenSteamTool-v1.4.1。我启动了“Palworld”，lua文件也是最新的。但是，当我启动游戏时，提示了一个错误。游戏无法启动，错误代码为54。目前我在其他游戏中没有遇到这个问题。
> 
> Steam 存根需要 AppOwnershipTicket，可以通过 lua 中的 setAppTicket 设置

Could you please tell me how to obtain the AppOwnershipTicket and how to set it up? It would be great if you could provide some instructions. Thank you.

#### Comment 8 by `OpenSteam001` at `2026-05-08T04:26:36Z`

> > > 我更新到了最新的Steam版本和OpenSteamTool-v1.4.1。我启动了“Palworld”，lua文件也是最新的。但是，当我启动游戏时，提示了一个错误。游戏无法启动，错误代码为54。目前我在其他游戏中没有遇到这个问题。
> > 
> > 
> > Steam 存根需要 AppOwnershipTicket，可以通过 lua 中的 setAppTicket 设置
> 
> Could you please tell me how to obtain the AppOwnershipTicket and how to set it up? It would be great if you could provide some instructions. Thank you.

i will add some FAQs in the next version

#### Comment 9 by `eden-clyxe` at `2026-05-13T10:12:46Z`

> > > > 我更新到了最新的Steam版本和OpenSteamTool-v1.4.1。我启动了“Palworld”，lua文件也是最新的。但是，当我启动游戏时，提示了一个错误。游戏无法启动，错误代码为54。目前我在其他游戏中没有遇到这个问题。
> > > 
> > > 
> > > Steam 存根需要 AppOwnershipTicket，可以通过 lua 中的 setAppTicket 设置
> > 
> > 
> > Could you please tell me how to obtain the AppOwnershipTicket and how to set it up? It would be great if you could provide some instructions. Thank you.
> 
> i will add some FAQs in the next version

Any possible updates with this? As I believe this will be what most of us needs assistance with.

#### Comment 10 by `xv0t` at `2026-06-06T05:03:12Z`

Tested the extract_tickets tool and it worked fine.
The only difference I'm seeing regarding the regedit entry genererated by a legit denuvo game is that the legit one passes the account's steamid.

May I suggest 2 things, one regarding the denuvo token and one the switching the steamid for saves in denuvo games, both covered currently by the same solution.
[gbe_fork](https://github.com/Detanup01/gbe_fork/blob/dev/post_build/steam_settings.EXAMPLE/configs.user.EXAMPLE.ini) allows to paste generated denuvo tokens to the client's configs.user.ini, as well as make the steamid switch.
_account_steamid_ is for the account generating the token, _ticket_ is the denuvo token and _alt_steamid_ is for the encrypted save games.
This would allow OpenSteamTool to make use of denuvo token sharing communities which share both the _account_steamid_ and _ticket_  values, generated by tools like [this one](https://github.com/denuvosanctuary/steam-ticket-generator). The _alt_steamid_ would be for the account running the game.
So there's already a working approach.

#### Comment 11 by `OpenSteam001` at `2026-06-14T03:38:00Z`

fixed by #109 

---

## Issue #20: OpenSteamTool v1.4.1 Debug error code 54

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `h0kd33`
- **Created:** `2026-05-07T18:41:05Z` | **Updated:** `2026-05-08T04:26:27Z` | **Closed:** `2026-05-08T04:26:27Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/20

### Body

DARK SOULS III v1.01 error code 54
374321_552399974811045649
debug log
https://mega.nz/folder/iaRlRBQZ#xjW_1OWI2dT8ClrZToSQBQ

### Comments (1)

#### Comment 1 by `OpenSteam001` at `2026-05-08T04:26:14Z`

refer to [#19 ](https://github.com/OpenSteam001/OpenSteamTool/issues/19#issuecomment-4398610905)
i will add some FAQs in the next version

---

## Issue #21: xinput1_4.dll Causes Controller Recognition Failure in Steam

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `qMarcello`
- **Created:** `2026-05-07T21:46:07Z` | **Updated:** `2026-05-20T08:47:56Z` | **Closed:** `2026-05-20T08:47:56Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/21

### Body

For some crazy reason, the controller stops being recognized by Steam when using OpenSteamtools.

I tested my two XS S controllers and neither of them is properly recognized. But when I remove the OpenSteamtools files, they are recognized normally again.

**UPDATE:**
Forget it. I was using both dwmapi.dll and xinput1_4.dll, and that must be causing the conflict. Everything works fine with just dwmapi.dll.
It seems to be some kind of bug with xinput1_4.dll.

### Comments (5)

#### Comment 1 by `OpenSteam001` at `2026-05-08T04:24:34Z`

this bug will be fixed in the next update

#### Comment 2 by `OpenSteam001` at `2026-05-11T12:06:49Z`

@qMarcello please try the latest version and see if the issue is fixed.

#### Comment 3 by `G9963` at `2026-05-16T06:52:13Z`

It seems that the issue has not been fixed; today when I used the controller with game ID 2246340, it was still unusable

#### Comment 4 by `pjy612` at `2026-05-16T10:46:38Z`

> It seems that the issue has not been fixed; today when I used the controller with game ID 2246340, it was still unusable

If dwmapi.dll takes effect, do not add xinput1_4.dll additionally

#### Comment 5 by `OpenSteam001` at `2026-05-17T15:19:18Z`

> It seems that the issue has not been fixed; today when I used the controller with game ID 2246340, it was still unusable

please try the v1.4.3 and see if the issue is fixed.

---

## Issue #23: Steam Big Picture didn't work

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `3circledesign`
- **Created:** `2026-05-10T03:21:20Z` | **Updated:** `2026-05-12T10:57:15Z` | **Closed:** `2026-05-12T10:57:15Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/23

### Body

- Using home button in Xbox controller, to initiate big picture didn't work
- Launching big picture mode manually, trying to use controller in it didn't work too

### Comments (8)

#### Comment 1 by `OpenSteam001` at `2026-05-10T04:32:26Z`

It looks like you're running into the same issue referenced in #21. I'll try to fix this in the next update.

#### Comment 2 by `3circledesign` at `2026-05-10T06:09:45Z`

Okay, I'll be closing this as this is already acknowledge, thank you

#### Comment 3 by `3circledesign` at `2026-05-10T08:26:37Z`

I've fixed the controller issue and the big picture issue.
Also, instead of harcoding it to 0kb for game size, i change it a bit, i dont see crashes so far.

https://github.com/3circledesign/OpenSteamTool

#### Comment 4 by `OpenSteam001` at `2026-05-11T12:06:04Z`

@3circledesign please try the latest version and see if the issue is fixed.

#### Comment 5 by `3circledesign` at `2026-05-11T16:29:34Z`

> [@3circledesign](https://github.com/3circledesign) please try the latest version and see if the issue is fixed.

further testing, after the dll completely loaded, the controller still not detected.

#### Comment 6 by `OpenSteam001` at `2026-05-12T04:29:30Z`

> > [@3circledesign](https://github.com/3circledesign) please try the latest version and see if the issue is fixed.
> 
> further testing, after the dll completely loaded, the controller still not detected.

Thanks for further testing. Could you use tools like DebugView to check logs related to  xinput1_4  when launching Steam?
Also, I may directly adopt your modified version, and a PR would be even better if you can provide one.

#### Comment 7 by `3circledesign` at `2026-05-12T04:38:39Z`

> > > [@3circledesign](https://github.com/3circledesign) please try the latest version and see if the issue is fixed.
> > 
> > 
> > further testing, after the dll completely loaded, the controller still not detected.
> 
> Thanks for further testing. Could you use tools like DebugView to check logs related to  xinput1_4  when launching Steam? Also, I may directly adopt your modified version, and a PR would be even better if you can provide one.

I have uploaded the controller fix version here

https://github.com/3circledesign/OpenSteamTool/tree/main/src/xinput4_1

in cmakelist added .def

---------------------------------------------------------------------------
xinput1_4.dll hijack — secondary loader DLL placed alongside Steam.
---------------------------------------------------------------------------
add_library(xinput1_4 SHARED
    xinput4_1/xinput1_4.cpp
    xinput4_1/xinput1_4.def
)

#### Comment 8 by `OpenSteam001` at `2026-05-12T05:01:19Z`

Thanks a lot for your help and the fixed version! I'll adopt this modification and include it in the next release.

---

## Issue #24: download size was 0KB

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `caijipro`
- **Created:** `2026-05-10T05:22:26Z` | **Updated:** `2026-05-20T08:43:37Z` | **Closed:** `2026-05-20T08:43:37Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/24

### Body

**1.** When I placed the LUA file in the \Steam\config\lua directory and restarted the Steam client, I found that the game was in the library, but the download size was 0KB. However, when I clicked the download button, it resumed to the normal size. This is a minor issue.
**2.** But there is a more significant problem. I think the core is very unstable. I am currently using the latest version 1.4.1. Every time I add a game to the library, the button may not be "Download" but "Purchase", which confuses me a lot.
**3.** I hope the LUA file hot loading can be packaged as soon as possible so that users don't have to restart Steam and can directly see the newly added game in the Steam library. (I have manually packaged it and found that this feature exists, but it seems that Steam will automatically go offline and then back online. However, sometimes it remains offline and won't go back online, and clicking the "Go Online" button doesn't help. This might be a small bug.) 

 _**I hope the developers will continue to work hard and strive to create the best game library core on the market. Keep it up!**_

### Comments (5)

#### Comment 1 by `3circledesign` at `2026-05-10T06:22:47Z`

after exploring the source, 

issue no.1, 0kb is hardcoded so the steam wont crash incase lua file is badly written
issue no. 3, i fix it by typing this into WIN + R, steam://open/goonline, it forces steam go online with command. it went offline and online because its parsing the lua folder directory, scanning for lua files for 500ms i think..


<img width="417" height="223" alt="Image" src="https://github.com/user-attachments/assets/210473ee-c855-4f0e-bdcd-b541d81c3b6e" />

#### Comment 2 by `idkjace` at `2026-05-10T06:51:58Z`

for issue no.1 the fix is by skipping the size overwrite when the lua override's size is 0, Hooks_Manifest.cpp:60-76:
```c++
if (pDepotInfo && pDepotInfo->m_Size) {
    for (uint32 i = 0; i < pDepotInfo->m_Size; ++i) {
        DepotEntry& e = pDepotInfo->m_Memory.m_pMemory[i];
        auto it = overrides.find(e.DepotId);
        if (it != overrides.end()) {
            uint64_t newSize = it->second.size ? it->second.size : e.ManifestSize;
            LOG_MANIFEST_INFO("BuildDepotDependency: patching depot {} gid={}->{} size={}->{}",
                e.DepotId, e.ManifestGid, it->second.gid,
                e.ManifestSize, newSize);
            e.ManifestGid  = it->second.gid;
            e.ManifestSize = newSize;
        }
    }
}
``` 


#### Comment 3 by `caijipro` at `2026-05-10T12:32:34Z`

<img width="402" height="210" alt="Image" src="https://github.com/user-attachments/assets/b6d7253d-4aec-4502-9206-96c6fb4ee19b" />

**Haha, here comes a surprise: the game "Black Myth: Wukong" is only a few megabytes in size!**

<img width="1270" height="211" alt="Image" src="https://github.com/user-attachments/assets/e155d458-e3f7-44d5-8bea-4a0d2cf54ac5" /> 
 But when downloading, the size number looks normal again
_(I restarted the Steam client, and it became 0B again)_




**Additionally, I have noticed that even when I use the latest version of the kernel file and do not use the original SteamTools or other inventory software (indicating that there are no kernel conflicts or other issues), restarting the Steam client still does not show the newly added games in the inventory. It is currently unclear whether this is an issue with the OpenSteamTools kernel or my operation.**

#### Comment 4 by `caijipro` at `2026-05-10T12:34:48Z`

Thank you very much for replying to me. OpenSteamTools has provided us with great assistance

#### Comment 5 by `OpenSteam001` at `2026-05-11T12:06:27Z`

@caijipro please try the latest version and see if the issue is fixed.

---

## Issue #25: Add API endpoint for automatic AppTicket retrieval

- **State:** `closed` (`completed`)
- **Labels:** enhancement
- **Author:** `Skyrouler`
- **Created:** `2026-05-11T13:00:46Z` | **Updated:** `2026-06-03T16:06:50Z` | **Closed:** `2026-06-03T16:06:50Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/25

### Body

<img width="1439" height="1079" alt="Image" src="https://github.com/user-attachments/assets/68402e52-d16e-4428-a420-493d3725cde6" />    steam shows a error 54 on some games and cant lunch them 

### Comments (9)

#### Comment 1 by `OpenSteam001` at `2026-05-11T13:23:43Z`

steam stub drm requires appticket

#### Comment 2 by `Skyrouler` at `2026-05-11T14:07:40Z`

> steam stub drm requires appticket

I appreciate the help i got it working with steamless and replacing the exe on the original file  i appreciate you for trying to help and the tool is good hope you make a discord soon

#### Comment 3 by `OpenSteam001` at `2026-05-11T16:03:03Z`

thanks for the support.i have no plan to set up a discord server for now. once all features are fully updated, I might stop maintaining this project and no longer handle related issues.

#### Comment 4 by `G9963` at `2026-05-11T18:04:07Z`

> 感谢支持。我目前没有打算搭建Discord服务器。等所有功能完全更新后，我可能会停止维护这个项目，不再处理相关问题。

Honestly, this really bums me out. If Steam rolls out future updates and you have to discontinue this project, we might not be able to use it ever again. This project is absolutely amazing, and I truly appreciate all the time and effort you’ve poured into it. I’ll always remember what you’ve done for the community.

#### Comment 5 by `G9963` at `2026-05-11T18:05:25Z`

> > 感谢支持。我目前没有打算搭建Discord服务器。等所有功能完全更新后，我可能会停止维护这个项目，不再处理相关问题。
> 
> 说实话，这让我很沮丧。如果Steam推出未来更新，而你不得不停止这个项目，我们可能永远无法再使用它。这个项目真的非常棒，我非常感激你们投入的所有时间和精力。我会永远记得你为社区所做的一切。

No matter which country you’re from, one thing I’m absolutely sure about: you’re an amazing person.

#### Comment 6 by `Skyrouler` at `2026-05-11T18:06:42Z`

> > > 感谢支持。我目前没有打算搭建Discord服务器。等所有功能完全更新后，我可能会停止维护这个项目，不再处理相关问题。
> > 
> > 
> > 说实话，这让我很沮丧。如果Steam推出未来更新，而你不得不停止这个项目，我们可能永远无法再使用它。这个项目真的非常棒，我非常感激你们投入的所有时间和精力。我会永远记得你为社区所做的一切。
> 
> No matter which country you’re from, one thing I’m absolutely sure about: you’re an amazing person.

Yeee he really saved us from chinese spyware slop and bloatware 3d party apps

#### Comment 7 by `isuruuuu` at `2026-05-11T18:36:08Z`

> thanks for the support.i have no plan to set up a discord server for now. once all features are fully updated, I might stop maintaining this project and no longer handle related issues.

Are you serious? I have just switched from SteamTool to this project, and I am really enjoying it. Please tell me you are joking.

#### Comment 8 by `zqm6694-del` at `2026-05-12T08:16:15Z`





> thanks for the support.i have no plan to set up a discord server for now. once all features are fully updated, I might stop maintaining this project and no longer handle related issues.

Thank you for your hard work. Will the Steam client update be compatible after subsequent improvements?

#### Comment 9 by `Izuru15` at `2026-05-17T19:52:52Z`

> steam stub drm requires appticket

How is SteamTools able to open these games, while this tool can't? What is the difference in how they handle the DRM?

---

## Issue #27: OpenSteamTool did not fully started

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `wellcoming`
- **Created:** `2026-05-13T09:13:39Z` | **Updated:** `2026-05-14T03:53:05Z` | **Closed:** `2026-05-14T03:53:05Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/27

### Body

[Log.zip](https://file.mtxtf.com/share/opensteamtool.zip)
Unable to start `OpenSteamTool` normally, resulting in all feature being completely ineffective. According to the log, I found the number of log lines is pitifully small. It did not fully start.

### Comments (4)

#### Comment 1 by `wellcoming` at `2026-05-13T11:26:06Z`

Oh no, I found that this issue cannot be reproduced, it only occurs on my physical machine, and even the virtual machine running on this physical machine cannot reproduce it 😭

#### Comment 2 by `wellcoming` at `2026-05-13T11:43:52Z`

It's `WindHawk`'s fault, it loads `steamclient64.dll` prematurely!

#### Comment 3 by `3304711297` at `2026-05-14T03:25:00Z`

那你应该反馈给winhawk

#### Comment 4 by `wellcoming` at `2026-05-14T03:53:04Z`

> 那你应该反馈给winhawk

Sure

---

## Issue #28: "NO INTERNET CONNECTION"?

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `Blil-l`
- **Created:** `2026-05-14T17:24:01Z` | **Updated:** `2026-05-30T12:51:03Z` | **Closed:** `2026-05-30T12:51:03Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/28

### Body

My internet connection is working fine, but why does this game keep showing "NO INTERNET CONNECTION"? I can't download it.
addappid(3110760)
addappid(3110761,0,"03f56edb0d3d06afcd1f625b1898343e100f2e00657b86a4bea0bfbac0f341ee")
setManifestid(3110761,"5207422662669382330")
addappid(3110762,0,"f49e304c3273bbf6b8574de212a764f730163a1ff28205c886c4f0d3fa2e35c7")
setManifestid(3110762,"296416421950771157")
setManifestid(3110763,"3533507189017250171")
setManifestid(3110764,"7186828213461151622")
setManifestid(3110765,"2713512950690357176")

### Comments (6)

#### Comment 1 by `StrikerFX` at `2026-05-14T19:57:15Z`

Download the most up-to-date manifest for the game; I just downloaded it from morrenus and it installed without problems:

https://i.imgur.com/Gzkly8C.png

The problem is that your manifest is probably outdated; I'm using the current version of OpenSteamTool, v1.4.2.

#### Comment 2 by `Blil-l` at `2026-05-15T10:11:02Z`

> 下载游戏的最新清单文件；我刚从morrenus网站下载的，安装过程没有问题：
> 
> https://i.imgur.com/Gzkly8C.png
> 
> 问题在于您的清单文件可能已过时；我使用的是最新版本的 OpenSteamTool，v1.4.2。

Why does this game's Lua script require a manifest file for downloading? Many other games only need the Lua script itself, as Steam can automatically fetch the manifest and handle the download without requiring a separate manifest file.

#### Comment 3 by `OutTheStage` at `2026-05-16T05:09:07Z`





> Download the most up-to-date manifest for the game; I just downloaded it from morrenus and it installed without problems:
> 
> https://i.imgur.com/Gzkly8C.png
> 
> The problem is that your manifest is probably outdated; I'm using the current version of OpenSteamTool, v1.4.2.

Did OpenSteam need .manifest file? in which diretory?

#### Comment 4 by `Blil-l` at `2026-05-16T07:59:23Z`

> > 下载游戏的最新清单文件；我刚从morrenus网站下载的，安装过程没有问题：
> > https://i.imgur.com/Gzkly8C.png
> > 问题在于您的清单文件可能已过时；我使用的是最新版本的 OpenSteamTool，v1.4.2。
> 
> OpenSteam 是否需要 .manifest 文件？该文件位于哪个目录下？

I'm also waiting for StrikerFX to reply.

#### Comment 5 by `OutTheStage` at `2026-05-16T08:35:45Z`


> I'm also waiting for StrikerFX to reply.

I also ran into the 'no internet connection' issue today. I tried reinstalling Steam, reinstalling SteamTools, trying OpenSteam, using the new .lua file. At last I cleared my computer's hosts file and that solved it,i think some hosts setting mess up the manifest download .Hope it help.

#### Comment 6 by `lilu1235` at `2026-05-17T14:37:53Z`

默认的清单api可能用不了 换成wudrm 在steam根目录配置文件opensteamtool.tom里面的url。没这个文件就下载示例文件或者新建一个。

---

## Issue #29: The problem of hot loading in LUA

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `caijipro`
- **Created:** `2026-05-16T10:25:02Z` | **Updated:** `2026-05-20T08:42:31Z` | **Closed:** `2026-05-20T08:42:31Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/29

### Body

Adding a LUA file in the lua directory will immediately show the newly added game in the Steam library. However, deleting the corresponding game LUA manifest file from the Lua folder will not immediately remove the game from the Steam library. Although it does not affect usage, I hope you can fix this issue as soon as possible. Thank you very much!

### Comments (2)

#### Comment 1 by `3circledesign` at `2026-05-16T18:01:13Z`

it is already mentioned in the release note

#### Comment 2 by `OpenSteam001` at `2026-05-17T15:17:22Z`

> Adding a LUA file in the lua directory will immediately show the newly added game in the Steam library. However, deleting the corresponding game LUA manifest file from the Lua folder will not immediately remove the game from the Steam library. Although it does not affect usage, I hope you can fix this issue as soon as possible. Thank you very much!

You can try version v1.4.3. Deleting the Lua file does remove the license entry (the game becomes unlicensed), but the Steam library UI doesn’t refresh.I haven't figured out a proper fix for this issue yet.

---

## Issue #32: I fix denuvo account sharing problem.

- **State:** `open`
- **Labels:** enhancement
- **Author:** `3circledesign`
- **Created:** `2026-05-17T15:47:06Z` | **Updated:** `2026-05-22T16:23:28Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/32

### Body

Borrowing legitimate account first and then use own account should work with this spoofer.
change code in **Hooks_IPC_ISteamUser.cpp** to below

<!-- Failed to upload "Hooks_IPC_ISteamUser.cpp" -->

```
#include "Hooks_IPC.h"
#include "Hooks_IPC_ISteamUser.h"
#include "Utils/AppTicket.h"
#include "Utils/Log.h"
#include "Hooks_Misc.h"
#include <filesystem>
#include <string>

namespace fs = std::filesystem;

namespace {
    // ── eticket: hAsyncCall → appId mapping ────────────────────────
    std::unordered_map<uint64, AppId_t> g_EticketAsyncCalls;

    // --- NEW: DYNAMIC DENUVO AUTO-SPOOFER ---
    uint64_t GetDynamicOwnerSteamID(AppId_t activeAppId) {
        if (activeAppId == 0) return 0;

        // Ask the Registry where Steam is installed
        char steamPath[MAX_PATH];
        DWORD pathSize = MAX_PATH;
        if (RegGetValueA(HKEY_CURRENT_USER, "Software\\Valve\\Steam", "SteamPath",
            RRF_RT_REG_SZ, nullptr, steamPath, &pathSize) != ERROR_SUCCESS) {
            return 0;
        }

        std::string pathStr(steamPath);
        for (char& c : pathStr) { if (c == '/') c = '\\'; }

        fs::path userdataDir = fs::path(pathStr) / "userdata";
        std::error_code ec;

        // Scan the userdata folder for the legitimate owner
        if (fs::exists(userdataDir, ec)) {
            for (const auto& entry : fs::directory_iterator(userdataDir, ec)) {
                if (entry.is_directory()) {
                    std::string accountIdStr = entry.path().filename().string();
                    fs::path gameConfigDir = entry.path() / std::to_string(activeAppId);

                    // If this AccountID has a folder for this AppID, they are the owner!
                    if (fs::exists(gameConfigDir, ec)) {
                        try {
                            uint32_t accountId = std::stoul(accountIdStr);
                            // Convert 32-bit AccountID to 64-bit Public Universe SteamID
                            uint64_t steamId64 = 0x0110000100000000ULL + accountId;

                            LOG_INFO("DENUVO AUTO-SPOOF: Found Owner for App {} -> SteamID {}", activeAppId, steamId64);
                            return steamId64;
                        }
                        catch (...) {
                            continue; // Ignore invalid folders
                        }
                    }
                }
            }
        }
        return 0;
    }

    // ── Handler: IClientUser::GetSteamID ──────────────────────────
    //  Request:  no args
    //  Response: [uint8 prefix=0x0B][uint64 SteamID]   (9 bytes)
    void Handler_IClientUser_GetSteamID(CSteamPipeClient* pipe,
        CUtlBuffer*, CUtlBuffer* pWrite)
    {
        AppId_t appId = Hooks_Misc::ResolveAppId();

        // 1. Try checking the manual Lua config first (original behavior)
        uint64 spoofed = AppTicket::GetSpoofSteamID(appId);

        // 2. If no config is set, dynamically hunt the disk for the true owner
        if (!spoofed) {
            spoofed = GetDynamicOwnerSteamID(appId);
        }

        if (!spoofed) {
            LOG_IPC_WARN("IClientUser::GetSteamID: AppId={} no valid steamid - cannot spoof", appId);
            return;
        }

        uint8* base = pWrite->Base();
        base[0] = RESPONSE_PREFIX;
        memcpy(base + 1, &spoofed, sizeof(spoofed));
        LOG_IPC_DEBUG("IClientUser::GetSteamID: AppId={} -> Spoofed: 0x{:X}({})", appId, spoofed, spoofed);
    }

    // ── Handler: IClientUser::GetAppOwnershipTicketExtendedData ───
    void Handler_IClientUser_GetAppOwnershipTicketExtendedData(
        CSteamPipeClient* pipe, CUtlBuffer* pRead, CUtlBuffer* pWrite)
    {
        const uint8* reqData = pRead->Base();
        const int32  reqSize = pRead->m_Put;
        if (reqSize < OFFSET_ARGS + 8) return;
        const uint8* args = reqData + OFFSET_ARGS;
        const uint32 reqAppID = *reinterpret_cast<const uint32*>(args);
        const int32  reqBufSize = *reinterpret_cast<const int32*>(args + 4);

        LOG_IPC_DEBUG("IClientUser::GetAppOwnershipTicketExtendedData: req AppID={} bufSize={}",
            reqAppID, reqBufSize);

        std::vector<uint8_t> ticket = AppTicket::GetAppOwnershipTicketFromRegistry(reqAppID);
        if (ticket.empty() || ticket.size() < 4) return;

        const uint32 ticketSize = static_cast<uint32>(ticket.size());
        const uint32 sigOffset = *reinterpret_cast<const uint32*>(ticket.data());

        const uint32 totalSize = 1 + 4 + reqBufSize + 16;
        if (static_cast<uint32>(pWrite->m_Put) < totalSize) return;

        uint8* base = pWrite->Base();

        base[0] = RESPONSE_PREFIX;
        memcpy(base + 1, &ticketSize, 4);
        const uint32 copySize = (ticketSize < static_cast<uint32>(reqBufSize))
            ? ticketSize : static_cast<uint32>(reqBufSize);
        memcpy(base + 5, ticket.data(), copySize);
        if (copySize < static_cast<uint32>(reqBufSize))
            memset(base + 5 + copySize, 0, reqBufSize - copySize);

        const uint32 piAppId = 16;
        const uint32 piSteamId = 8;
        const uint32 piSignature = sigOffset;
        const uint32 pcbSignature = 128;
        const uint32 outOff = 5 + reqBufSize;
        memcpy(base + outOff, &piAppId, 4);
        memcpy(base + outOff + 4, &piSteamId, 4);
        memcpy(base + outOff + 8, &piSignature, 4);
        memcpy(base + outOff + 12, &pcbSignature, 4);

        AppId_t appId = Hooks_Misc::ResolveAppId();
        LOG_IPC_DEBUG("IClientUser::GetAppOwnershipTicketExtendedData: AppId={} -> {} bytes "
            "(sigOffset={})", appId, ticketSize, sigOffset);
    }

    // ── Handler: IClientUser::RequestEncryptedAppTicket ──────────
    void Handler_IClientUser_RequestEncryptedAppTicket(
        CSteamPipeClient* pipe, CUtlBuffer*, CUtlBuffer* pWrite)
    {
        if (pWrite->m_Put < 9) return;

        AppId_t appId = Hooks_Misc::ResolveAppId();
        auto ticket = AppTicket::GetEncryptedTicketFromRegistry(appId);
        if (ticket.empty()) {
            LOG_IPC_DEBUG("RequestEncryptedAppTicket: AppId={} - no cached eticket, skip", appId);
            return;
        }

        uint8* base = pWrite->Base();
        uint64 hAsyncCall;
        memcpy(&hAsyncCall, base + 1, sizeof(hAsyncCall));

        g_EticketAsyncCalls[hAsyncCall] = appId;
        LOG_IPC_DEBUG("RequestEncryptedAppTicket: AppId={} hAsyncCall=0x{:016X} - recorded", appId, hAsyncCall);
    }

    // ── Handler: IClientUser::GetEncryptedAppTicket ───────────────
    void Handler_IClientUser_GetEncryptedAppTicket(
        CSteamPipeClient* pipe, CUtlBuffer*, CUtlBuffer* pWrite)
    {
        AppId_t appId = Hooks_Misc::ResolveAppId();
        auto ticket = AppTicket::GetEncryptedTicketFromRegistry(appId);
        if (ticket.empty()) {
            LOG_IPC_DEBUG("GetEncryptedAppTicket: AppId={} - no cached eticket, skip", appId);
            return;
        }

        const uint32 ticketSize = static_cast<uint32>(ticket.size());
        const int32 totalSize = 1 + 1 + 4 + ticketSize;
        Hooks_Misc::EnsureBufferSize(pWrite, totalSize);

        uint8* base = pWrite->Base();
        base[0] = RESPONSE_PREFIX;
        base[1] = 1;
        memcpy(base + 2, &ticketSize, sizeof(ticketSize));
        memcpy(base + 6, ticket.data(), ticketSize);

        LOG_IPC_DEBUG("GetEncryptedAppTicket: AppId={} -> {} bytes", appId, ticketSize);
    }

    const Hooks_IPC::IpcHandlerEntry g_Entries[] = {
        ADD_IPC_HANDLER(IClientUser, GetSteamID),
        ADD_IPC_HANDLER(IClientUser, GetAppOwnershipTicketExtendedData),
        ADD_IPC_HANDLER(IClientUser, RequestEncryptedAppTicket),
        ADD_IPC_HANDLER(IClientUser, GetEncryptedAppTicket),
    };

} // namespace

namespace Hooks_IPC_ISteamUser {
    void Register() {
        Hooks_IPC::RegisterHandlers(g_Entries, std::size(g_Entries));
    }

    AppId_t LookupEticketAsyncCall(uint64 hAsyncCall) {
        auto it = g_EticketAsyncCalls.find(hAsyncCall);
        return it != g_EticketAsyncCalls.end() ? it->second : 0;
    }
    void EraseEticketAsyncCall(uint64 hAsyncCall) {
        g_EticketAsyncCalls.erase(hAsyncCall);
    }
}
```

### Comments (5)

#### Comment 1 by `OpenSteam001` at `2026-05-17T16:14:46Z`

I don’t think the assumption `// If this AccountID has a folder for this AppID, they are the owner!`  is accurate.

Firstly, Denuvo token files are located at `<steam>/userdata/<accountId>/<appid>/pure numeric filename with no extension`. We should check for the existence of valid token files instead of just judging by folders.

Moreover, file-based judgment has many uncertainties and cannot verify token validity.

My proposal is: write the SteamID into the registry once a legitimate account completes Denuvo activation, then other accounts can share the authorization directly. This approach is more informative than file detection, as it permanently records the last successfully activated account data.

The core lies in capturing the exact successful activation moment, which is also the timing to switch SteamID (refer to: https://github.com/OpenSteam001/OpenSteamTool#future).

I have tested many Denuvo-protected games, including those with Steam stub and official self-developed DRM. Frankly speaking, the current solution is not elegant enough.

#### Comment 2 by `3circledesign` at `2026-05-17T16:30:12Z`

Okay and thank you, I shall take this information and move from there. 

Edit: I've tested again, the 1.4.2 .dll's didnt work even after using legitimate account.
However, with the above code change build, this works with own account after borrowing legit acount for activation.

Game tested is The First Berserker Khazan and Undisputed.


#### Comment 3 by `idkjace` at `2026-05-18T10:59:32Z`

my code records the steamid like 001 said its more effective and not hassle, you never know what will be on the userdata folder on each denuvo game if its just detect numeric file

#### Comment 4 by `3circledesign` at `2026-05-18T16:37:19Z`

> my code records the steamid like 001 said its more effective and not hassle, you never know what will be on the userdata folder on each denuvo game if its just detect numeric file

I'm trying to replicate this now recording the steamid in registry, however it only happens If I use the "borrow account", never got it to work with "Legit account". Trying to find which one triggers it.

#### Comment 5 by `ArtyomCodes` at `2026-05-22T16:23:28Z`

Both don't work for me.

---

## Issue #33: Multiple OST issues: Hot reload inconsistency, Steam launch hook failure, and game start loop

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `B-I-A-O`
- **Created:** `2026-05-17T15:47:49Z` | **Updated:** `2026-05-28T10:29:54Z` | **Closed:** `2026-05-28T10:29:54Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/33

### Body

Some issues encountered using version 1.4.3:

1. Hot reload function: For installed games, deleting the Lua file will restore the corresponding game in the library to purchased items. However, for uninstalled games, deleting the Lua file leaves the game still present, but clicking install will prompt a license failure. The problem is that the game card isn't immediately removed; a game restart is required for complete removal.

2. Some users experience no hooking when launching Steam, causing the function to fail. Most of these users are on the 25h2 system; other systems also experience this, but less frequently. The issue might be that Steam launches first, causing the hooking to fail. Using the debug version, no error logs are generated, or there are no logs at all.

3. Many users are experiencing a cycle of clicking "Start Game," then "Stop," then "Start Game" again. Other issues, such as runtime libraries, have been addressed without success. This problem is caused by numerous factors, and it's unclear if it's a kernel issue.

These are the issues my friends have recently encountered.

### Comments (1)

#### Comment 1 by `OpenSteam001` at `2026-05-17T16:29:28Z`

**Response to the first issue:**

I haven't figured out a proper fix for this issue yet. I will try to resolve it when I have time. Killing steamwebhelp.exe directly doesn’t help at all, even though Steam will automatically create a new process. I once tried to hide relevant entries to achieve this effect, but I think this implementation is not elegant enough.

**Response to the second issue:**

Did this problem also exist in older versions? Also, please verify whether the two hooking DLLs — dwmapi and xinput1_4 — have been loaded successfully. You can confirm this by popping up a message box at key code points.

**Response to the third issue:**

I don’t fully understand what you mean. Could you please provide the log files when this issue occurs?

---

## Issue #34: Family Share: EAppReleaseState Released not applied,stuck as PreloadOnly / Prerelease

- **State:** `closed` (`completed`)
- **Labels:** bug, duplicate
- **Author:** `GanXinn`
- **Created:** `2026-05-17T17:19:01Z` | **Updated:** `2026-05-30T05:48:10Z` | **Closed:** `2026-05-30T05:48:10Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/34

### Body

Hey Guys, long time no see.

i find the some questions from family share group, for example: <Forza Horizon 6 (Appid: 2483190)>, use opensteamtool.dll & use addtoken, etc playing game button is normal, but if the steamer jion other share group, than steam client's playing game button is disable & tips wait publish datetime coming than can play the game.

we tried logout share group, the playing game button's status changed normal.

the logs file is normal, no see import error.

thanks for you :)

### Comments (2)

#### Comment 1 by `OpenSteam001` at `2026-05-18T16:27:11Z`

Thanks for the detailed report，I'll try to fix this issue.

#### Comment 2 by `OpenSteam001` at `2026-05-30T05:48:10Z`

This issue has been fixed by #75 , so I’m closing it now.

---

## Issue #35: Support client-side rich presence for all unlocked games

- **State:** `closed` (`completed`)
- **Labels:** (none)
- **Author:** `JanitorialMess`
- **Created:** `2026-05-18T16:17:35Z` | **Updated:** `2026-05-19T08:20:50Z` | **Closed:** `2026-05-19T01:35:17Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/35

### Body

I know rich presence currently only works for games launched with `-onlinefix`, since spoofing the AppID to 480 is what gets `CMsgClientGamesPlayed` past the server's ownership check.

This would be purely cosmetic, but could OpenSteamTool surface the real AppID locally so the Steam UI shows the game being played?

If this is something you want, I can make a PR. I'm considering hooking inbound `CMsgClientPersonaState` and patching our own friend entry to inject  `game_played_app_id` + `game_name` when the server doesn't broadcast them.

### Comments (3)

#### Comment 1 by `OpenSteam001` at `2026-05-18T16:25:31Z`

Awesome idea! Really appreciate your research and proposal. I’m looking forward to your PR.

#### Comment 2 by `JanitorialMess` at `2026-05-18T17:24:03Z`

Just to be clear, this issue isn't about `-onlinefix`. I just noticed that rich presence isn't working for unlocked games unless you set `-onlinefix` which spoofs AppID. 
I tested and found that steam backend refuses to broadcast if you don't own the game and spoofing AppID to 480 for all unlocked games will probably cause issues.
Currently, OpenSteamTool just shows "online" when you're playing an unlocked game. So I'm just going to make it show locally to the user. It would still show "online" to your friends, but the game to you.

**Edit:** person I was responding to seemingly deleted their comment

#### Comment 3 by `3circledesign` at `2026-05-19T08:20:50Z`

on my code, I use 480 wrapper to show game that you play to your friends steam account, although if clicked, it go to spacewar, but able to spoof the game name to steam. below are the updated code

```
// ════════════════════════════════════════════════════════════════// ════════════════════════════════════════════════════════════════
//  Hooks_NetPacket_OnlineFix
//
//  Outgoing: CMsgClientGamesPlayed (eMsg 742 / 5410)
//
//  Forces Steam's backend servers to accept and broadcast our status
//  to friends by re-routing emulated game traffic through AppId 480 (Spacewar)
// ════════════════════════════════════════════════════════════════
namespace Hooks_NetPacket_OnlineFix {

    bool HandleSend(const uint8* pBody, uint32 cbBody,
        const uint8* pHdr, uint32 cbHdr)
    {
        CMsgClientGamesPlayed msg;
        if (!msg.ParseFromArray(pBody, cbBody)) {
            LOG_ONLINEFIX_WARN("OnlineFix: failed to parse CMsgClientGamesPlayed");
            return false;
        }

        Hooks_NetPacket_RichPresence::TrackSend(msg, pHdr, cbHdr);

        bool patched = false;
        for (int i = 0; i < msg.games_played_size(); ++i) {
            auto* game = msg.mutable_games_played(i);
            AppId_t appid = static_cast<AppId_t>(game->game_id() & UINT32_MAX);

            // Check if this game is one of our custom emulated fake games
            if (LuaConfig::HasDepot(appid) || appid == kOnlineFixAppId) {
                AppId_t realAppId = (appid == kOnlineFixAppId) ? Hooks_Misc::ResolveAppId() : appid;

                if (realAppId) {
                    std::string name = Hooks_Misc::GetGameNameByAppID(realAppId);
                    if (!name.empty()) {
                        // 1. Force the backend to accept the packet by routing via Spacewar (480)
                        game->set_game_id(kOnlineFixAppId);

                        // 2. Inject our custom game name so friends' chat clients render the real title
                        game->set_game_extra_info(name);

                        patched = true;
                        LOG_ONLINEFIX_INFO("Friend Spoof: Remapped AppId {} -> 480 with string banner '{}'", realAppId, name);
                    }
                }
            }
        }

        if (!patched) return false;

        g_cbSendNewBody = static_cast<uint32>(msg.ByteSizeLong());
        if (g_cbSendNewBody > kMaxBodySize) {
            LOG_ONLINEFIX_WARN("OnlineFix: encoded size {} exceeds buffer", g_cbSendNewBody);
            return false;
        }
        if (!msg.SerializeToArray(g_SendNewBody, kMaxBodySize)) {
            LOG_ONLINEFIX_WARN("OnlineFix: failed to SerializeToArray");
            return false;
        }

        return true;
    }

} // namespace Hooks_NetPacket_OnlineFix
```

---

## Issue #37: OST cannot detect / reload the lua folder

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `1916808743-ship-it`
- **Created:** `2026-05-19T01:21:41Z` | **Updated:** `2026-05-20T15:49:46Z` | **Closed:** `2026-05-20T15:49:46Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/37

### Body

Why do I have to put the Lua files back into the ‘**steam/config/lua**' folder every time I restart Steam?
I downloaded OpenSteamTool from GitHub and also got the .toml configuration files, but I still need to move the files manually every time. It seems the tool fails to detect the '**steam/config/lua**' directory automatically. Does anyone have a solution?

### Comments (2)

#### Comment 1 by `OpenSteam001` at `2026-05-20T07:52:33Z`

Try using the debug version of OpenSteamTool first. After running it, locate the opensteamtool folder in your Steam directory, find the log files inside it, then package and upload those logs. 

#### Comment 2 by `1916808743-ship-it` at `2026-05-20T15:42:39Z`

Sorry, it was just a false alarm. The issue wasn't caused by OpenSteamTool. Conflicts arose due to other tools I used previously. After reinstalling Steam, all functions work perfectly now. Thanks a lot for your prompt reply. Wish this project continued success!



---

## Issue #38: Feature Request: Portable

- **State:** `closed` (`completed`)
- **Labels:** enhancement
- **Author:** `turusudiro`
- **Created:** `2026-05-19T16:04:51Z` | **Updated:** `2026-05-26T07:38:25Z` | **Closed:** `2026-05-26T07:28:33Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/38

### Body

Just find out this excellent tools today and it's working flawlessly!
However there's no way to use OpenSteamTool without placing directly in Steam dir installation (like GL Stealth Mode any folder).
Maybe add options in .toml file to point steam and lua dir?
Thank you!

### Comments (3)

#### Comment 1 by `qiqi520i` at `2026-05-23T19:18:07Z`

Anyway, dwmapi.dll and xinput1_4.dll must be placed in the Steam file, otherwise injection will not be possible

#### Comment 2 by `turusudiro` at `2026-05-23T19:29:34Z`

> Anyway, dwmapi.dll and xinput1_4.dll must be placed in the Steam file, otherwise injection will not be possible

Not really. I used my own modified version of OpenSteamTool with an export table and executed it from my WPF project. The only stuff left in Steam is the `config\lua` and `opensteamtool.toml`.

#### Comment 3 by `turusudiro` at `2026-05-26T07:28:33Z`

Alright, I figured it out. What I need to do is modify `PatternLoader.cpp` to look up pattern files where the .dll is located, and update the `LoadDiversion` function in `dllmain.cpp` to look up the Lua and config paths in the same directory where the .dll is located.

> dllmain.cpp
```
#include "dllmain.h"
#include "Hook/HookManager.h"
#include "Utils/FileWatcher.h"
#include "Utils/PatternLoader.h"
#include "Utils/Utils.h"
```
>> LoadDiversion()
```
        if (!GetCurrentDirectoryA(MAX_PATH, SteamInstallPath)) {
            return false;
        }
    sprintf_s(SteamclientPath, MAX_PATH, "%s\\steamclient64.dll",  SteamInstallPath);
    sprintf_s(SteamUIPath,     MAX_PATH, "%s\\steamui.dll",        SteamInstallPath);
    sprintf_s(DiversionPath,   MAX_PATH, "%s\\bin\\diversion.dll", SteamInstallPath);

    std::string dllDir = Utils::GetDllDirectory().string();

    // Set ConfigPath to look next to the DLL
    sprintf_s(ConfigPath, MAX_PATH, "%s\\opensteamtool.toml", dllDir.c_str());

    // Set LuaDir to look inside the config/lua folder next to the DLL
    std::string luaPathStr = (std::filesystem::path(dllDir) / "config" / "lua").string();
    strcpy_s(LuaDir, MAX_PATH, luaPathStr.c_str());
    ---rest of the code---
```

> PatternLoader.cpp
```
#include "PatternLoader.h"
#include "Config.h"
#include "Hash.h"
#include "Log.h"
#include "WinHttp.h"
#include "Utils.h"
```
>> ShowDownloadFailedPopup()
```
    std::thread([dllName, sha256, ghSubdir]() {
        std::string msg =
            "OpenSteamTool: signature file not found for " + dllName + ".\n\n"
            "  Steam DLL: " + dllName + "\n"
            "  SHA-256:   " + sha256 + "\n\n"
            "Steam was likely just updated and the matching pattern file is "
            "not yet published on the steam-monitor server. Hooks that depend "
            "on " + dllName + " are disabled for this session; other modules "
            "are unaffected.\n\n"
            "You can:\n"
            "  1. Wait for the next signature update (usually within hours of "
            "a new Steam build), then restart Steam.\n"
            "  2. Drop a matching TOML at:\n"
            "       <DLL>\\opensteamtool\\pattern\\" + ghSubdir + "\\" + sha256 + ".toml\n"
            "  3. Check upstream:\n"
            "       https://github.com/OpenSteam001/steam-monitor/tree/pattern/" + ghSubdir + "\n"
            "  4. Report this hash so it gets prioritized:\n"
            "       https://github.com/OpenSteam001/OpenSteamTool/issues";
        MessageBoxA(nullptr, msg.c_str(),
            "OpenSteamTool - Unsupported Steam Version",
            MB_OK | MB_ICONWARNING | MB_TOPMOST);
        }).detach();
```
>>Load()
```
    // 2. Build local cache path and make sure the directory exists.
    //    Cache lives at: <DLL>/opensteamtool/pattern/<subdir>/<sha256>.toml
    //    dllPath is always inside the Steam root directory.
    fs::path dllRoot = Utils::GetDllDirectory();
    fs::path cacheDir = dllRoot / "opensteamtool" / "pattern" / ghSubdir;
    fs::path cachePath = cacheDir / (sha256 + ".toml");
```

>Utils.h
```
#pragma once
#include <windows.h>
#include <filesystem>

namespace Utils {
    inline std::filesystem::path GetDllDirectory() {
        HMODULE hSelf = nullptr;

        GetModuleHandleExA(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCSTR>(&GetDllDirectory),
            &hSelf
        );

        char dllPath[MAX_PATH] = { 0 };
        GetModuleFileNameA(hSelf, dllPath, MAX_PATH);

        return std::filesystem::path(dllPath).parent_path();
    }
}
```

The way i inject is using simple injector exe with this code.
> injector.cpp
```
#include "Injector.h"

bool IsModuleLoaded(DWORD pid, const std::wstring& moduleName) {
    bool loaded = false;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
    if (snapshot != INVALID_HANDLE_VALUE) {
        MODULEENTRY32W entry = { sizeof(entry) };
        if (Module32FirstW(snapshot, &entry)) {
            do {
                if (_wcsicmp(entry.szModule, moduleName.c_str()) == 0) {
                    loaded = true;
                    break;
                }
            } while (Module32NextW(snapshot, &entry));
        }
        CloseHandle(snapshot);
    }
    return loaded;
}

bool InjectDllByHandle(HANDLE hProcess, const std::string& dllPath) {
    HMODULE hKernel32 = GetModuleHandleW(L"kernel32.dll");
    if (!hKernel32) return false;

    LPVOID loadLibAddr = (LPVOID)GetProcAddress(hKernel32, "LoadLibraryA");
    if (!loadLibAddr) return false;

    size_t size = dllPath.length() + 1;
    LPVOID remoteMem = VirtualAllocEx(hProcess, nullptr, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!remoteMem) return false;

    if (!WriteProcessMemory(hProcess, remoteMem, dllPath.c_str(), size, nullptr)) {
        VirtualFreeEx(hProcess, remoteMem, 0, MEM_RELEASE);
        return false;
    }

    HANDLE hThread = CreateRemoteThread(hProcess, nullptr, 0, (LPTHREAD_START_ROUTINE)loadLibAddr, remoteMem, 0, nullptr);
    if (!hThread) {
        VirtualFreeEx(hProcess, remoteMem, 0, MEM_RELEASE);
        return false;
    }

    WaitForSingleObject(hThread, INFINITE);
    CloseHandle(hThread);
    VirtualFreeEx(hProcess, remoteMem, 0, MEM_RELEASE);
    return true;
}

void StartAndInject(const std::wstring& exePath, const std::string& dllPath) {
    size_t lastSlash = exePath.find_last_of(L"\\/");
    std::wstring workingDir = (lastSlash == std::wstring::npos) ? L"" : exePath.substr(0, lastSlash);

    STARTUPINFOW si = { sizeof(si) };
    PROCESS_INFORMATION pi;
    std::vector<wchar_t> cmdBuffer(exePath.begin(), exePath.end());
    cmdBuffer.push_back(L'\0');

    std::cout << "[+] Launching target process..." << std::endl;
    if (!CreateProcessW(nullptr, cmdBuffer.data(), nullptr, nullptr, FALSE, 0, nullptr,
        workingDir.empty() ? nullptr : workingDir.c_str(), &si, &pi)) {
        throw std::runtime_error("CreateProcessW failed. Error: " + std::to_string(GetLastError()));
    }

    std::cout << "[+] Waiting for steamui.dll to load..." << std::endl;
    bool moduleFound = false;
    auto startTime = std::chrono::steady_clock::now();

    while (std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now() - startTime).count() < 15) {
        if (IsModuleLoaded(pi.dwProcessId, L"steamui.dll")) {
            moduleFound = true;
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    if (!moduleFound) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        throw std::runtime_error("Timeout reached. steamui.dll never loaded.");
    }

    std::cout << "[+] Injecting DLL..." << std::endl;
    if (!InjectDllByHandle(pi.hProcess, dllPath)) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        throw std::runtime_error("DLL injection failed.");
    }

    std::cout << "[+] Injection completed successfully." << std::endl;
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

std::wstring GetIniFilePath(const std::wstring& iniFileName) {
    wchar_t buffer[MAX_PATH];
    GetModuleFileNameW(NULL, buffer, MAX_PATH);
    std::wstring exePath(buffer);
    size_t lastSlash = exePath.find_last_of(L"\\/");
    if (lastSlash != std::wstring::npos) {
        return exePath.substr(0, lastSlash + 1) + iniFileName;
    }
    return iniFileName;
}

std::string GetAbsoluteDllPath(const std::string& rawDllPath) {
    if (rawDllPath.size() > 2 && rawDllPath[1] == ':' && rawDllPath[2] == '\\') {
        return rawDllPath;
    }

    wchar_t wBuffer[MAX_PATH];
    GetModuleFileNameW(NULL, wBuffer, MAX_PATH);
    std::wstring wExePath(wBuffer);
    size_t lastSlash = wExePath.find_last_of(L"\\/");

    std::wstring wDir = (lastSlash != std::wstring::npos) ? wExePath.substr(0, lastSlash + 1) : L"";

    std::string currentDir;
    currentDir.reserve(wDir.size());
    for (wchar_t wc : wDir) {
        currentDir.push_back(static_cast<char>(wc));
    }

    return currentDir + rawDllPath;
}

bool FileExists(const std::wstring& filePath) {
    DWORD attributes = GetFileAttributesW(filePath.c_str());
    return (attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_DIRECTORY));
}

std::wstring GetSteamPathFromRegistry() {
    HKEY hKey;
    std::wstring steamExePath = L"";

    /* Reads Steam system locations directly from the current user registry hive paths
       to handle custom installations or non-standard system drives automatically. */
    LONG result = RegOpenKeyExW(HKEY_CURRENT_USER, L"SOFTWARE\\Valve\\Steam", 0, KEY_READ, &hKey);
    if (result == ERROR_SUCCESS) {
        wchar_t buffer[MAX_PATH];
        DWORD bufferSize = sizeof(buffer);
        DWORD type = REG_SZ;

        result = RegQueryValueExW(hKey, L"SteamExe", NULL, &type, (LPBYTE)buffer, &bufferSize);
        if (result == ERROR_SUCCESS) {
            steamExePath = buffer;
        }
        RegCloseKey(hKey);
    }
    return steamExePath;
}

void ShowErrorAlert(const std::string& message) {
    std::wstring wMessage(message.begin(), message.end());
    MessageBoxW(
        NULL,
        wMessage.c_str(),
        L"Injector Error",
        MB_OK | MB_ICONERROR | MB_SETFOREGROUND
    );
}

int main() {
    try {
        std::cout << "[+] Starting Advanced Configurable Native Injector..." << std::endl;

        std::wstring iniPath = GetIniFilePath(L"config.ini");
        std::wstring steamPathFromReg = GetSteamPathFromRegistry();

        if (!FileExists(iniPath)) {
            std::cout << "[-] config.ini not found! Generating a new one..." << std::endl;

            std::wstring defaultExe = !steamPathFromReg.empty() ? steamPathFromReg : L"C:\\Program Files (x86)\\Steam\\steam.exe";
            std::wstring defaultDll = L"opensteamtool.dll";

            WritePrivateProfileStringW(L"Settings", L"ExePath", defaultExe.c_str(), iniPath.c_str());
            WritePrivateProfileStringW(L"Settings", L"DllPath", defaultDll.c_str(), iniPath.c_str());

            std::cout << "[+] config.ini successfully generated with dynamic defaults." << std::endl;
        }

        wchar_t wExePathBuffer[MAX_PATH] = { 0 };
        wchar_t wDllPathBuffer[MAX_PATH] = { 0 };

        GetPrivateProfileStringW(L"Settings", L"ExePath", L"", wExePathBuffer, MAX_PATH, iniPath.c_str());
        GetPrivateProfileStringW(L"Settings", L"DllPath", L"", wDllPathBuffer, MAX_PATH, iniPath.c_str());

        std::wstring exePath(wExePathBuffer);
        std::wstring wDllPathStr(wDllPathBuffer);

        if (exePath.empty() || wDllPathStr.empty()) {
            throw std::runtime_error("Failed to read configurations. Check if parameters inside config.ini are filled.");
        }

        int sizeNeeded = WideCharToMultiByte(CP_UTF8, 0, wDllPathStr.c_str(), -1, NULL, 0, NULL, NULL);
        std::string rawDllPath(sizeNeeded - 1, 0);
        WideCharToMultiByte(CP_UTF8, 0, wDllPathStr.c_str(), -1, &rawDllPath[0], sizeNeeded, NULL, NULL);

        if (rawDllPath.empty()) {
            throw std::runtime_error("DllPath parameter inside config.ini is empty.");
        }

        std::string absoluteDllPath = GetAbsoluteDllPath(rawDllPath);

        std::wcout << L"[+] Config Loaded! Target Exe: " << exePath << std::endl;
        std::cout << "[+] Payload Target: " << absoluteDllPath << std::endl;

        if (!FileExists(exePath)) {
            throw std::runtime_error("Error: The target Steam executable could not be found at the specified path!");
        }

        std::wstring wAbsoluteDllPath(absoluteDllPath.begin(), absoluteDllPath.end());
        if (!FileExists(wAbsoluteDllPath)) {
            throw std::runtime_error("Error: The target payload DLL could not be found at the calculated path!");
        }

        StartAndInject(exePath, absoluteDllPath);
        std::cout << "[+] Operation finished successfully." << std::endl;
    }
    catch (const std::exception& ex) {
        std::cerr << "[-] Error: " << ex.what() << std::endl;
        ShowErrorAlert(ex.what());
        return 1;
    }
    return 0;
}
```
> Injector.h
```
#pragma once

#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <tlhelp32.h>
#include <chrono>
#include <thread>

// Core Injection & Process Control
bool IsModuleLoaded(DWORD pid, const std::wstring& moduleName);
bool InjectDllByHandle(HANDLE hProcess, const std::string& dllPath);
void StartAndInject(const std::wstring& exePath, const std::string& dllPath);

// Path & Environment Utilities
std::wstring GetIniFilePath(const std::wstring& iniFileName);
std::string GetAbsoluteDllPath(const std::string& rawDllPath);
bool FileExists(const std::wstring& filePath);
std::wstring GetSteamPathFromRegistry();

// UI Utilities
void ShowErrorAlert(const std::string& message);
```

now its fully portable without placing any dll on steamfolder, all you need is only the opensteamtool.dll and place it under injector.exe is located (you don't need those dwmapi and xinput stuff).

Also those injector code is from AI (i don't know anything about C++ stuff)

---

## Issue #39: [BUG] Controllers and overlay identity broken when launching with -onlinefix

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `JanitorialMess`
- **Created:** `2026-05-20T17:08:23Z` | **Updated:** `2026-05-22T15:50:11Z` | **Closed:** `2026-05-22T15:50:11Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/39

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1778281814

### Describe the bug

Games launched with -onlinefix have no controller support. 
The controller is detected by Windows but not by the game, and forcing Steam Input from the game's controller properties has no effect either. The in-game overlay also reports the wrong identity: screenshots are tagged as Spacewar and "View Community Hub" opens Spacewar's hub (which doesn't exist so it goes to the homepage automatically).

The -onlinefix path rewrites the launched game's CGameID to 480 (Spacewar), but two downstream consumers also key on that rewritten value:
- `SteamController::OptedInMask(appid)` returns Spacewar's mask (no opt-in, no SDL_* env vars).
- `CUser::BuildSpawnEnvBlock` writes 480 into the `SteamOverlayGameId` env var, so the overlay treats the process as Spacewar.

I have already fixed this on my fork, PR is available here (#40)

### Steps to reproduce

1. Start a game with controller support like Windblown with `-onlinefix` in launch options
2. Notice controller doesn't work. Forcing Steam Input also does not work.
3. Open the overlay and take a screenshot. It gets tagged as Spacewar. Other overlay features lead to steam home page like guides.


### Expected behavior

Controllers work in -onlinefix games the same as they do in non-onlinefix games.
Forcing Steam Input from the game's controller properties takes effect.
The in-game overlay reports the real appid: screenshots are tagged correctly and community links open the right hub.

### Actual behavior

Game sees no controller. `SDL_GAMECONTROLLER_*` env vars are unset because `SteamController::OptedInMask` is queried with appid 480.
Forcing Steam Input has no effect for the same reason.
Overlay `SteamOverlayGameId` is 480, so screenshots and community links resolve to Spacewar / homepage.

### Comments (1)

#### Comment 1 by `oraphiio` at `2026-05-22T15:47:49Z`

you need to change steaminput for spacewar and not the game i think

---

## Issue #41: [BUG] Multiple bugs found via static code analysis: race conditions, memory leaks, thread-safety issues, and more (13 issues)

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `nodecspro`
- **Created:** `2026-05-20T19:03:17Z` | **Updated:** `2026-06-09T10:31:39Z` | **Closed:** `2026-05-25T15:06:06Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/41

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

Latest available

### Windows version

N/A — bugs found via static code analysis, not runtime testing

### Describe the bug

### 🔴 BUG-01 — Race condition on DLL unload
**File:** `src/dllmain.cpp`

`InitThread` is launched asynchronously, but `DLL_PROCESS_DETACH` immediately calls `CoreUnhook()` without waiting for the thread to finish. If Steam unloads the DLL quickly, hooks can be removed before they were installed — or in the middle of installation. This is Undefined Behavior and a potential crash.

**Current code:**
```cpp
// DLL_PROCESS_ATTACH
HANDLE h = CreateThread(nullptr, 0, InitThread, hModule, 0, nullptr);
if (h) CloseHandle(h); // handle discarded, thread never joined

// DLL_PROCESS_DETACH
FileWatcher::Stop();
SteamUI::CoreUnhook();
SteamClient::CoreUnhook(); // called without waiting for InitThread
```

**Fix:**
```cpp
static HANDLE g_InitThread = nullptr;
static std::atomic<bool> g_InitDone{false};

// DLL_PROCESS_ATTACH:
g_InitThread = CreateThread(nullptr, 0, InitThread, hModule, 0, nullptr);

// End of InitThread:
g_InitDone.store(true);

// DLL_PROCESS_DETACH:
if (g_InitThread) {
    WaitForSingleObject(g_InitThread, 5000);
    CloseHandle(g_InitThread);
    g_InitThread = nullptr;
}
if (g_InitDone.load()) {
    FileWatcher::Stop();
    SteamUI::CoreUnhook();
    SteamClient::CoreUnhook();
}
```

---

### 🔴 BUG-02 — Writing into Steam's const packet buffer
**File:** `src/Hook/Hooks_NetPacket.cpp`
**Functions:** `HandleRecv_GetUserStatsResponse`, `HandleRecv_ClientGetUserStatsResponse`

Both handlers serialize a modified protobuf message directly back into `const uint8* pBody` via `const_cast`. This buffer belongs to Steam and may reside in read-only memory. Writing to it is undefined behavior and a potential access violation.

**Current code:**
```cpp
// In HandleRecv_GetUserStatsResponse:
if (!resp.SerializeToArray(const_cast<uint8*>(pBody), cbBody)) { ... }
g_ResizedInPlace = true;

// In HandleRecv_ClientGetUserStatsResponse:
if (!resp.SerializeToArray(const_cast<uint8*>(pBody), cbBody))
    return false;
g_ResizedInPlace = true;
```

**Fix:** Write into `g_NewBody` and set `g_NeedReplaceBody = true`, the same pattern used by all other handlers:
```cpp
g_cbNewBody = static_cast<uint32>(resp.ByteSizeLong());
if (g_cbNewBody > kMaxBodySize) return false;
if (!resp.SerializeToArray(g_NewBody, kMaxBodySize)) return false;
g_NeedReplaceBody = true;
// Do NOT set g_ResizedInPlace
```

---

### 🔴 BUG-03 — Unbounded growth of `g_JobIdToAppId` (memory leak)
**File:** `src/Hook/Hooks_NetPacket.cpp` — `Hooks_NetPacket_UserStats`

Entries are added to `g_JobIdToAppId` on every `Player.GetUserStats` send, but are only removed on a successful matching response. If the response is lost (timeout, network error, server drop), the entry is never removed. Over long sessions with frequent requests this is an unbounded memory leak.

**Current code:**
```cpp
// Send — always adds:
g_JobIdToAppId[jobId] = appId;

// Recv — only erases on success:
auto it = g_JobIdToAppId.find(jobId);
if (it != g_JobIdToAppId.end()) {
    appId = it->second;
    g_JobIdToAppId.erase(it); // never called on dropped packet
}
```

**Fix:** Store a timestamp alongside each entry and prune stale entries on each send:
```cpp
struct JobEntry { AppId_t appId; std::chrono::steady_clock::time_point ts; };
std::unordered_map<uint64, JobEntry> g_JobIdToAppId;

// At the top of HandleSend_GetUserStats:
auto now = std::chrono::steady_clock::now();
std::erase_if(g_JobIdToAppId, [&](const auto& kv) {
    return (now - kv.second.ts) > std::chrono::seconds(30);
});
g_JobIdToAppId[jobId] = { appId, now };
```

---

### 🟠 BUG-04 — `EnsureConnection` does not validate the host
**File:** `src/Hook/Hooks_Manifest.cpp`

`EnsureConnection` reuses an existing connection if `g_hSession && g_hConnect`, but **never checks whether the host matches**. If the config is hot-reloaded from `wudrm` to `steamrun`, manifest requests will continue going to the old host.

**Current code:**
```cpp
void EnsureConnection(const wchar_t* host, INTERNET_PORT port, bool tls) {
    // Already connected to the right host — reuse  ← comment is wrong
    if (g_hSession && g_hConnect)
        return; // host is never checked
}
```

**Fix:**
```cpp
static std::wstring g_currentHost;
static INTERNET_PORT g_currentPort = 0;

void EnsureConnection(const wchar_t* host, INTERNET_PORT port, bool tls) {
    if (g_hSession && g_hConnect
        && g_currentHost == host && g_currentPort == port)
        return;

    CloseConnection();
    g_currentHost = host;
    g_currentPort = port;
    // ... rest of init
}
```

---

### 🟠 BUG-05 — `g_OnlineFixRealAppId` accessed from multiple threads without synchronization
**File:** `src/Hook/Hooks_Misc.cpp`

`g_OnlineFixRealAppId` is a plain `AppId_t` written from a VEH handler and read from `ResolveAppId()`, both called from arbitrary threads. There is no `std::atomic` or mutex. This is a data race and undefined behavior per the C++ standard.

**Current code:**
```cpp
AppId_t g_OnlineFixRealAppId; // plain variable, no synchronization

// Write (VEH, any thread):
g_OnlineFixRealAppId = appId;

// Read (hooks, any thread):
if (g_OnlineFixRealAppId) return g_OnlineFixRealAppId;
```

**Fix:**
```cpp
std::atomic<AppId_t> g_OnlineFixRealAppId{0};

// Write:
g_OnlineFixRealAppId.store(appId, std::memory_order_release);

// Read:
AppId_t id = g_OnlineFixRealAppId.load(std::memory_order_acquire);
if (id) return id;
```

---

### 🟠 BUG-06 — Packet ring buffer accessed without synchronization
**File:** `src/Hook/Hooks_NetPacket.cpp`

`g_RecvPacketPool` and `g_SendPacketPool` (8 slots each) are accessed via unprotected index variables. If two Steam threads call `ReplaceRecvPacket` or `ReplaceSendPacket` concurrently, they will write to the same slot and corrupt packet data.

**Current code:**
```cpp
uint8 g_RecvPacketPool[kPacketPoolSize][kMaxPacketSize]; // no lock
int g_RecvPacketPoolIdx = 0;

inline void ReplaceRecvPacket(...) {
    uint8* buf = g_RecvPacketPool[g_RecvPacketPoolIdx]; // race condition
    ...
    g_RecvPacketPoolIdx = (g_RecvPacketPoolIdx + 1) % kPacketPoolSize;
}
```

**Fix:**
```cpp
static std::mutex g_RecvPoolMutex;

inline void ReplaceRecvPacket(...) {
    std::lock_guard<std::mutex> lock(g_RecvPoolMutex);
    uint8* buf = g_RecvPacketPool[g_RecvPacketPoolIdx];
    ...
    g_RecvPacketPoolIdx = (g_RecvPacketPoolIdx + 1) % kPacketPoolSize;
}
```

---

### 🟠 BUG-07 — `m_Size` not updated after `CUtlMemoryGrow` in `LoadPackage`
**File:** `src/Hook/Hooks_Package.cpp`

After calling `oCUtlMemoryGrow`, elements are written into `m_Memory.m_pMemory[oldSize + i]`, but `m_Size` is never incremented. Steam iterates the vector using `m_Size`, so all newly added AppIds are invisible.

**Current code:**
```cpp
oCUtlMemoryGrow(&pInfo->AppIdVec, numToAdd);
for (uint32 i = 0; i < numToAdd; i++)
    pInfo->AppIdVec.m_Memory.m_pMemory[oldSize + i] = appIds[i];
// m_Size is NOT updated
```

**Fix:**
```cpp
oCUtlMemoryGrow(&pInfo->AppIdVec, numToAdd);
for (uint32 i = 0; i < numToAdd; i++)
    pInfo->AppIdVec.m_Memory.m_pMemory[oldSize + i] = appIds[i];
pInfo->AppIdVec.m_Size = oldSize + numToAdd; // ← add this line
```

---

### 🟡 BUG-08 — Missing buffer size check before `SerializeToArray` in `HandleSend_GetUserStats`
**File:** `src/Hook/Hooks_NetPacket.cpp`

Unlike `Hooks_NetPacket_AccessToken::HandleSend`, `HandleSend_GetUserStats` calls `SerializeToArray` without first verifying that the encoded size fits in `g_SendNewBody`. If the protobuf message exceeds `kMaxBodySize` (8092 bytes), this is a buffer overrun.

**Current code:**
```cpp
g_cbSendNewBody = static_cast<uint32>(req.ByteSizeLong());
// No size check here
if (!req.SerializeToArray(g_SendNewBody, kMaxBodySize)) { ... }
```

**Fix:**
```cpp
g_cbSendNewBody = static_cast<uint32>(req.ByteSizeLong());
if (g_cbSendNewBody > kMaxBodySize) {
    LOG_ACHIEVEMENT_WARN("GetUserStats: encoded size {} exceeds buffer", g_cbSendNewBody);
    return false;
}
if (!req.SerializeToArray(g_SendNewBody, kMaxBodySize)) { ... }
```

---

### 🟡 BUG-09 — O(N) linear scan for IPC handler lookup on every packet
**File:** `src/Hook/Hooks_IPC.cpp`

`FindHandler` iterates the full `g_Handlers` vector on every IPC message. This is a hot path called continuously in the background by Steam. Replacing with `std::unordered_map` gives O(1) lookup.

**Current code:**
```cpp
static const IpcHandlerEntry* FindHandler(EIPCInterface iface, uint32 funcHash) {
    for (auto& e : g_Handlers) { // O(N) every call
        if (e.interfaceID == iface && e.funcHash == funcHash) return &e;
    }
    return nullptr;
}
```

**Fix:**
```cpp
struct IpcKey {
    EIPCInterface iface; uint32 funcHash;
    bool operator==(const IpcKey& o) const {
        return iface == o.iface && funcHash == o.funcHash;
    }
};
struct IpcKeyHash {
    size_t operator()(const IpcKey& k) const {
        return std::hash<uint64_t>{}((uint64_t)k.iface << 32 | k.funcHash);
    }
};
std::unordered_map<IpcKey, IpcHandlerEntry, IpcKeyHash> g_Handlers; // O(1)
```

---

### 🟡 BUG-10 — `strstr(cmdLine, "-onlinefix")` matches substrings
**File:** `src/Hook/Hooks_Misc.cpp`

`strstr` will match `-onlinefix` inside any longer token such as `-onlinefix2`, `--onlinefix`, or `-onlinefix_v2`, causing unintended activation of the OnlineFix mode.

**Current code:**
```cpp
if (LuaConfig::HasDepot(appId) && cmdLine && strstr(cmdLine, "-onlinefix")) {
```

**Fix — whole-word match:**
```cpp
static bool HasExactFlag(const char* cmdLine, const char* flag) {
    const char* pos = cmdLine;
    const size_t len = strlen(flag);
    while ((pos = strstr(pos, flag)) != nullptr) {
        bool startOk = (pos == cmdLine || pos[-1] == ' ');
        bool endOk   = (pos[len] == '\0' || pos[len] == ' ');
        if (startOk && endOk) return true;
        pos += len;
    }
    return false;
}

if (LuaConfig::HasDepot(appId) && cmdLine && HasExactFlag(cmdLine, "-onlinefix")) {
```

---

### 🟡 BUG-11 — Fragile manual JSON parsing in `FetchSteamRun`
**File:** `src/Hook/Hooks_Manifest.cpp`

The `{"content":"..."}` response from `manifest.steam.run` is parsed by chaining `std::string::find('"')`. Any whitespace, field reordering, or API format change will cause silent failure — the manifest code will not be retrieved.

**Current code:**
```cpp
if (size_t key = r.body.find("\"content\""); key != std::string::npos) {
    if (size_t q1 = r.body.find('"', key + 9); q1 != std::string::npos) {
        if (size_t q2 = r.body.find('"', q1 + 1); q2 != std::string::npos) {
            // fragile
        }
    }
}
```

**Fix — use `std::regex` (no new dependencies):**
```cpp
std::regex re(R"("content"\s*:\s*"(\d+)")");
std::smatch m;
if (std::regex_search(r.body, m, re)) {
    uint64_t code = 0;
    auto [_, ec] = std::from_chars(m[1].first, m[1].second, code);
    if (ec == std::errc{}) { *outRequestCode = code; return true; }
}
```

---

### 🔵 BUG-12 — Typo in variable name: `hMdoule` → `hModule`
**File:** `src/dllmain.cpp`

`diversion_hMdoule` should be `diversion_hModule`. Does not affect runtime but impedes readability and grep.

**Fix:** Rename everywhere: `diversion_hMdoule` → `diversion_hModule`.

---

### 🔵 BUG-13 — `GetCurrentDirectoryA` is unreliable as the Steam install path
**File:** `src/dllmain.cpp`

`GetCurrentDirectoryA` returns the process working directory, which is not guaranteed to match the Steam installation directory. If Steam changes its `cwd` (or is launched from a shortcut with a different start-in path), all derived paths (`steamclient64.dll`, `config/lua/`, `opensteamtool.toml`) will be wrong.

**Fix — derive path from the loaded module itself:**
```cpp
bool LoadDiversion() {
    char modulePath[MAX_PATH] = {};
    HMODULE hSelf = nullptr;
    GetModuleHandleExA(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCSTR>(&LoadDiversion), &hSelf);
    GetModuleFileNameA(hSelf, modulePath, MAX_PATH);
    PathRemoveFileSpecA(modulePath); // strip filename, keep directory
    strncpy_s(SteamInstallPath, MAX_PATH, modulePath, _TRUNCATE);
    // ... rest of function unchanged
}
```

---

## Summary table

| ID | Severity | File | Issue |
|---|---|---|---|
| BUG-01 | 🔴 CRITICAL | `dllmain.cpp` | Race condition on DLL unload (`InitThread` vs `CoreUnhook`) |
| BUG-02 | 🔴 CRITICAL | `Hooks_NetPacket.cpp` | Writing into Steam's `const` packet buffer via `const_cast` |
| BUG-03 | 🔴 CRITICAL | `Hooks_NetPacket.cpp` | `g_JobIdToAppId` never cleaned up on dropped packets → memory leak |
| BUG-04 | 🟠 HIGH | `Hooks_Manifest.cpp` | `EnsureConnection` ignores host change on config hot-reload |
| BUG-05 | 🟠 HIGH | `Hooks_Misc.cpp` | `g_OnlineFixRealAppId` written/read from multiple threads without `atomic` |
| BUG-06 | 🟠 HIGH | `Hooks_NetPacket.cpp` | Packet ring buffer (8 slots) has no mutex — data race under concurrent calls |
| BUG-07 | 🟠 HIGH | `Hooks_Package.cpp` | `m_Size` not updated after `CUtlMemoryGrow` — new AppIds invisible to Steam |
| BUG-08 | 🟡 MEDIUM | `Hooks_NetPacket.cpp` | Missing `ByteSizeLong > kMaxBodySize` guard in `HandleSend_GetUserStats` |
| BUG-09 | 🟡 MEDIUM | `Hooks_IPC.cpp` | O(N) linear handler lookup on every IPC packet — use `unordered_map` |
| BUG-10 | 🟡 MEDIUM | `Hooks_Misc.cpp` | `strstr("-onlinefix")` matches substrings like `-onlinefix2` |
| BUG-11 | 🟡 MEDIUM | `Hooks_Manifest.cpp` | Fragile manual JSON parsing — silent failure on any API format change |
| BUG-12 | 🔵 LOW | `dllmain.cpp` | Typo: `diversion_hMdoule` should be `diversion_hModule` |
| BUG-13 | 🔵 LOW | `dllmain.cpp` | `GetCurrentDirectoryA` unreliable as Steam install path |

### Steps to reproduce

The bugs below are code-level issues found by reading the source. Where applicable, reproduction notes are included per bug.

### Expected behavior

The DLL loads, hooks, and unloads safely without crashes, memory leaks, or data corruption. Packet replacement, IPC dispatch, and manifest fetching work correctly under concurrent Steam threads.

### Actual behavior

Several critical paths are unsafe:
- The DLL can crash on unload due to a race condition between `InitThread` and `DLL_PROCESS_DETACH`.
- Two handlers write directly into Steam's own `const` packet buffers, which is undefined behavior.
- `g_JobIdToAppId` grows unboundedly on dropped packets.
- Multiple global variables shared between threads have no synchronization.

### Log files

N/A — static analysis, no runtime logs.

### Lua configuration (if relevant)

```lua
N/A
```

### Additional context

This bug report was produced with the assistance of an AI code analysis tool.

All identified issues and suggested fixes were reviewed against the actual source of commit `4ad3855` (main, 2026-05-20). The AI retrieved and read the following source files directly from the repository:

- `src/dllmain.cpp`
- `src/Hook/HookManager.cpp`
- `src/Hook/Hooks_IPC.cpp`
- `src/Hook/Hooks_IPC_ISteamUser.cpp`
- `src/Hook/Hooks_Manifest.cpp`
- `src/Hook/Hooks_Misc.cpp`
- `src/Hook/Hooks_NetPacket.cpp`
- `src/Hook/Hooks_Package.cpp`

The suggested fixes are based on static analysis only and have **not been compiled or tested at runtime**. Please treat them as starting points — the actual implementation may require adjustments based on internal types, macros, and project conventions.

### Comments (5)

#### Comment 1 by `darkesth2o` at `2026-05-22T02:08:08Z`

I was wondering why closing Steam caused the spinning cursor circle everytime. Fixed with these fixes.  Edit*  Well actually still does that for some reason.

#### Comment 2 by `nodecspro` at `2026-05-22T07:23:24Z`

The spinning cursor on close is actually caused by **several independent blocking waits** that all stack up during `DLL_PROCESS_DETACH` — BUG-01 only removes one of them. Here's what's still blocking:

| Source | Max block time | Reason |
|---|---|---|
| `WaitForSingleObject` (BUG-01 fix) | 5 sec | Waits for `InitThread` to finish |
| `future.wait_for` in manifest hook | **12 sec** | Waits for in-flight HTTP manifest request |
| `FileWatcher::Stop()` | unknown | Stuck on `ReadDirectoryChangesW` |
| `WinHttpCloseHandle` | unknown | Blocks if a request is still pending |

The proper fix is a **global shutdown flag** that every blocking loop checks, so they all bail out immediately instead of waiting out their timeouts:

```cpp
// Global:
std::atomic<bool> g_Shutdown{false};

// DLL_PROCESS_DETACH — set it first, before anything else:
g_Shutdown.store(true);

// Then in every wait loop, e.g. the manifest future:
for (int i = 0; i < kMaxWaitSeconds * 10; ++i) {
    if (g_Shutdown.load()) return; // exit immediately on shutdown
    if (future.wait_for(std::chrono::milliseconds(100))
        == std::future_status::ready) break;
}
```

Same pattern should be applied inside `FileWatcher` and anywhere else that loops or waits. Once all blocking paths respect `g_Shutdown`, Steam should close instantly.

#### Comment 3 by `OpenSteam001` at `2026-05-25T09:56:56Z`

Thanks for the detailed report. I reviewed each item.

## Triage

### BUG-01: Race condition on DLL unload

I will take a closer look at this one. 

### BUG-02 / BUG-06 / BUG-08: NetPacket memory management

These are related to the current NetPacket buffer handling implementation.

I may refactor the NetPacket memory management in the future, including packet buffer ownership, synchronization, and size validation. For now, I am not planning an immediate fix unless there is a reproducible crash or corruption case.

### BUG-03: `g_JobIdToAppId` cleanup

I understand the concern, but in practice the probability and impact of this leak should be very small. Even if some entries are not cleaned up due to lost responses, the memory growth should be limited in normal usage.

If you can provide a benchmark, reproduction case, or evidence showing meaningful unbounded growth over a real session, I can reconsider the priority.

### BUG-04: `EnsureConnection` host change

The current config system does not support hot reload. Because of that, changing the host at runtime is not currently a supported scenario, so I do not consider this a bug at the moment.

### BUG-05: `g_OnlineFixRealAppId` synchronization

This is a valid theoretical data race. The actual probability of it causing a problem should be very low, so I do not plan to change it immediately, but I may address it later.

### BUG-07: `CUtlMemoryGrow` and `m_Size`

I do not consider this a bug. `CUtlMemoryGrow` is expected to update the size in this usage.

If there is a concrete reproduction showing that newly added AppIds are invisible to Steam, please provide it.

### BUG-09: IPC handler lookup

The number of handlers is currently small, and this path has not shown any measurable performance issue in practice. I prefer the current vector-based implementation because it is simple and readable.

I do not plan to replace it with `std::unordered_map` unless there is profiling data showing this is a real bottleneck.

### BUG-10: `-onlinefix` substring matching

I do not consider this a bug. This is an internal launch parameter, and games are not expected to use this argument or similar variants.

### BUG-11: Manual JSON parsing

I agree that the parser is minimal, but I do not think `std::regex` is necessary here. It would be heavier than needed for the current response format.

If the upstream API response format changes, I will update the parsing code accordingly.

### BUG-12: Typo in variable name

Agreed. I will fix `diversion_hMdoule` to `diversion_hModule`.

### BUG-13: `GetCurrentDirectoryA` as Steam path

I do not currently consider this a realistic issue for the supported launch flow. If there is a reproducible case where Steam starts with a different working directory and breaks OpenSteamTool path resolution, please provide the exact steps.

## Summary

I will consider improving BUG-01, may refactor the NetPacket-related items later, and will fix the typo in BUG-12.

For the remaining items, I do not currently consider them actionable without a concrete reproduction, benchmark, or evidence that they affect real usage.


#### Comment 4 by `darkesth2o` at `2026-06-08T19:56:03Z`

> The spinning cursor on close is actually caused by **several independent blocking waits** that all stack up during `DLL_PROCESS_DETACH` — BUG-01 only removes one of them. Here's what's still blocking:
> Source 	Max block time 	Reason
> `WaitForSingleObject` (BUG-01 fix) 	5 sec 	Waits for `InitThread` to finish
> `future.wait_for` in manifest hook 	**12 sec** 	Waits for in-flight HTTP manifest request
> `FileWatcher::Stop()` 	unknown 	Stuck on `ReadDirectoryChangesW`
> `WinHttpCloseHandle` 	unknown 	Blocks if a request is still pending
> 
> The proper fix is a **global shutdown flag** that every blocking loop checks, so they all bail out immediately instead of waiting out their timeouts:
> 
> // Global:
> std::atomic<bool> g_Shutdown{false};
> 
> // DLL_PROCESS_DETACH — set it first, before anything else:
> g_Shutdown.store(true);
> 
> // Then in every wait loop, e.g. the manifest future:
> for (int i = 0; i < kMaxWaitSeconds * 10; ++i) {
>     if (g_Shutdown.load()) return; // exit immediately on shutdown
>     if (future.wait_for(std::chrono::milliseconds(100))
>         == std::future_status::ready) break;
> }
> 
> Same pattern should be applied inside `FileWatcher` and anywhere else that loops or waits. Once all blocking paths respect `g_Shutdown`, Steam should close instantly.

Still seems to take some effort when closing. Im wondering there is more efficient technique to close and do the things it needs to. 

#### Comment 5 by `nodecspro` at `2026-06-09T10:30:12Z`

> Still seems to take some effort when closing. Im wondering there is more efficient technique to close and do the things it needs to.


The most efficient fix here is actually much simpler than a `g_Shutdown` flag — **skip cleanup entirely when the process is exiting**.

When Steam closes, `pvReserved` in `DllMain` is **non-null**, which is Windows way of saying: *"the process is dying, all threads are already frozen"*. At that point Steam will never call a hooked function again, so running `DetourDetach` + `WaitForSingleObject` + `WinHttpCloseHandle` is pure wasted time — that's exactly what causes the spinning cursor.

The fix is a single `if` check:

```cpp
else if (dwReason == DLL_PROCESS_DETACH) {
    if (pvReserved != nullptr) {
        // Process is exiting — all threads frozen, no hooks will fire.
        // Skip cleanup entirely and return instantly.
        return TRUE;
    }
    // Only reached on explicit FreeLibrary() — do full teardown.
    FileWatcher::Stop();
    SteamUI::CoreUnhook();
    SteamClient::CoreUnhook();
}
```

The rule is straightforward:

| `pvReserved` | Cause | Action |
|---|---|---|
| `!= nullptr` | Process exit | Return immediately — skip everything |
| `== nullptr` | Explicit `FreeLibrary()` | Full cleanup as usual |

No `g_Shutdown` flag, no timeout loops, no `WaitForSingleObject` — Steam closes instantly because Windows cleans up the memory itself on process exit anyway.

This is documented behaviour: [DllMain — lpvReserved](https://learn.microsoft.com/en-us/windows/win32/dlls/dllmain)

---

## Issue #42: [BUG] Some games may have update bugs.

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `Carbiy001`
- **Created:** `2026-05-21T14:25:44Z` | **Updated:** `2026-05-22T17:55:48Z` | **Closed:** `2026-05-22T09:12:41Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/42

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1778281814

### Windows version

Windows 11 25H2

### Describe the bug

Some games may have update bugs.
I've discovered a game called DRAGON BALL Z: KAKAROT that has this update bug. (APP ID is 851850)
I've already updated to the latest version, but I'm still getting this update error message.

<img width="683" height="315" alt="Image" src="https://github.com/user-attachments/assets/84c0ba5b-1c47-42b8-83f9-78753617111c" />

<img width="1712" height="121" alt="Image" src="https://github.com/user-attachments/assets/68612a9c-19bc-4568-b7a2-2647bfb632e1" />

### Steps to reproduce

1. Place DLLs in Steam root directory
2. Launch Steam
3. Update Game

### Expected behavior

Update complete

### Actual behavior

Unable to complete update

### Log files

Some games may have update bugs.

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (5)

#### Comment 1 by `LazyPie12` at `2026-05-21T14:36:28Z`

Some DLCs require a depotKey; you have unlocked the DLC, but the corresponding depotKey was not provided.

#### Comment 2 by `Carbiy001` at `2026-05-22T01:16:38Z`

> Some DLCs require a depotKey; you have unlocked the DLC, but the corresponding depotKey was not provided.

I have removed the invalid DLC content.

#### Comment 3 by `Carbiy001` at `2026-05-22T01:18:38Z`

> Some DLCs require a depotKey; you have unlocked the DLC, but the corresponding depotKey was not provided.

The current situation is that I can run the game normally, but the download page keeps showing an update failure message, and the content is still encrypted.

#### Comment 4 by `OpenSteam001` at `2026-05-22T09:12:34Z`

this is a Lua config issue, not an ost bug.

#### Comment 5 by `Carbiy001` at `2026-05-22T17:55:48Z`

> 这是Lua配置的问题，不是原声bug。

I'm sure there's nothing wrong with my Lua configuration because I switched to SteamTools to update, then switched back to the OTS kernel (a clean switch), and that's when the update notification appeared. The game has already been updated, and the notification doesn't disappear.

---

## Issue #44: [FEATURE] How can I run Denuvo-protected games?

- **State:** `closed` (`completed`)
- **Labels:** enhancement
- **Author:** `ArtyomCodes`
- **Created:** `2026-05-21T21:52:50Z` | **Updated:** `2026-05-25T09:30:12Z` | **Closed:** `2026-05-25T09:30:12Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/44

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

I couldn't get it to work with Denuvo protected games.

### Proposed solution

How can I run Denuvo-protected games?

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (14)

#### Comment 1 by `LazyPie12` at `2026-05-22T01:22:08Z`

You need to setAppTicket and setETicket

#### Comment 2 by `ArtyomCodes` at `2026-05-22T07:06:31Z`

Thanks for your comment, but even though I've used it, it's still not working.

addappid(3764200)

-- Depot Keys and Manifests
addappid(3764201,0,"bdf443ffde6449192b9863c0fa5e3cda31fdaa5e4d33e5bcded62dc2085b7cb8")
setManifestid(3764201,"2990234554016452841")

addappid(3764203,0,"b2e820287e6e3f32d1ccb3f2f8c95ec3783e8c0a75abab5d311a0a648626fd92")
setManifestid(3764203,"8536000884170430262")

addappid(3990800,0,"f5bf116706491176c9eee46a96fe1faa70b3f771d75ccb34f0c8962097a907e5")
setManifestid(3990800,"9181787779883827112")

addappid(3990820,0,"9ae4713cb4114effdd34d1cd54dbda8a560f27a05aef06fbaa0370748f69d15c")
setManifestid(3990820,"509708311968316285")

-- Denuvo Tickets
setAppTicket(3764200, "18000000000000008998152e01001001e86f3900000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000")
setETicket(3764200, "080210e68294d50b180020542a800191077c05b3f1b249875df02331bdd2e8f81eaa64ede792e9b36a09fdab051319d548c5efbdcad9a552808025caf9d17368a9e9f19d1fc27dbbd4b720647c6bb556af3f1b60d8469096a2416d4855b563d3ec091546da76560f1bcef9e8df90441dae4e26a79def528305ede3726a8b65a6aa7533ba29759efd32adeeaa4f2a02")

#### Comment 3 by `LazyPie12` at `2026-05-22T07:10:58Z`

The ETicket is valid for 30 minutes. After generating a new ETicket, you must enter the game within 30 minutes. Additionally, the DLC for Resident Evil Requiem also requires an account with a valid DLC license to generate an ETicket.

#### Comment 4 by `ArtyomCodes` at `2026-05-22T07:53:56Z`

I'm trying it with the new eTicket, but I keep getting a Denuvo error. How can I fix it? Can you help me?

#### Comment 5 by `LazyPie12` at `2026-05-22T08:01:07Z`

You can try disabling DLC ​​first.

#### Comment 6 by `ArtyomCodes` at `2026-05-22T08:15:05Z`

I already got it from the account that has the DLC, but I'm getting error code 54.

#### Comment 7 by `ArtyomCodes` at `2026-05-22T08:29:26Z`

I fixed the error code, but now it's crashing

#### Comment 8 by `LazyPie12` at `2026-05-22T08:33:25Z`

Error code 54 indicates that there is a problem with your Appticket. Both the Appticket and Eticket need to be generated using the same account. As for the program crash, it depends on the specific issue. Please at least ensure that the game directory is clean, without any third-party patches or plugins.

#### Comment 9 by `ArtyomCodes` at `2026-05-22T09:08:29Z`

Now it's giving error 88500005

#### Comment 10 by `LazyPie12` at `2026-05-22T09:11:04Z`

This indicates that the Eticket is invalid, and you need a new one.

#### Comment 11 by `ArtyomCodes` at `2026-05-22T09:49:18Z`

No, I couldn't get it to work. It keeps cycling between crash, error 54, and error 88."

#### Comment 12 by `ArtyomCodes` at `2026-05-22T12:38:00Z`

I would appreciate it if you could help me, bro.

#### Comment 13 by `oraphiio` at `2026-05-22T15:59:12Z`

can you give some info on how does this ticket thing works? so you can do your own denuvo games without needing someone else account who own it?


#### Comment 14 by `OpenSteam001` at `2026-05-25T09:30:12Z`

This appears to be a usage/configuration issue rather than a bug in OpenSteamTool.

Please check the README and existing documentation first. If you believe there is still a bug, please open a new issue with a minimal reproduction, exact configuration, logs, and expected vs actual behavior.

Closing for now.


---

## Issue #45: [BUG]

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `ShayneVi`
- **Created:** `2026-05-22T20:29:10Z` | **Updated:** `2026-05-25T16:34:30Z` | **Closed:** `2026-05-25T16:34:30Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/45

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1778281814

### Windows version

_No response_

### Describe the bug

I tested the new hot reload for removed lua. as of now it worked on the first time I had a lua of a game, but it is very slow to do so. I read in the branching that it was instantly if only removing one lua, but it took about 20 seconds before the game dissapeared from steam.

Then there is the problem of when you re-add the same lua again, and remove it. This time, it never gets removed from steam. I waited 5 minutes after adding back the same lua, for 3 different games, which dissapeared the first time, and they never been removed the second time. 

### Steps to reproduce

1. Add a game/lua exemple Upstairs (4352920)
2. Delete lua from folder, have to wait 20 seconds for it to be removed on steam.
3. Re-add same lua (Upstairs again 4352920)
4. delete lua from folder, wait and wait, game is never removed from steam.

### Expected behavior

Game should be removed as said in the commit of janitorialMess

### Actual behavior

Game stays in steam until restarted.

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (2)

#### Comment 1 by `OpenSteam001` at `2026-05-25T09:23:30Z`

please try v1.4.5

#### Comment 2 by `ShayneVi` at `2026-05-25T16:13:15Z`

Works Perfectly!

---

## Issue #46: [BUG] Steam is not showing achievements

- **State:** `open`
- **Labels:** bug
- **Author:** `Bobek3223`
- **Created:** `2026-05-22T22:49:56Z` | **Updated:** `2026-05-23T17:16:17Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/46

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

Latest available

### Windows version

_No response_

### Describe the bug

In Forza Horizon 6, Steam achievements are not unlocking even though I have already completed the required in game tasks. It seems like Steam is not syncing or tracking the achievement progress properly, even though I am connected to my account and online services are working through online fix.


### Comments (4)

#### Comment 1 by `darkesth2o` at `2026-05-23T03:10:54Z`

Im confirming the same issue. In Lego Batman Legacy of the Dark Knight no achievements unlocked. 

#### Comment 2 by `darkesth2o` at `2026-05-23T05:23:30Z`

The fix for Batman is to use the original steam_api64 not the emu. Achievements work. 

#### Comment 3 by `Bobek3223` at `2026-05-23T08:50:59Z`

@darkesth2o  from where did you get the original steam_api64?

#### Comment 4 by `darkesth2o` at `2026-05-23T17:16:17Z`

someone reposted it. 
I have noticed there are several games achievements still dont show even with no emu such as Star Trucker. 

---

## Issue #47: [BUG] unsupported steam version

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `anyuexue77`
- **Created:** `2026-05-23T00:55:35Z` | **Updated:** `2026-05-26T07:13:00Z` | **Closed:** `2026-05-26T07:13:00Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/47

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1779486452

### Windows version

windows10 22H2 19045.6332

### Describe the bug

<img width="610" height="351" alt="Image" src="https://github.com/user-attachments/assets/a62f2318-8fb8-48c1-81eb-d1e650998753" />

### Steps to reproduce

1.put dll in steam root dir
2.open steam

### Expected behavior

openstamtool working

### Actual behavior

opensteamtool not working

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (9)

#### Comment 1 by `TemplarsCreed` at `2026-05-23T01:15:44Z`

same to me

#### Comment 2 by `OpenSteam001` at `2026-05-23T01:40:29Z`

I'll optimize the strategy in the next update.

#### Comment 3 by `sforzacl` at `2026-05-23T02:27:53Z`

Hi! if this help , i added with the help of claude, (i cloned this project)... a very simple update flow for Steam changes:

A GitHub Action checks Steam builds regularly (Steam Monitor).
If Steam updates, it creates a PR with new signatures automatically.
We review and merge that PR.
After merge, another workflow builds fresh DLL artifacts.
We download those DLLs and replace the local ones.
If a user has a different Steam build, we can run the monitor with that exact build ID to generate matching signatures.
So the process is: detect update -> auto PR -> merge -> auto build -> download new DLLs.
It makes updates much faster and easier when Steam changes.

#### Comment 4 by `OpenSteam001` at `2026-05-23T02:40:25Z`

> Hi! if this help , i added with the help of claude, (i cloned this project)... a very simple update flow for Steam changes:
> 
> A GitHub Action checks Steam builds regularly (Steam Monitor). If Steam updates, it creates a PR with new signatures automatically. We review and merge that PR. After merge, another workflow builds fresh DLL artifacts. We download those DLLs and replace the local ones. If a user has a different Steam build, we can run the monitor with that exact build ID to generate matching signatures. So the process is: detect update -> auto PR -> merge -> auto build -> download new DLLs. It makes updates much faster and easier when Steam changes.

Thanks for sharing this — really interesting approach, would love to see how the signature generation step works in practice.

One thing worth noting on our end: using the Steam build ID as the unique key turns out to be a mistake. The build ID is just a Unix timestamp from the bootstrapper — it can change even when the actual DLL files haven't been updated yet.

Using a hash (e.g. SHA256) of `steamclient64.dll` and `steamui.dll` directly seems more reliable?

#### Comment 5 by `sforzacl` at `2026-05-23T02:46:31Z`

Good point, I think hash first is the right fix.

Practical approach I’d suggest:

Compute SHA256 of steamclient64.dll and steamui.dll after download.
Use steamclient_hash + steamui_hash as the primary signature key.
Keep Steam build ID only as metadata (display/debug), not for matching.
Before generating new signatures, check if that hash pair already exists in your signature index; if yes, reuse and skip regeneration.
Trigger PR/build only when the hash pair is new.
Quick validation: run the monitor across a few updates where build ID changes; if hashes are unchanged, it should produce no new signature PRs. If hashes change, it should generate exactly one new signature set.

#### Comment 6 by `123qwer123` at `2026-05-23T03:41:08Z`

我也是这样


#### Comment 7 by `broskibro567` at `2026-05-23T07:13:24Z`

hi did the issue get fixed or what is the fix please help a guy out here


#### Comment 8 by `Temlpe` at `2026-05-23T08:52:48Z`

> hi did the issue get fixed or what is the fix please help a guy out here

Using version 1.4.2 can temporarily solve the problem

#### Comment 9 by `OpenSteam001` at `2026-05-25T09:27:47Z`

please try v.1.4.5

---

## Issue #48: [BUG] Version 1.4.4 cannot be used on the latest Steam version, but version 1.4.2 works normally. Please urgently fix this issue.

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `Temlpe`
- **Created:** `2026-05-23T05:13:17Z` | **Updated:** `2026-05-28T13:02:30Z` | **Closed:** `2026-05-28T13:02:30Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/48

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1779486452

### Windows version

_No response_

### Describe the bug

Version 1.4.4 cannot be used on the latest Steam version, but version 1.4.2 works normally. Please urgently fix this issue.

### Steps to reproduce

1. Placing the 1.4.4 version DLL into the Steam directory causes a version warning to appear upon launching Steam, preventing the game from being unlocked.  
2. Placing the 1.4.2 version DLL into the Steam directory allows the game to be unlocked normally when Steam is launched.


### Additional context

_No response_

### Comments (18)

#### Comment 1 by `wudile556` at `2026-05-23T07:25:01Z`

support

#### Comment 2 by `vipcrack` at `2026-05-23T09:33:17Z`

Pre7 also unsupport new steam version.

but 1.4.2 can support new steam version.

#### Comment 3 by `StrikerFX` at `2026-05-23T11:31:21Z`

I just updated Steam, and version 1.4.4 really stopped working! I'll try version 1.4.2 as recommended.

#### Comment 4 by `shike0128-tech` at `2026-05-23T11:43:15Z`

I've verified it. **Version 1.44** fails Steam version check. Replacing with three DLL files **from 1.42** passes validation and allows normal gameplay.

#### Comment 5 by `StrikerFX` at `2026-05-23T12:27:58Z`

> I've verified it. **Version 1.44** fails Steam version check. Replacing with three DLL files **from 1.42** passes validation and allows normal gameplay.

The problem with this version is that the controls stopped working. My 8bitdo SN30 Pro+ stopped being recognized by Steam. In games like Pragmata, having controls is essential, using the keyboard is very uncomfortable.

#### Comment 6 by `H-Chris233` at `2026-05-24T00:56:32Z`

I found the issue too

#### Comment 7 by `podemechamardeeli` at `2026-05-24T14:27:35Z`

I am having the same error

<img width="406" height="254" alt="Image" src="https://github.com/user-attachments/assets/ed243a90-c5a3-43c8-93a7-3c1cf9494c52" />

#### Comment 8 by `OpenSteam001` at `2026-05-25T09:23:12Z`

please try v1.4.5

#### Comment 9 by `Temlpe` at `2026-05-26T03:37:20Z`

> please try v1.4.5

Solved

#### Comment 10 by `vipcrack` at `2026-05-26T03:38:40Z`

new 1.45 also  unsupport.

#### Comment 11 by `H-Chris233` at `2026-05-26T05:24:40Z`

> new 1.45 also  unsupport.

May you can try debug version.

#### Comment 12 by `vipcrack` at `2026-05-26T13:13:07Z`

> > new 1.45 also  unsupport.
> 
> May you can try debug version.

on my computer 1.45 release and debug all unsupport.

#### Comment 13 by `Temlpe` at `2026-05-27T03:04:35Z`

@OpenSteam001 
I have a computer that still has this problem when using version 1.4.5, but this computer can normally use version 1.4.2, so it is obvious that 1.4.5 still has bugs.
I have already uploaded the relevant logs to opensteamtool.zip.

<img width="552" height="330" alt="Image" src="https://github.com/user-attachments/assets/5e692aaa-6d64-44d8-953b-36c1c75a9f44" />

[opensteamtool.zip](https://github.com/user-attachments/files/28292360/opensteamtool.zip)

#### Comment 14 by `vipcrack` at `2026-05-28T00:26:25Z`

pr58 in actions already surpport new steam version.

#### Comment 15 by `OpenSteam001` at `2026-05-28T11:25:24Z`

@Temlpe please try v.1.46

#### Comment 16 by `Temlpe` at `2026-05-28T11:55:04Z`

> [@Temlpe](https://github.com/Temlpe) please try v.1.46

<img width="1054" height="779" alt="Image" src="https://github.com/user-attachments/assets/3cce9914-650b-48f7-bf2b-e82dfbb4f340" />

@OpenSteam001 

Error still occurred in version 1.46, but this error does not affect the game unlocking. The log file is located in the "opensteamtool.zip" file.

[opensteamtool.zip](https://github.com/user-attachments/files/28346119/opensteamtool.zip)

#### Comment 17 by `OpenSteam001` at `2026-05-28T12:11:52Z`

@Temlpe 
Thanks for the logs.

From the log files, I noticed that you are using a custom mirror source:

`https://22.guyunsq.com`

I could not find or verify this mirror source, so I recommend using the default source instead. The default fallback source is jsDelivr CDN, which is supported by OpenSteamTool.

The jsDelivr CDN cache is updated automatically when pattern changes are pushed, so it should stay in sync with the latest supported Steam versions. Other custom mirror sources are not maintained by me, and I do not provide any mechanism to update or refresh their cached pattern files. Because of that, they may return outdated or invalid files.

Please remove the custom mirror configuration and try again with the default source.

If you cannot access jsDelivr CDN directly, please let me know. In that case, I can check whether an additional supported fallback source is needed.


#### Comment 18 by `Temlpe` at `2026-05-28T12:21:00Z`

@OpenSteam001 
This is the self-created synchronization mirror source I set up. After checking, it turned out that SteamUI updated the new rules 30 minutes ago. The synchronization mechanism of my mirror source had a problem, causing it not to synchronize in time. Thank you for the reminder. The issue has been resolved.

---

## Issue #49: [BUG] It doesn't work at all in Cross Over

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `LanYunDev`
- **Created:** `2026-05-23T13:06:44Z` | **Updated:** `2026-05-25T09:27:25Z` | **Closed:** `2026-05-25T09:27:25Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/49

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1779486452（In fact，All）

### Windows version

Windows 10 LTSC

### Describe the bug

Use the Debug version in Cross Over, set the level to debug, there is no log, and starting steam has no effect either.
But it works correctly in the virtual machine (Parallels Desktop), and I suspect it might be because Cross Over lacks some necessary environment dependencies.
Note: One year ago, I was able to start steam correctly using steamtools via Cross Over

The following content is in Chinese (to avoid ambiguity)
在 Cross Over中使用Debug版本，将level设置为debug，没有任何日志，启动steam也没有任何效果。
但是在虚拟机(Parallels Desktop)中可以正确工作，我怀疑可能是因为Cross Over缺少了某些必要的环境依赖。
备注：在1年前，我通过Cross Over使用steamtools可以正确工作启动steam

### Steps to reproduce

skip

### Expected behavior

skip

### Actual behavior

skip

### Log files

Not generated

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `OpenSteam001` at `2026-05-25T09:27:23Z`

Thanks for the report.

CrossOver/Wine environments are not currently supported, and there are no plans to add support for virtualized or compatibility-layer platforms at this time.

OpenSteamTool is only expected to work in a native Windows environment. Behavior under CrossOver, Wine, or similar environments may differ from Windows and is outside the current support scope.


---

## Issue #50: [BUG] Regarding the game download issue!

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `caijipro`
- **Created:** `2026-05-23T13:22:01Z` | **Updated:** `2026-05-23T13:22:48Z` | **Closed:** `2026-05-23T13:22:48Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/50

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1779486452

### Windows version

Windows11 25H2

### Describe the bug

After reinstalling Steam, the default download location remained set to the Steam installation directory. So I added a new download path to my large-capacity H drive. As a result, many fake library entries appeared in my game library (since previously downloaded games that were falsely added had already been saved on the hard drive, and Steam could detect them). However, all of these showed as purchased status, which is normal since there was no LUA file involved. I then imported a LUA file, and the buttons changed from "Purchase" to "Update." When I clicked it, I received the message "Content remains encrypted," even after clearing the download cache or reinstalling Steam. I'm using the OpenSteamTools core and haven't used any other library tools. I've also confirmed that only this one core exists in my Steam directory, with no extra or unauthorized files present in the root folder. (I've double-checked that my LUA file content is correct!)

### Steps to reproduce

-

### Expected behavior

-

### Actual behavior

-

### Log files

_No response_

### Lua configuration (if relevant)

```lua
addappid(1066130)
addappid(1066132)
--setManifestid(1066132,"2808553445115395261")
```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `caijipro` at `2026-05-23T13:22:45Z`

<img width="286" height="121" alt="Image" src="https://github.com/user-attachments/assets/81ae57a4-8cee-40bb-aff6-330ca53c2a7f" />

---

## Issue #52: [BUG] onlinefix empty lobbies , invite crashes the game { release a debug version to get data }

- **State:** `open`
- **Labels:** bug
- **Author:** `oraphiio`
- **Created:** `2026-05-24T13:56:31Z` | **Updated:** `2026-05-24T16:39:49Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/52

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

new latest

### Windows version

25h2

### Describe the bug

online fix does not work, or simply crashes the game and in some it works,
if this is based off unsteam, then maybe its missing steam interfaces and steamid mismatch i guess

### Steps to reproduce

yeah the same steps to install

### Expected behavior

other stuff works fine, removing them is a hassle without gui

### Actual behavior

super battle golf is one example, it just not shows the lobbies, can you compare the bboth dll from online fix and this and compare what they do to make the lobbies show up, or is this a steamworks issue that this dll cant achieve at this moment

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (0)

_No comments._

---

## Issue #53: [SOURCE] Gui is not in the source code at all

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `darkesth2o`
- **Created:** `2026-05-24T18:45:47Z` | **Updated:** `2026-05-24T18:46:39Z` | **Closed:** `2026-05-24T18:46:39Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/53

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

all

### Windows version

_No response_

### Describe the bug

This gui exe you posted is not in the source at all. Where did this come from?

### Steps to reproduce

all

### Expected behavior

exe should have source provided. 

### Actual behavior

strange exe

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (0)

_No comments._

---

## Issue #56: [BUG] Missing Signatures

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `HazukiAlice`
- **Created:** `2026-05-25T11:29:19Z` | **Updated:** `2026-05-28T12:36:58Z` | **Closed:** `2026-05-28T12:36:58Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/56

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1779486452

### Windows version

Windiws 11 25H2 (26200.8457)

### Describe the bug

Steam auto updated and I can't open the Steam client with OpenSteamTool 1.4.2. When I try version 1.4.5 it still doesn't work and send a massage box to me. 

<img width="420" height="332" alt="Image" src="https://github.com/user-attachments/assets/307947d4-53ed-4eb2-9b6f-11eb869f42c9" />

Emm... This massage box doesn't appear again when I disable my Steamtools, but OpenSteamTool still doesn't work at all.

### Steps to reproduce

1. Install Steam correctly and put OpenSteamTool 1.4.5 in the Steam folder.
2. Put lua files for games to be tested in Steam/config/lua. Forza Horizon 6 which can be unlocked successfully with last version of Steam and OpenSteamTool 1.4.2 for example.
3. Launch Steam. 

### Expected behavior

The game can be unlocked and played.

### Actual behavior

The game isn't unlocked.

### Log files

_No response_

### Lua configuration (if relevant)

```lua
-- htz11
addappid(2483190, 1, "bca2f0f9973d929c2c6bae884058b8bf7934e9ecc8ff34d584450dfbb3215040")
addappid(2483191, 1, "f2a09f0a31b4df681ec0d2d572f368dfa4cd6c37ae67ebdfd591cfbe1334fcd9")
addappid(4439240)
addappid(4439250)
addappid(4439260)
addappid(4439270)
addappid(4439280)
addappid(4439290)
addappid(4439300)
addappid(4439750)
addappid(4439790)
addappid(4439800)
addappid(4440380)
addappid(4444140)
addappid(4444150)
addappid(4520350)
addappid(4562050)
addtoken(4520350,"7048682700970800609")
addtoken(4439260,"5416694940851378001")
addtoken(4439290,"7027096395897994901")
addtoken(4440380,"13331842867689162222")
addtoken(4439250,"6382430189070780048")
addtoken(4439280,"4638210807385755524")
addtoken(4439790,"17274680636771417474")
addtoken(4439240,"10618922691696453695")
addtoken(4439270,"10281334471861719873")
addtoken(2483190,"2264898939686399139")
setAppticket(2483190, "6e000000040000000c2c7a2c01001001f6e325002a9d1c68a14ab28c000000006e9a066aee49226a0100555416000a00c8bc43000000d2bc43000000dcbc43000000e6bc43000000f0bc43000000fabc4300000004bd43000000eebe430000003cc1430000009ef944000000000051a28b2603c94d49960d3e5c9ebb6bb1b4a910d7664caea35014b81774e3e98f6daa03bb473cb18a2a48c302098ce28e992b98d604f0a30f19065a1ee36dba6035e95d723e89f0787641e503c1b36ab762856658a4c81f44ddcbd88be4cbf9e832f43686f3739c258121653406c90c1f5efba203ce524ffc64e327e9a80bbce1")
setAppticket(4439300, "32000000040000000c2c7a2c0100100104bd43002a9d1c68a14ab28c000000006e9a066aee49226a010055541600000000009edb8493cff69cfee3dffc68c559ec466a70c9154d097df98abb26a66a3d880cf9dfef0916c1850df8eb908905ff32973d0be3edb7ff579201215f2ef038eb78a7a4da68f3f834dd5672341492a97888c83343351a1d07194531e3399e1de18b82506f2d72919d118d0a8598831272f27fdea88c50d6682f581354e441f4cb89")
setAppticket(4439270, "32000000040000000c2c7a2c01001001e6bc43002a9d1c68a14ab28c000000006e9a066aee49226a01005554160000000000757e7fbd94876d4c24b2dd3e923c4d64b2fcf9483cfe428ab37af0242012f993d76c4270acd73a39f572fcb8ffd9982b184ef8ca527f741229192bfc91a707b4eaa7ddd6d6caaf0084cbceb250a7e18d00eebd1d53a9d668c4506264712f568904a2f9530a463642a69fdac3f731e47ef1f23ea4879cf8c93f2109502e1b47d3")
setAppticket(4439240, "32000000040000000c2c7a2c01001001c8bc43002a9d1c68a14ab28c000000006f9a066aef49226a01005554160000000000c194f3625f81da738293d39a62a4277d63aff57543406e1d7f70c7ac0250b8e0cb0912d06d9f4043819a0f10dacffb5fb253dfd1c5dbc385741b53ae813def739550d2d34c216ac5ba3d3a9864623fc3b83079b6bfd949b7e121dde47756e203a5c507317ae6b0502813c2a41b5ddd7634fadf9b21e98058128db47a53b96058")
setAppticket(4439790, "32000000040000000c2c7a2c01001001eebe43002a9d1c68a14ab28c000000006f9a066aef49226a01005554160000000000a9d903a5ab850e5a93e2316b2d19e93986e8b809095151fec81581139d4a88ef2cf37ba7a2d2c92e76927260f33bdf4950f4a972b0b827293ab5cfc0490377cf8cd5d02cd87494f728d0c43512bdf3ee84a83818ec16e2d8c2dc08b0de76eb9f2fcd15fa9ae6e4b71c8d2758f15ff85134a9a0eba87b19b5670d4447e141a55a")
setAppticket(4439280, "32000000040000000c2c7a2c01001001f0bc43002a9d1c68a14ab28c000000006f9a066aef49226a01005554160000000000875fcd5d45a4db59db3eb5c42246d4f8d95f3b061615c566dcb0d2e0678b78e0f5304143929d17f62b015391cddec60b2fdd72b5d12bce8d2a30257e232d3fb5cea627fcbe11bd2b570e69117f2c9fa146d1a23d72f3361b9f8901a9346bea2529dd030f70980afaf957d82c32078ca430bf0403af2774085d9803fb90c83fcd")
setAppticket(4439250, "32000000040000000c2c7a2c01001001d2bc43002a9d1c68a14ab28c00000000709a066af049226a01005554160000000000647386ea9a560ebc0e9a37845e3b81f39ccf5e32191ddbcdb0c40009ae89870cb46ae0532276c052fe77a8a794d5c33f46205d70d16c6ee8fc02c5d0e69e2e15523e3f4ba360eaf0a13e04ceb5fdbf47b936033f61f09b175f7fdcffc59c78f311e938b972b1e8efe7ad6bf32ee8065f1bf8d14561f3a566bde7585ac4c7edc6")
setAppticket(4440380, "32000000040000000c2c7a2c010010013cc143002a9d1c68a14ab28c00000000709a066af049226a0100555416000000000053c536da86b5cef290adb34bddf04b9b6eb7be67124a17f9328bd8c11b6e0e457f7fc4a9a65ec5bd4cdf29fe2ebd4634446d84633430c93423271156b8b7a6061605a1d7f20d3aa91c2c133e44db86d8b62dc5be1b8668d34ed018d3d6884152ffd59a27a9d17190ed1eb48e6207298ce9ebd811b713acbb15d8e28e7ead2b0d")
setAppticket(4439290, "32000000040000000c2c7a2c01001001fabc43002a9d1c68a14ab28c00000000719a066af149226a010055541600000000007bd75ba7fe3470682ed0b3d865ee9df3e0302c80c89bd4cb6e740ee867e2e93ee58acb7b6c14f78e1c3a9287b864f9be71b4e3b5df2261ac3466596816788576c91b71233b38b7d93499f79a5008a64d7e5d14864965b1d491e0940b09d0938b862315447253011ea72f0297ba6dbc3476f9646bab9bff98bd097345e388fc0c")
setAppticket(4439260, "32000000040000000c2c7a2c01001001dcbc43002a9d1c68a14ab28c00000000719a066af149226a0100555416000000000066020b9c0e9016e6e9b77656bf8e5fdd0534c2086b9ee9cf60e652222fa26f309277d204fc38566a0c0265dd607726e4c70ddc2d895017dc86ad0d9f36e84eb1d2038c159779f91194fcec2e22b7e1dc70deb734031260d920eb158e4c1ceadea5f4070b52ac07e5361dae4d1762d258591a5c34c12ba8779720c08a62e3cf82")
setAppticket(4520350, "32000000040000000c2c7a2c010010019ef944002a9d1c68a14ab28c00000000719a066af149226a010055541600000000002654194a072925daa1742d9de50431d1e73ea113f38957e1f5063e8639ddeeb3de0736b0a1685a36b5ea61db88e78167de5da8e0355d5d8accf6a5a30c1a3615fb4b81213afdd697818ca96eb026930b0a38a0caff9435064b8b6e91743710cd7edc552c0d2e4d24d0eb35dca5b89723179c609ba58af42e324cb371163fcf4a")
```

### Additional context

_No response_

### Comments (5)

#### Comment 1 by `OpenSteam001` at `2026-05-25T13:22:58Z`

Please try the debug build first:

https://github.com/OpenSteam001/OpenSteamTool/releases/download/v1.4.5/OpenSteamTool-v1.4.5-Debug.zip

Download and extract the zip file, then copy/replace the following files into your Steam root directory:

- `dwmapi.dll`
- `xinput1_4.dll`
- `OpenSteamTool.dll`

After that, launch Steam again.

If the unlock still does not work, please zip the `opensteamtool` folder generated under your Steam root directory and upload it here, so I can check the debug logs.

#### Comment 2 by `skkkkkl` at `2026-05-25T17:29:58Z`

debug build is work

#### Comment 3 by `HazukiAlice` at `2026-05-26T07:12:52Z`

Debug version doesn't work at all and I will upload the logs. By the way, when I try using version 1.4.2 and Steamtools at the same time the game can be unlocked like before.

[opensteamtool.zip](https://github.com/user-attachments/files/28252097/opensteamtool.zip)

#### Comment 4 by `OpenSteam001` at `2026-05-28T11:24:53Z`

please try v1.4.6

#### Comment 5 by `HazukiAlice` at `2026-05-28T12:24:30Z`

v1.4.6 is working! Thanks a lot! When I explored the Steamtools blog I noticed that the core.dll file of these two tools was same and I overwrited this file repeatedly in last few days. Maybe there were something wrong in my usage. I am sorry for my ignorance.

---

## Issue #62: [BUG] where is the auto update for games?

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `tons176`
- **Created:** `2026-05-26T09:47:24Z` | **Updated:** `2026-05-30T05:51:00Z` | **Closed:** `2026-05-30T05:51:00Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/62

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1779486452

### Windows version

_No response_

### Describe the bug

I really need the auto updating version because game will only updatte if you add it again the lua


### Steps to reproduce

no auto update

### Expected behavior

wdadaw

### Actual behavior

dwadawdaw

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `OpenSteam001` at `2026-05-28T11:27:54Z`

I can’t understand what this issue is about from the current description.

“no auto update”, “wdadaw”, and “dwadawdaw” are not enough to reproduce anything

---

## Issue #63: [BUG] Regarding the inability to pull the steam version hash file

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `94kkandkk`
- **Created:** `2026-05-28T09:04:16Z` | **Updated:** `2026-05-28T13:56:48Z` | **Closed:** `2026-05-28T13:56:48Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/63

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1779918128

### Windows version

_No response_

### Describe the bug

The situation is like this: when I don't enable the vpn on my network, I can't connect to github. So when I open steam at this time, the game is not unlocked. Even though I have successfully unlocked steam once with the vpn on, the next time I don't enable the vpn, I still can't connect, which leads to the inability to unlock the game. May I ask if this hash file removed from the dll needs to be reconnected to github for download every time?

### Steps to reproduce

I have normally placed the dll in the steam directory, set up the lua folder, and placed the lua files. I have confirmed that there are no issues with these because I judged by whether the vpn was enabled or not

### Expected behavior

The game was originally supposed to be unlocked normally

### Actual behavior

The game won't unlock. The initial determination is that it's impossible to connect to GitHub to obtain the hash file

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (2)

#### Comment 1 by `OpenSteam001` at `2026-05-28T11:36:13Z`

Thanks for the detailed report.

Please try the latest version, v1.4.6, first.

According to the current Steam version compatibility strategy, when no custom configuration is provided, OpenSteamTool should use the following lookup order on every launch:

1. GitHub raw
   `https://raw.githubusercontent.com/OpenSteam001/steam-monitor/pattern/...`

2. jsDelivr CDN
   This is used automatically as a fallback when GitHub raw is unreachable, such as connection refused, timeout, or 5xx errors. No extra configuration is required.

3. Local cache
   `<Steam>\opensteamtool\pattern\<subdir>\<sha256>.toml`

After a successful remote fetch, the pattern file should be saved to the local cache. Therefore, even if GitHub cannot be reached later without VPN, OpenSteamTool should still be able to use the cached pattern file when the remote sources are unreachable.

So in theory, after you have successfully unlocked once with VPN enabled, launching Steam again without VPN should fall back to the local cached pattern file instead of requiring GitHub every time.

Please test again with v1.4.6. If it still fails to unlock without VPN, please use the Debug version and upload the debug logs from the `opensteamtool` folder under your Steam root directory.

Please include logs from both cases if possible:

* VPN enabled, unlock works
* VPN disabled, unlock fails

This will help confirm whether the fallback to jsDelivr or the local cache is not working correctly.


#### Comment 2 by `94kkandkk` at `2026-05-28T13:11:46Z`

In 1.4.6, I successfully solved it. He created the ost folder and was able to parse hashes without a vpn

---

## Issue #67: [BUG] Missing Signatures

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `nodecspro`
- **Created:** `2026-05-28T11:39:41Z` | **Updated:** `2026-05-30T05:42:23Z` | **Closed:** `2026-05-30T05:42:23Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/67

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

last

### Windows version

11

### Describe the bug

<img width="409" height="250" alt="Image" src="https://github.com/user-attachments/assets/75976f1d-e361-4e9b-a19c-3c590fb2dff4" />

### Steps to reproduce

open steam

### Expected behavior

-

### Actual behavior

-

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (4)

#### Comment 1 by `OpenSteam001` at `2026-05-28T11:53:59Z`

please upload `opensteamtool` folder

#### Comment 2 by `nodecspro` at `2026-05-28T12:33:20Z`

[opensteamtool.zip](https://github.com/user-attachments/files/28347213/opensteamtool.zip)

#### Comment 3 by `xingshuntong` at `2026-05-28T14:08:01Z`

I delete the old opensteamtool folder and let the program automatically generate a new one, and it's fine

#### Comment 4 by `nodecspro` at `2026-05-28T14:17:11Z`

> I delete the old opensteamtool folder and let the program automatically generate a new one, and it's fine

as an option

---

## Issue #68: [BUG]  Unsupported Steam Version

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `jeroyslionipalmes`
- **Created:** `2026-05-28T14:44:41Z` | **Updated:** `2026-10-16T12:57:15Z` | **Closed:** `2026-05-30T05:49:05Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/68

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

  1779918128

### Windows version

windows10 22h2(19045.6466)

### Describe the bug

After I copied the latest build files of v1.4.6 Release to the Steam root directory, Steam pops up an error immediately upon launch, and the OpenSteam function also fails to work.

### Steps to reproduce

1. Place DLLs in Steam root directory
2. Launch Steam
3. 

<img width="483" height="524" alt="Image" src="https://github.com/user-attachments/assets/4b46d6c6-520f-4255-9093-de4473bfcac9" />

### Expected behavior

The "Unsupported Steam Version" pop-up no longer appears

### Actual behavior

Unsupported Steam Version

### Log files

[opensteamtool.zip](https://github.com/user-attachments/files/28351414/opensteamtool.zip)

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (8)

#### Comment 1 by `OpenSteam001` at `2026-05-28T15:39:16Z`

According to the log you provided, this looks like a WinHTTP network/proxy configuration issue rather than an unsupported Steam version issue.

The request to GitHub failed with:

```text
WinHttpSendRequest failed (error=12029)
```

Please open Command Prompt or PowerShell as Administrator and run:

```bat
netsh winhttp show proxy
```

This will show whether a WinHTTP proxy has been configured before. If there is an old or invalid proxy setting, it may cause OpenSteamTool to fail when downloading the pattern file.

You can reset the WinHTTP proxy by running:

```bat
netsh winhttp reset proxy
```

After that, restart Steam and try again.

If the problem still exists, please upload the latest debug logs from the `opensteamtool` folder under your Steam root directory.


#### Comment 2 by `KurokinoB1n` at `2026-05-29T03:38:39Z`

您好,我也是同样的问题,且用了您提供的方法之后依然显示此页面,请问该如何排查解决,另外想问一下日志在哪里下载,我也想提供我的日志但不知道在哪里下载,

#### Comment 3 by `KurokinoB1n` at `2026-05-29T03:41:14Z`

我在steam根目录下也找到了opensteamtool的文件夹里面只有pattern一个文件夹且包含的两个steamclient和steamui等子文件夹 都为空

#### Comment 4 by `KurokinoB1n` at `2026-05-29T04:05:04Z`

[opensteamtool.zip](https://github.com/user-attachments/files/28375943/opensteamtool.zip)
我换了debug版并重新运行尝试找到了我的日志文件如下

#### Comment 5 by `OpenSteam001` at `2026-05-29T04:16:52Z`

@KurokinoB1n 
From the logs, it looks like your Steam client version is too old. This version is not supported by the current pattern data, so OpenSteamTool may fail to work correctly.

Please update your Steam client to the latest version and try again.

#### Comment 6 by `a1805585151` at `2026-05-29T04:50:42Z`

我也遇到了同样的问题，且Steam客户端版本为昨天更新的最新版本（更新公告：https://store.steampowered.com/news/app/593110/view/704394876188361220）

<img width="483" height="540" alt="Image" src="https://github.com/user-attachments/assets/cdec0c99-4883-4b48-b264-1309d7a41232" />

#### Comment 7 by `OpenSteam001` at `2026-05-30T05:49:05Z`

@a1805585151 I’ll close this issue for now. If you still have any problems, please open a new issue with the details and logs.

#### Comment 8 by `Baka-Sky` at `2026-10-16T12:57:15Z`

我找到了解决方法!
前往https://github.com/BIAO-001/SteamToolbox 下载新的Res构建文件 打开之后 会自动弹出来更新内核提醒
然后

<img width="1280" height="860" alt="Image" src="https://github.com/user-attachments/assets/24c94950-6f40-4795-972f-b0916405fe77" />

就好了  好了个发个回复感谢下~

---

## Issue #69: [BUG] 1.4.6 Unlocking Issues

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `B-I-A-O`
- **Created:** `2026-05-28T15:52:35Z` | **Updated:** `2026-05-30T05:50:44Z` | **Closed:** `2026-05-30T05:50:44Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/69

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1779918128

### Windows version

22h2

### Describe the bug

1. Version 1.4.6 frequently fails to unlock; it works intermittently. Deleting the text file "D:\steam\opensteamtool\pattern\steamui\9b19c4dd10d5f1115fb0e62d7c9e79cabcd0b7e6caabe010b1d3912afac247c9.toml" will reduce the number of unlock failures, but it will prevent new games from being added to the library.

[0xD055D6C0]
name = "ShouldShowAppInLibrary"
rva = "0x5AA880"
sig = "40 53 48 83 EC 20 48 8B 01 48 8B D9 FF 10 3D D6 0C 09 00"

This field will reduce the number of unlock failures, but it will prevent new games from being added to the library. Second, the unlocking process is incomplete after adding the game to the library. For example, if there are three Lua files in the Lua folder, restarting Steam reveals that only one is unlocked.

Third, the game cannot be unlocked after adding it to the library. Normally, an unlock failure would display "No license," but now it displays "Game configuration file unavailable."

<img width="2093" height="1067" alt="Image" src="https://github.com/user-attachments/assets/fad63581-ad30-401c-9d70-a146af3fd23b" />

<img width="1580" height="1211" alt="Image" src="https://github.com/user-attachments/assets/ebf92e0e-f86b-43ff-b197-520466b00657" />

### Steps to reproduce

null

### Expected behavior

Fix the issue of being unable to unlock

### Actual behavior

null

### Log files

[opensteamtool.zip](https://github.com/user-attachments/files/28354805/opensteamtool.zip)
This is the log for point three.

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (8)

#### Comment 1 by `Temlpe` at `2026-05-28T16:08:34Z`

@OpenSteam001 This is a very serious bug and needs to be updated and solved as soon as possible.

I had the same problem as him.
Specific issues:
1. Place 4264260.lua in steam\config\lua
2. It is found that steam cannot hot load this lua
3. Restart steam to try to solve the problem, but still cannot load this lua
4. survey decryptionkey.log cannot find content related to 4264260
5. Restart steam for version 1.4.5 and find that this lua can be loaded normally, so this is a bug in the new version.
The specific log is in opensteamtool.zip below.
[opensteamtool.zip](https://github.com/user-attachments/files/28355535/opensteamtool.zip)

#### Comment 2 by `barryhamsy` at `2026-05-28T17:01:31Z`

I 3rd this, it prevent from unlocking new game, existing game have no issue..

#### Comment 3 by `OpenSteam001` at `2026-05-28T17:04:00Z`

@B-I-A-O 
The logs you uploaded look unusual. This may be caused by some environment conflict.

Please try the release build from PR #71 first:

https://github.com/OpenSteam001/OpenSteamTool/suites/71234272265/artifacts/7271924949

Replace the existing files in your Steam root directory with this build, then restart Steam and test again.

If the issue still occurs, please upload the new debug logs from the `opensteamtool` folder.


#### Comment 4 by `barryhamsy` at `2026-05-28T17:07:26Z`

> [@B-I-A-O](https://github.com/B-I-A-O) The logs you uploaded look unusual. This may be caused by some environment conflict.
> 
> Please try the release build from PR [#71](https://github.com/OpenSteam001/OpenSteamTool/pull/71) first:
> 
> https://github.com/OpenSteam001/OpenSteamTool/suites/71234272265/artifacts/7271924949
> 
> Replace the existing files in your Steam root directory with this build, then restart Steam and test again.
> 
> If the issue still occurs, please upload the new debug logs from the `opensteamtool` folder.

Tested this build, no issue, able to unlock new game.

#### Comment 5 by `OpenSteam001` at `2026-05-28T17:10:54Z`

> > [@B-I-A-O](https://github.com/B-I-A-O) The logs you uploaded look unusual. This may be caused by some environment conflict.
> > Please try the release build from PR [#71](https://github.com/OpenSteam001/OpenSteamTool/pull/71) first:
> > https://github.com/OpenSteam001/OpenSteamTool/suites/71234272265/artifacts/7271924949
> > Replace the existing files in your Steam root directory with this build, then restart Steam and test again.
> > If the issue still occurs, please upload the new debug logs from the `opensteamtool` folder.
> 
> Tested this build, no issue, able to unlock new game.

thanks

#### Comment 6 by `B-I-A-O` at `2026-05-28T17:16:23Z`

> [@B-I-A-O](https://github.com/B-I-A-O)您上传的日志看起来异常。这可能是由某些环境冲突引起的。
> 
> 请先尝试 PR [#71](https://github.com/OpenSteam001/OpenSteamTool/pull/71) 中的发布版本：
> 
> https://github.com/OpenSteam001/OpenSteamTool/suites/71234272265/artifacts/7271924949
> 
> 将此版本替换 Steam 根目录中的现有文件，然后重启 Steam 并再次测试。
> 
> 如果问题仍然存在，请从 `opensteamtool` 文件夹上传新的调试日志。

Great, everything is working fine so far, hot reload works fine, and unlocking works fine.


#### Comment 7 by `h0kd33` at `2026-05-28T21:05:44Z`

@OpenSteam001 
OpenSteamTool v1.4.6 fix
After adding 129 .lua files to the collection library (lua folder), deleting all 129 .lua files at once will cause a hot reload to freeze (the collection library will be stuck at 129 games, even though the actual lua folder has been cleared).
However, deleting only one .lua file from the collection library (lua folder) (maintaining 128 .lua files) and then deleting all 128 .lua files at once will not cause a hot reload to freeze (the games in the collection library will be cleared).

Also, if you add only one .lua file (570.lua) to the collection library (lua folder) and then delete 570.lua, the 570 game will still exist in the collection library (the actual lua folder has been cleared).

In the case of a clean install of Steam
OpenSteamTool v1.4.6 & OpenSteamTool v1.4.6 fix
If you put the .lua files into the lua folder before opening Steam, the collection library will not load the .lua files after opening Steam (OpenSteamTool v1.4.5 can load them normally). You need to add the .lua files to the lua folder after opening Steam for the collection library to display.

#### Comment 8 by `OpenSteam001` at `2026-05-30T05:50:36Z`

@h0kd33 
Thanks for the detailed report.

I tested it a few times and was able to reproduce this issue occasionally. Since this seems to be a separate hot-reload problem, please open a new issue with these reproduction steps so I can track it properly.

---

## Issue #70: [BUG] Version 1.4.6 still has issues that prevent it from running on some computers.

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `Temlpe`
- **Created:** `2026-05-28T15:54:49Z` | **Updated:** `2026-05-28T17:11:21Z` | **Closed:** `2026-05-28T17:11:21Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/70

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1779918128

### Windows version

_No response_

### Describe the bug

Just now my friend told me that his computer is unavailable. His computer is a Windows10 system, but he can use it sometimes and sometimes it cannot be used in previous versions, so the problem cannot be located. I tested many methods on his computer without any effect. opensteamtool.zip is the log below.

### Steps to reproduce

1. Place all DLL files in the Steam root directory.
2. Launch Steam
3. It was found that the unlocking did not take effect

### Expected behavior

无

### Actual behavior

无

### Log files

[opensteamtool.zip](https://github.com/user-attachments/files/28355053/opensteamtool.zip)

### Lua configuration (if relevant)

```lua
addappid(1145350)
addappid(1145352,0,"ff02298666a5470ddca19f89593983136f6d1727fc82957ca6b847133783b4e7")
addappid(1145354,0,"71f0364cb7bd2b7d7755605c7983bf2b73101a6e2e0ef6b7082d275a4650f7e5")
addappid(1145355,0,"67def0278f458945e71a75914c686e5bf4d3f90c8b4320795c3b78ad999afc56")
```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `OpenSteam001` at `2026-05-28T16:49:28Z`

@Temlpe try #71 release build https://github.com/OpenSteam001/OpenSteamTool/suites/71234272265/artifacts/7271924949

---

## Issue #72: [BUG] 1.4.6 completely broken

- **State:** `closed` (`completed`)
- **Labels:** bug, duplicate
- **Author:** `ShayneVi`
- **Created:** `2026-05-28T17:24:41Z` | **Updated:** `2026-05-28T17:33:36Z` | **Closed:** `2026-05-28T17:33:32Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/72

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1779918128

### Windows version

_No response_

### Describe the bug

1.4.6 is not even doing anything aside from letting us play games that were already unlocked before. 

I switched back to 1.4.5 and ot works on latest steam version, but the hot reload on removal completely closes steam now when we remove a lua file.

### Steps to reproduce

1. for 1.4.6 
2. Place all dlls in steam folder
3.  laubch steam and try do to anything like adding luas or removing
4. For 1.4.5
5. place all dlls in steam
6. remove a lua from folder and steam exits

### Expected behavior

For 1.4.6 its expected that wverything works normally, with hot reload of add and remove luas. 

Maybe add the steam.cfg file for people to download and not update their steam until opensteamtool is working properly.

### Actual behavior

That at least everything from 1.4.5 works in 1.4.6 on the latest steam. 

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `OpenSteam001` at `2026-05-28T17:33:32Z`

thanks for report,same issue as #69  ,please use the fix version

---

## Issue #73: [BUG] OpenSteamTool v1.4.6 Debug Newly added games do not appear in the library

- **State:** `closed` (`completed`)
- **Labels:** bug, duplicate
- **Author:** `h0kd33`
- **Created:** `2026-05-28T17:30:55Z` | **Updated:** `2026-05-28T17:33:08Z` | **Closed:** `2026-05-28T17:33:01Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/73

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

Steam v1779486452 & Steam v1779918128

### Windows version

Windows 11 25H2 (26200.8457)

### Describe the bug

Steam v1779486452 & OpenSteamTool v1.4.6 Debug: Newly added game does not appear in the library

Steam v1779918128 & OpenSteamTool v1.4.6 Debug: Newly added game does not appear in the library

### Steps to reproduce

Steam v1779486452 & OpenSteamTool v1.4.6 Debug: Newly added game does not appear in the library
1. Install Steam v1779486452
2. Place OpenSteamTool v1.4.6 Debug dwmapi.dll, OpenSteamTool.dll, and xinput1_4.dll into the Steam root directory
3. Place opensteamtool.toml into the Steam root directory and modify opensteamtool.toml to set [log] level = "debug"
4. Place 374320.lua into C:\Program Files (x86)\Steam\config\lua
5. After launching Steam, the newly added game (374320) does not appear in the library

Steam v1779486452 & OpenSteamTool v1.4.5 Debug: Newly added game appears in the library
1. Install Steam v1779486452
2. Place OpenSteamTool v1.4.5 Debug dwmapi.dll, OpenSteamTool.dll, and xinput1_4.dll into the Steam root directory
3. Place opensteamtool.toml into the Steam root directory and modify opensteamtool.toml to set [log] level = "debug"
4. Place 374320.lua into C:\Program Files (x86)\Steam\config\lua
5. After launching Steam, the newly added game (374320) appears in the library

Steam v1779918128 & OpenSteamTool v1.4.6 Debug: Newly added game does not appear in the library
1. Install Steam v1779918128
2. Place OpenSteamTool v1.4.6 Debug dwmapi.dll, OpenSteamTool.dll, and xinput1_4.dll into the Steam root directory
3. Place opensteamtool.toml into the Steam root directory and modify opensteamtool.toml to set [log] level = "debug"
4. Place 374320.lua into C:\Program Files (x86)\Steam\config\lua
5. After launching Steam, the newly added game (374320) does not appear in the library

Steam v1779918128 & OpenSteamTool v1.4.5 Debug: Newly added game appears in the library
1. Install Steam v1779918128
2. Place OpenSteamTool v1.4.5 Debug dwmapi.dll, OpenSteamTool.dll, and xinput1_4.dll into the Steam root directory
3. Place opensteamtool.toml into the Steam root directory and modify opensteamtool.toml to set [log] level = "debug"
4. Place 374320.lua into C:\Program Files (x86)\Steam\config\lua
5. After launching Steam, the newly added game (374320) appears in the library

### Expected behavior

Newly added game appears in the library

### Actual behavior

Newly added game does not appear in the library

### Log files

https://mega.nz/folder/DDhz0BIJ#DXI0EZhcJj-_bzvRuakN9A

### Lua configuration (if relevant)

```lua
In the log files
```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `OpenSteam001` at `2026-05-28T17:33:01Z`

thanks for report,same issue as #69 ,please use the fix version

---

## Issue #76: [FEATURE] Game saves protected by Denuvo and SteamStub are prone to being lost.

- **State:** `closed` (`completed`)
- **Labels:** enhancement
- **Author:** `B-I-A-O`
- **Created:** `2026-05-29T06:46:58Z` | **Updated:** `2026-06-13T20:29:44Z` | **Closed:** `2026-06-13T12:04:14Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/76

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

Hi bro, my friends often lose save data in Denuvo-encrypted games after re-authorizing them, and this happens in a few other games as well. Hopefully, the save issue mentioned in future plans can be fixed and adapted quickly.

Thanks again for providing such a perfect tool.

### Proposed solution

null

### Alternatives considered

null

### Additional context

null

### Comments (3)

#### Comment 1 by `OpenSteam001` at `2026-05-30T05:54:00Z`

Thanks for your support and feedback.

I’m currently spending most of my time on refactoring the project, so this save-data issue may take some time to investigate and fix properly. I’ll try to adapt and improve it after the refactor is more stable.

#### Comment 2 by `OpenSteam001` at `2026-06-12T01:56:09Z`

please try the build from #109

#### Comment 3 by `xv0t` at `2026-06-13T20:29:44Z`

Just a heads up:
If you previously unlocked a denuvo game using the extract_tickets app (lua with setAppTicket and setETicket), using the new OST version will render your saves as "corrupt" by the game and wipe them.
So just finish them before updating.

---

## Issue #77: [DOCS] Steam刚更新，OpenSteamTool还没适配新版本的DLL文件

- **State:** `closed` (`completed`)
- **Labels:** documentation
- **Author:** `Misjin047`
- **Created:** `2026-05-29T09:00:51Z` | **Updated:** `2026-05-31T08:31:10Z` | **Closed:** `2026-05-31T08:31:10Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/77

### Body

### Location

OpenSteamTool还没适配新版本的DLL文件

### Kind of issue

Missing information

### Description

缺少哈希值

<img width="1080" height="1920" alt="Image" src="https://github.com/user-attachments/assets/f7b5bf74-629f-4c92-943d-1c72480d0119" />

### Suggested change

Please fill this in promptly

### Comments (7)

#### Comment 1 by `OpenSteam001` at `2026-05-29T09:30:08Z`

Could you please provide a screenshot of your Steam client version?

#### Comment 2 by `hzjswl02` at `2026-05-29T10:16:03Z`

https://steamcommunity.com/app/593110/eventcomments/660485414036008250

#### Comment 3 by `hzjswl02` at `2026-05-29T10:17:39Z`

<img width="1500" height="1087" alt="Image" src="https://github.com/user-attachments/assets/9a2327f5-c0b6-4c9e-8cdf-bc6a4d28df16" />

#### Comment 4 by `Misjin047` at `2026-05-29T14:55:53Z`

> 请问您能否提供一下您的Steam客户端版本截图？

<img width="4032" height="3024" alt="Image" src="https://github.com/user-attachments/assets/5e49a22d-0fbc-4339-a6df-2378a65d6161" />

#### Comment 5 by `3circledesign` at `2026-05-29T18:06:26Z`

> > 请问您能否提供一下您的Steam客户端版本截图？
> 
> <img alt="Image" width="2000" height="1500" src="https://private-user-images.githubusercontent.com/288883517/600170839-5e49a22d-0fbc-4339-a6df-2378a65d6161.jpeg?jwt=eyJ0eXAiOiJKV1QiLCJhbGciOiJIUzI1NiJ9.eyJpc3MiOiJnaXRodWIuY29tIiwiYXVkIjoicmF3LmdpdGh1YnVzZXJjb250ZW50LmNvbSIsImtleSI6ImtleTUiLCJleHAiOjE3ODAwNzgyNTQsIm5iZiI6MTc4MDA3Nzk1NCwicGF0aCI6Ii8yODg4ODM1MTcvNjAwMTcwODM5LTVlNDlhMjJkLTBmYmMtNDMzOS1hNmRmLTIzNzhhNjVkNjE2MS5qcGVnP1gtQW16LUFsZ29yaXRobT1BV1M0LUhNQUMtU0hBMjU2JlgtQW16LUNyZWRlbnRpYWw9QUtJQVZDT0RZTFNBNTNQUUs0WkElMkYyMDI2MDUyOSUyRnVzLWVhc3QtMSUyRnMzJTJGYXdzNF9yZXF1ZXN0JlgtQW16LURhdGU9MjAyNjA1MjlUMTgwNTU0WiZYLUFtei1FeHBpcmVzPTMwMCZYLUFtei1TaWduYXR1cmU9ZDVhOTYxOGNlMzc0YzliZTQ5ZmIyYzVjZGUxYTQyMDAyMjczYzYzMWY2MzQyYWUyYzMzNWZkNWM3YTViOGNjYSZYLUFtei1TaWduZWRIZWFkZXJzPWhvc3QmcmVzcG9uc2UtY29udGVudC10eXBlPWltYWdlJTJGanBlZyJ9.T8JvpuAmG7asfP1LgtBYBpfVLOhspPKQkgdy21YaA3w">

this is old steam version, i suggest delete steam.cfg if its presence in the steam folder.

#### Comment 6 by `pjy612` at `2026-05-29T20:32:31Z`

> > 请问您能否提供一下您的Steam客户端版本截图？
> 
> <img alt="Image" width="2000" height="1500" src="https://private-user-images.githubusercontent.com/288883517/600170839-5e49a22d-0fbc-4339-a6df-2378a65d6161.jpeg?jwt=eyJ0eXAiOiJKV1QiLCJhbGciOiJIUzI1NiJ9.eyJpc3MiOiJnaXRodWIuY29tIiwiYXVkIjoicmF3LmdpdGh1YnVzZXJjb250ZW50LmNvbSIsImtleSI6ImtleTUiLCJleHAiOjE3ODAwODcwMDgsIm5iZiI6MTc4MDA4NjcwOCwicGF0aCI6Ii8yODg4ODM1MTcvNjAwMTcwODM5LTVlNDlhMjJkLTBmYmMtNDMzOS1hNmRmLTIzNzhhNjVkNjE2MS5qcGVnP1gtQW16LUFsZ29yaXRobT1BV1M0LUhNQUMtU0hBMjU2JlgtQW16LUNyZWRlbnRpYWw9QUtJQVZDT0RZTFNBNTNQUUs0WkElMkYyMDI2MDUyOSUyRnVzLWVhc3QtMSUyRnMzJTJGYXdzNF9yZXF1ZXN0JlgtQW16LURhdGU9MjAyNjA1MjlUMjAzMTQ4WiZYLUFtei1FeHBpcmVzPTMwMCZYLUFtei1TaWduYXR1cmU9ODQ2NzI4OGY4YjY0MjQ4MWUxY2VlYTZjMzBjYzljN2Q2YmI0NmQxMzE1M2MxY2Y0NGVkNmY2NWRkNjI0YmVmOCZYLUFtei1TaWduZWRIZWFkZXJzPWhvc3QmcmVzcG9uc2UtY29udGVudC10eXBlPWltYWdlJTJGanBlZyJ9.V45rnGDWFdNLg7B8v9LGF5dwqRp_goIsW9BSyCVV8pI">

似乎更新了一个寂寞。

#### Comment 7 by `OpenSteam001` at `2026-05-30T05:33:45Z`

@Misjin047 please update steam to the latest version

---

## Issue #78: [FEATURE]

- **State:** `closed` (`completed`)
- **Labels:** enhancement
- **Author:** `caijipro`
- **Created:** `2026-05-29T13:38:57Z` | **Updated:** `2026-05-30T05:42:02Z` | **Closed:** `2026-05-30T05:42:01Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/78

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

Added automatic appticket distribution feature, and games can still be downloaded normally even if the key is missing in the LUA file.

### Proposed solution

1066130.lua is a game database file. These two files are different: the first one can be downloaded normally because it contains a key (called Depot, I think—those long strings of characters inside parentheses), but the second image doesn't have this, so it cannot be downloaded. Steam prompts that it remains encrypted.

<img width="800" height="183" alt="Image" src="https://github.com/user-attachments/assets/5fa3e592-b564-472e-a957-b5e90b406935" />

<img width="619" height="157" alt="Image" src="https://github.com/user-attachments/assets/ac693211-1fa9-4b6c-bfc4-1b73674e8251" />

### Alternatives considered

_No response_

### Additional context

1066130.lua is a game database file. These two files are different: the first one can be downloaded normally because it contains a key (called Depot, I think—those long strings of characters inside parentheses), but the second image doesn't have this, so it cannot be downloaded. Steam prompts that it remains encrypted.

<img width="800" height="183" alt="Image" src="https://github.com/user-attachments/assets/5fa3e592-b564-472e-a957-b5e90b406935" />

<img width="619" height="157" alt="Image" src="https://github.com/user-attachments/assets/ac693211-1fa9-4b6c-bfc4-1b73674e8251" />

### Comments (1)

#### Comment 1 by `OpenSteam001` at `2026-05-30T05:42:01Z`

The ticket endpoint is already on my roadmap, but automatic decryption key distribution is not part of my plan.

---

## Issue #79: [BUG] Family sharing Not working even after hotfix

- **State:** `open`
- **Labels:** bug
- **Author:** `ShayneVi`
- **Created:** `2026-05-29T23:43:42Z` | **Updated:** `2026-06-03T05:40:56Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/79

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1779918128

### Windows version

_No response_

### Describe the bug

Steam family sharing is not bypassed anymore with 1.4.6 hot fix

### Steps to reproduce

1. place the dlls in steam.
2. share a account with a family or friend.
3. start the game and the others will have purchase.


### Expected behavior

Start the game, and other who share your account can start and play it too

### Actual behavior

Doesnt let anyone start the game if someone is already playing, showing purchase instead.

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (9)

#### Comment 1 by `OpenSteam001` at `2026-05-30T05:39:16Z`

Thanks for the report.

Please note that this bypass requires both sides to use OpenSteamTool. Based on your description, it sounds like your friend may not be using OpenSteamTool?



#### Comment 2 by `ShayneVi` at `2026-05-30T11:08:35Z`

They are. sorry to not have put it in the report. But me, my wofe and my friend all used, and I only could start the game, as it showed purchase right away on theirs when I started the game. 

Switched to steamtools to make sure and it worked, came back to opensteamtool and it was not working again. They were all on 1.4.6 hot fix.

#### Comment 3 by `OpenSteam001` at `2026-05-30T12:20:43Z`

Thanks for testing and confirming.

Could you please try the Debug build and set the log level to debug in opensteamtool.toml? After reproducing the issue, please compress and upload the opensteamtool folder from your Steam root directory.

That should give me enough logs to check why it shows the purchase prompt on their side.

#### Comment 4 by `ShayneVi` at `2026-05-30T14:54:07Z`

[opensteamtool.zip](https://github.com/user-attachments/files/28423488/opensteamtool.zip)

I installed debug version, added the log debug to toml like in exemple toml, started steam, launched the game, waited for the play button to turn to purchase on my wife's pc and then stopped the game, zipped and sent.


#### Comment 5 by `OpenSteam001` at `2026-05-30T14:55:05Z`

@ShayneVi thanks



#### Comment 6 by `ShayneVi` at `2026-05-30T15:10:38Z`

Youre welcome. Thanks to you for working hard on this.

#### Comment 7 by `OpenSteam001` at `2026-06-02T09:33:59Z`

@ShayneVi 
Sorry for only getting time to review your logs now.

From the logs, I found that the game causing this issue is **App ID 924970**, but there is no corresponding `addappid(924970)` entry in your Lua files.

Only games that have been registered with `addappid()` can bypass Steam Family restrictions under OpenSteamTool’s current design, so other members in your Steam Family may not be able to play this game after you launch it because App ID 924970 has not been registered with `addappid()`.

Could you please try adding `addappid(924970)` to any of your Lua files first? If it still fails after that, please let me know.

I may also consider fixing this ignore-handling behavior in a future update.


#### Comment 8 by `S3idSensei` at `2026-06-02T12:40:26Z`

I wonder if its possible to make it work like GreenLuma does (if the person that installed GL launched the game first, the other person still can enter the game without installing GL at all)

#### Comment 9 by `OpenSteam001` at `2026-06-03T05:40:56Z`

@S3idSensei 
I haven’t used or tested GreenLuma’s implementation myself, so I can’t say exactly how it works.

If it really allows other users to join without installing GL after the owner launches the game first, I wonder whether that has any side effects on online features or multiplayer behavior.


---

## Issue #81: [BUG]

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `a1805585151`
- **Created:** `2026-05-30T06:09:37Z` | **Updated:** `2026-05-30T08:24:05Z` | **Closed:** `2026-05-30T08:24:05Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/81

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1779918128

### Windows version

_No response_

### Describe the bug

<img width="483" height="524" alt="Image" src="https://github.com/user-attachments/assets/1ce41b93-22d2-497b-85f2-67c866fb1b7a" />

<img width="483" height="540" alt="Image" src="https://github.com/user-attachments/assets/2d8836e0-e319-4afe-9723-fe6bfa95dbd1" />

<img width="500" height="300" alt="Image" src="https://github.com/user-attachments/assets/bc5546fb-a479-4740-912d-623900193fdc" />
Steam最新版 提示DLL报错

### Steps to reproduce

无法获取 steamclient 的源

### Expected behavior

获取steamclient 的源

### Actual behavior

无法获取 steamclient 的源

### Log files

[opensteamtool.zip](https://github.com/user-attachments/files/28417150/opensteamtool.zip)

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `OpenSteam001` at `2026-05-30T06:22:30Z`

According to your log, the default connection sources are timing out.

Please try another network environment, proxy, or another reachable source/mirror.

---

## Issue #82: [BUG] lua失效

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `3304711297`
- **Created:** `2026-05-30T07:27:56Z` | **Updated:** `2026-05-31T00:59:05Z` | **Closed:** `2026-05-31T00:59:05Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/82

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1779918128

### Windows version

26200.7623

### Describe the bug

点击steam设置里的：清除下载缓存，steam自动重启后，(.lua文件)失效。需要之后手动重启steam才生效。

### Steps to reproduce

点击steam设置里的：清除下载缓存，steam自动重启后，(.lua文件)失效。需要之后手动重启steam才生效。

### Expected behavior

期待修复bug：点击清除下载缓存正常运作lua文件

### Actual behavior

期待修复bug：点击清除下载缓存正常运作lua文件

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (3)

#### Comment 1 by `OpenSteam001` at `2026-05-30T12:24:44Z`

Thanks for the report.

I was able to reproduce this issue,and I’ll look into it and try to fix this issue soon.

#### Comment 2 by `OpenSteam001` at `2026-05-30T15:08:49Z`

please try #84 
https://github.com/OpenSteam001/OpenSteamTool/suites/71533229445/artifacts/7309049982


#### Comment 3 by `3304711297` at `2026-05-30T16:59:59Z`

> please try [#84](https://github.com/OpenSteam001/OpenSteamTool/pull/84) https://github.com/OpenSteam001/OpenSteamTool/suites/71533229445/artifacts/7309049982

没问题了，这个pr解决了我提交的bug

---

## Issue #83: [BUG] OpenSteamTool v1.4.6 fix Debug: Lua loading issue on a fresh Steam installation

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `h0kd33`
- **Created:** `2026-05-30T08:36:48Z` | **Updated:** `2026-05-31T00:59:05Z` | **Closed:** `2026-05-31T00:59:05Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/83

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

Steam v1779918128

### Windows version

Windows 11 25H2 (26200.8457)

### Describe the bug

Under a fresh Steam installation (Steam v1779918128),
OpenSteamTool v1.4.6 fix Debug:

If a .lua file is placed in the lua folder before Steam is launched,
after launching Steam, the Library does not load the .lua file (OpenSteamTool v1.4.5 loads it correctly).

The .lua file only appears in the Library if a new .lua file is added to the lua folder after Steam has already been launched.

### Steps to reproduce

OpenSteamTool v1.4.6 fix Debug
1. Fresh installation of Steam v1779918128  
2. Place OpenSteamTool v1.4.6 fix Debug, dwmapi.dll, OpenSteamTool.dll, and xinput1_4.dll into the Steam root directory.  
3. Place opensteamtool.toml into the Steam root directory and modify opensteamtool.toml: [log] level = "debug"  
4. Place 374320.lua into C:\Program Files (x86)\Steam\config\lua  
5. After launching Steam, the newly added game (374320) will not appear in the Library. Steam must be restarted once for the newly added game (374320) to appear.  
6. While Steam is running (without restarting it once), delete 374320.lua, then place 374320.lua back into C:\Program Files (x86)\Steam\config\lua. Only then will the newly added game (374320) appear in the Library.

OpenSteamTool v1.4.5 Debug
1. Fresh install of Steam v1779918128  
2. Place OpenSteamTool v1.4.5 Debug, dwmapi.dll, OpenSteamTool.dll, and xinput1_4.dll into the Steam root directory  
3. Place opensteamtool.toml into the Steam root directory and modify opensteamtool.toml: [log] level = "debug"  
4. Place 374320.lua into C:\Program Files (x86)\Steam\config\lua  
5. After launching Steam, the Library will display a newly added game (374320)

### Expected behavior

In a fresh installation of Steam, after opening Steam, the library will load the .lua files in the lua folder (without restarting Steam once).

### Actual behavior

In a fresh installation of Steam, when opening Steam, the Library will not load the .lua files in the lua folder. You need to delete the .lua files in the lua folder and then add the .lua files again before they will load.

### Log files

https://mega.nz/folder/eO5lzSBD#i68344X7nIiDi-BojA7AJA

### Lua configuration (if relevant)

```lua
In the log files
```

### Additional context

_No response_

### Comments (4)

#### Comment 1 by `poemplayer` at `2026-05-30T12:23:19Z`

I've run into the same problem.

#### Comment 2 by `OpenSteam001` at `2026-05-30T12:50:11Z`

Thanks for the detailed report.

Based on the log files, I’ve already found where the problem is. This appears to be the same issue as #82 .

I’ll work on it and try to fix it soon.


#### Comment 3 by `OpenSteam001` at `2026-05-30T15:09:48Z`

please try #84 
https://github.com/OpenSteam001/OpenSteamTool/suites/71533229445/artifacts/7309049982

#### Comment 4 by `h0kd33` at `2026-05-30T16:28:30Z`

> please try [#84](https://github.com/OpenSteam001/OpenSteamTool/pull/84) https://github.com/OpenSteam001/OpenSteamTool/suites/71533229445/artifacts/7309049982

The test has been fixed

---

## Issue #85: [BUG] OpenSteamTool v1.4.6 fix Debug game library count mismatch with number of .lua files in lua folder (hot reload issue)

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `h0kd33`
- **Created:** `2026-05-30T15:14:01Z` | **Updated:** `2026-06-03T09:17:23Z` | **Closed:** `2026-06-03T07:55:04Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/85

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

Steam v1779918128

### Windows version

Windows 11 25H2 (26200.8457)

### Describe the bug

After adding 129 .lua files to the collection library (Lua folder),
deleting all 129 .lua files at once causes a freeze during hot reload (the collection library gets stuck at 129 games, the actual Lua folder is cleared).

However, deleting only one .lua file from the collection library (Lua folder) (maintaining 128 .lua files)
deleting all 128 .lua files at once does not cause a freeze during hot reload (the games in the collection library are cleared).

It's unclear whether this is an issue with the ratio of deleted .lua files.

Test the number of .lua files deleted
Lua folder
Add 128 .lua files -> Delete 128 .lua files Hot reload will not freeze
Add 129 .lua files -> Delete 129 .lua files Hot reload will freeze
Add 130 .lua files -> Delete 130 .lua files Hot reload will freeze
Add 135 .lua files -> Delete 135 .lua files Hot reload will freeze
Add 140 .lua files -> Delete 140 .lua files Hot reload will freeze
Add 129 .lua files -> Delete 1 .lua files -> Delete 128 .lua files Hot reload will not freeze

Add 190 .lua files -> Delete 128 .lua files -> Delete 62 .lua files Hot reload will not freeze
Add 190 .lua files -> Delete 129 .lua files -> Delete 61 .lua files Hot reload will freeze

Add 190 .lua files -> Delete 150 .lua files -> Delete 40 .lua files Hot reload will not freeze
Add 190 .lua files -> Delete 155 .lua files -> Delete 35 .lua files Hot reload will not freeze
Add 190 .lua files -> Delete 158 .lua files -> Delete 32 .lua files Hot reload will not freeze
Add 190 .lua files -> Delete 159 .lua files -> Delete 31 .lua files Hot reload will not freeze
Add 190 .lua files -> Delete 160 .lua files Hot reload will freeze

### Steps to reproduce

OpenSteamTool v1.4.6 fix Debug  
After adding 129 .lua files to the lua folder, deleting all 129 .lua files at once will cause hot reload to freeze  

1. Fresh install Steam v1779918128  
2. Place OpenSteamTool v1.4.6 fix Debug dwmapi.dll, OpenSteamTool.dll, xinput1_4.dll into the Steam root directory  
3. Place opensteamtool.toml into the Steam root directory and modify opensteamtool.toml [log] level = "debug"
4. After opening Steam, put 129 .lua files into C:\Program Files (x86)\Steam\config\lua  
5. After deleting all 129 .lua files at once, the library will get stuck showing 129 games, but the actual lua folder is already empty  

OpenSteamTool v1.4.6 fix Debug  
After adding 129 .lua files to the lua folder, delete only 1 .lua file (leaving 128 .lua files in the folder), then delete all 128 .lua files at once; hot reload will not freeze  

1. Fresh install Steam v1779918128  
2. Place OpenSteamTool v1.4.6 fix Debug dwmapi.dll, OpenSteamTool.dll, xinput1_4.dll into the Steam root directory  
3. Place opensteamtool.toml into the Steam root directory and modify opensteamtool.toml [log] level = "debug"
4. After opening Steam, put 129 .lua files into C:\Program Files (x86)\Steam\config\lua  
5. Delete only 1 .lua file (leaving 128 .lua files in the folder), then delete all 128 .lua files at once; the library’s game count will be cleared, but the actual lua folder is already empty  

OpenSteamTool v1.4.6 fix Debug  
After adding 190 .lua files to the lua folder, deleting 128 .lua files at once and then deleting another 62 .lua files will not cause hot reload to freeze  

1. Fresh install Steam v1779918128  
2. Place OpenSteamTool v1.4.6 fix Debug dwmapi.dll, OpenSteamTool.dll, xinput1_4.dll into the Steam root directory  
3. Place opensteamtool.toml into the Steam root directory and modify opensteamtool.toml [log] level = "debug"
4. After opening Steam, put 190 .lua files into C:\Program Files (x86)\Steam\config\lua  
5. Delete 128 .lua files at once and then delete another 62 .lua files; the library game count will display correctly and will not get stuck  

OpenSteamTool v1.4.6 fix Debug  
After adding 190 .lua files to the lua folder, deleting 129 .lua files at once and then deleting another 61 .lua files will cause hot reload to freeze  

1. Fresh install Steam v1779918128  
2. Place OpenSteamTool v1.4.6 fix Debug dwmapi.dll, OpenSteamTool.dll, xinput1_4.dll into the Steam root directory  
3. Place opensteamtool.toml into the Steam root directory and modify opensteamtool.toml [log] level = "debug"
4. After opening Steam, put 190 .lua files into C:\Program Files (x86)\Steam\config\lua  
5. Delete 129 .lua files at once and then delete another 61 .lua files; the library game count will display abnormally and freeze, but the actual lua folder is already empty

### Expected behavior

After adding a certain number of .lua files to the Lua folder (e.g., 500 .lua files),  
deleting a certain number of .lua files (e.g., 200 .lua files) or clearing the Lua folder,  
the number of games in the collection library and the number of .lua files in the Lua folder can remain consistent.

### Actual behavior

The number of games in the collection library does not match the number of .lua files in the lua folder.

### Log files

https://mega.nz/folder/KewmTLxT#KlZFkDM7MpYlQB7EzAljbw

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (12)

#### Comment 1 by `OpenSteam001` at `2026-05-30T15:28:08Z`

please try #84 

#### Comment 2 by `h0kd33` at `2026-05-30T16:25:11Z`

> please try [#84](https://github.com/OpenSteam001/OpenSteamTool/pull/84)

OpenSteamTool Debug pr84
Add 160 .lua files -> Delete 160 .lua files Hot reload will freeze
https://mega.nz/folder/uOIWkYQJ#CQeKQk2qY01lnp_Wz66RSA

#### Comment 3 by `OpenSteam001` at `2026-05-31T08:01:11Z`

please try the build from this PR #86 

#### Comment 4 by `h0kd33` at `2026-05-31T12:06:38Z`

> please try the build from this PR [#86](https://github.com/OpenSteam001/OpenSteamTool/pull/86)

OpenSteamTool Debug pr86
Add 160 .lua files -> Delete 160 .lua files
After clearing the .lua files in the lua folder, some games remain in the library.
However, it is still possible to add or delete .lua files in the lua folder.
Add 190 .lua files -> Delete 190 .lua files
After clearing the .lua files in the lua folder, the library sometimes gets completely emptied of games, and sometimes some games remain (with no apparent pattern).
However, it is still possible to add or delete .lua files in the lua folder.
https://mega.nz/folder/TD51hAoQ#jh71sgpC8qVfnSXuqTPfPA

#### Comment 5 by `OpenSteam001` at `2026-06-02T17:17:00Z`

@h0kd33 please try the latest build from #86

#### Comment 6 by `h0kd33` at `2026-06-02T21:23:02Z`

> [@h0kd33](https://github.com/h0kd33) please try the latest build from [#86](https://github.com/OpenSteam001/OpenSteamTool/pull/86)

OpenSteamTool Debug pr86(20260603) & Steam v1780352834 The test has been fixed

OpenSteamTool Debug pr86(20260603) & Steam v1779918128 Missing Signatures
<img width="420" height="267" alt="Image" src="https://github.com/user-attachments/assets/49ad3450-615e-4f54-ab98-45395efc9b20" />
The error message shown in the image will pop up, indicating that some functions cannot be loaded, thus preventing effective testing
But I still carried out the following tests
Add 190 .lua files -> Delete 190 .lua
After clearing the .lua files from the lua folder, the library will get stuck
Adding or deleting .lua files in the Lua folder will not cause any changes in the library
https://mega.nz/folder/eehDzB7L#ZY4TX-5kld-1r2Z_BCTkww

#### Comment 7 by `OpenSteam001` at `2026-06-03T01:58:33Z`

Thanks for testing!

It looks like the latest PR is indeed working for the new Steam version.

The “Missing Signatures” issue on Steam v1779918128 happened because I forgot to re-extract for the older Steam version. This should be fixed now.

Could you please retry with the latest build when you have time?


#### Comment 8 by `h0kd33` at `2026-06-03T07:18:07Z`

> Thanks for testing!
> 
> It looks like the latest PR is indeed working for the new Steam version.
> 
> The “Missing Signatures” issue on Steam v1779918128 happened because I forgot to re-extract for the older Steam version. This should be fixed now.
> 
> Could you please retry with the latest build when you have time?

OpenSteamTool Debug pr86(20260603) & Steam v1779918128 The test has been fixed

OpenSteamTool Debug pr86(20260603) & Steam v1779486452 The test was successful
https://mega.nz/folder/bTxWlALC#zd7BBuFuIQ7EFRmWYKOUEQ

#### Comment 9 by `OpenSteam001` at `2026-06-03T07:50:16Z`

Glad to hear that! Thanks a lot for testing it.

I’ll merge this change.

#### Comment 10 by `h0kd33` at `2026-06-03T08:43:34Z`

@OpenSteam001 
OpenSteamTool Debug pr86(20260603) & Steam v1780352834 for 570.lua
OpenSteamTool Debug pr86(20260603) & Steam v1779918128 for 570.lua
OpenSteamTool Debug pr86(20260603) & Steam v1779486452 for 570.lua
There's an exception: 570.lua remains in the library (it might be a problem with the .lua file, I'm not sure). Could you take a look if it's convenient?
Adding 570.lua shows it as a new item in the library, but deleting it doesn't. However, the game remains in the library
https://mega.nz/folder/7PpR3CoA#-Dcdui6TPmKacGjEjcgzRA

#### Comment 11 by `OpenSteam001` at `2026-06-03T09:07:04Z`

@h0kd33
Thanks for the test.

For AppID 570, this behavior is expected. The log shows:

`AppId 570 is owned again, skipping removal`

So OpenSteamTool detects that 570 is still owned and skips removing it from the library. In this case, I think this behavior is acceptable and not a critical issue.


#### Comment 12 by `h0kd33` at `2026-06-03T09:17:22Z`

> [@h0kd33](https://github.com/h0kd33) Thanks for the test.
> 
> For AppID 570, this behavior is expected. The log shows:
> 
> `AppId 570 is owned again, skipping removal`
> 
> So OpenSteamTool detects that 570 is still owned and skips removing it from the library. In this case, I think this behavior is acceptable and not a critical issue.

OK, thanks

---

## Issue #87: [BUG] achievements reset with each steam reboot

- **State:** `open`
- **Labels:** bug
- **Author:** `ajmi982`
- **Created:** `2026-05-31T21:19:39Z` | **Updated:** `2026-06-02T03:03:05Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/87

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

Latest

### Windows version

Windows 11

### Describe the bug

Upon loading a game (say Lego Batman) achievements show 0/52. 

Once my save file is booted in game 28/52 achievements pop up in Steam. 

After saving the game and rebooting Steam the achievements reset back to 0/52. 

For some reason achievements are not properly saved inside Steam for OpenSteamTool games. 

### Steps to reproduce

Add a game via SteamTools 

Launch game and load save 

Steam will ID achievements from save file. 

Close game and close Steam. 

Reload steam. 

Steam will show 0/xx achievements. 

### Expected behavior

Achievements remain. They save correctly in Steam. 

### Actual behavior

Achievements reset to zero with each load of steam. 

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `OpenSteam001` at `2026-06-02T03:03:05Z`

Thanks for the report.

I’ll try to reproduce this issue on my side. If possible, please test it again with the Debug build and upload the log file.

---

## Issue #88: [DOCS] how to get appticket

- **State:** `closed` (`completed`)
- **Labels:** documentation
- **Author:** `dima353ic`
- **Created:** `2026-06-01T11:23:42Z` | **Updated:** `2026-06-03T16:17:58Z` | **Closed:** `2026-06-03T16:06:51Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/88

### Body

### Location

README.md

### Kind of issue

Missing information

### Description

Hello. Could you please explain how to obtain/extract an appticket from an account that owns the game? I've searched everywhere online but couldn't find any information or instructions on how to do this

### Suggested change

_No response_

### Comments (4)

#### Comment 1 by `oraphiio` at `2026-06-01T18:12:14Z`

anti denuvo sanctuary has a ticket generator github, use that

#### Comment 2 by `dima353ic` at `2026-06-02T01:30:12Z`




> anti denuvo sanctuary has a ticket generator github, use that

This program generates an eticket for Denuvo, not an appownershipticket

#### Comment 3 by `OpenSteam001` at `2026-06-02T03:00:52Z`

Thanks for the feedback.

I may update the Wiki with more details later when I have some free time.

#### Comment 4 by `OpenSteam001` at `2026-06-03T16:11:02Z`

@dima353ic 
Please refer to the ticket extraction guide here:
https://github.com/OpenSteam001/OpenSteamTool#extracting-tickets-with-extract_tickets

You can download and use the build from this workflow run:
https://github.com/OpenSteam001/OpenSteamTool/actions/runs/26897647300


---

## Issue #89: [BUG] Hot-removal Crash new Steam version.

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `darkesth2o`
- **Created:** `2026-06-01T21:39:22Z` | **Updated:** `2026-06-02T02:03:09Z` | **Closed:** `2026-06-02T02:03:09Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/89

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1779918128

### Windows version

windows 11 25H2

### Describe the bug

Trying to remove a lua from the folder while steam is open causes Steam to crash. 

### Steps to reproduce

Have steam open with opensteam active. Remove one of the active lua file from its folder. Steam crashes. 

### Expected behavior

The game should disappear from the game list on lua removal.

### Actual behavior

Steam crashes on lua removal.

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (2)

#### Comment 1 by `h0kd33` at `2026-06-01T23:00:45Z`

@darkesth2o 
Are you using OpenSteamTool v1.4.6 fix version?
As far as I know, this problem should occur with OpenSteamTool v1.4.5, like the OpenSteamTool v1.4.5 mentioned in this issues
https://github.com/OpenSteam001/OpenSteamTool/issues/72

#### Comment 2 by `darkesth2o` at `2026-06-02T01:52:35Z`

hmm, i should double check.

---

## Issue #90: [BUG] INVALID CONTENT CONFIGURATION

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `Fluxerr`
- **Created:** `2026-06-02T14:19:47Z` | **Updated:** `2026-06-03T16:06:49Z` | **Closed:** `2026-06-03T16:06:49Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/90

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1780352834

### Windows version

Windows 11 25H2 26200.8457

### Describe the bug

When installing a game like "Sledding game" as tested it will says INVALID CONTENT CONFIGURATION after during download. All files are correct. Heres the contents of the lua:
addappid(3438850)
addappid(3438851, 1, "30e1f7e188e92cc3ddfe88f8da2ddd9201e70d77603ac4bc798e055b2fdb91f1") 

Doesnt happend for all games but this one in particular that was tested seems to have this issue

### Steps to reproduce

1. Place Dlls in steam directory
2. Create or get a lua with the correct contents like shown above
3. Place it in the lua folder "steam\config\lua"
4. restart steam
5. press install

### Expected behavior

Game should download all game files without error

### Actual behavior

Doesnt start the download and shows a red error text on the game saying "INVALID CONTENT CONFIGURATION"

### Log files

There is no build logs  in the steamtool folder

### Lua configuration (if relevant)

```lua
addappid(3438850)
addappid(3438851, 1, "30e1f7e188e92cc3ddfe88f8da2ddd9201e70d77603ac4bc798e055b2fdb91f1")
```

### Additional context

_No response_

### Comments (4)

#### Comment 1 by `OpenSteam001` at `2026-06-03T05:56:45Z`

Thanks for reporting this.

I think this issue may be caused by the current manifest/code fetching source. I already have a new manifest API ready: `manifest.opensteamtool.com`, but I haven’t built a new OpenSteamTool version with it yet.

Once the next build is released, please try again with that version. If it still fails, I’ll look into it further.


#### Comment 2 by `Temlpe` at `2026-06-03T11:58:45Z`

> Thanks for reporting this.
> 
> I think this issue may be caused by the current manifest/code fetching source. I already have a new manifest API ready: `manifest.opensteamtool.com`, but I haven’t built a new OpenSteamTool version with it yet.
> 
> Once the next build is released, please try again with that version. If it still fails, I’ll look into it further.

@OpenSteam001 
In the next version, you can consider supporting the use of multiple manifest APIs at the same time. For example, when the wudrm API is unavailable, you can automatically switch to your new manifest API:manifest.opensteamtool.com, which may be more flexible when obtaining manifest and does not need to modify toml frequently.

#### Comment 3 by `Fluxerr` at `2026-06-03T12:07:47Z`

> Thanks for reporting this.
> 
> I think this issue may be caused by the current manifest/code fetching source. I already have a new manifest API ready: `manifest.opensteamtool.com`, but I haven’t built a new OpenSteamTool version with it yet.
> 
> Once the next build is released, please try again with that version. If it still fails, I’ll look into it further.

No problem ill test the new build once finished 

#### Comment 4 by `OpenSteam001` at `2026-06-03T15:57:44Z`

@Fluxerr please try the build from #92 

---

## Issue #91: [BUG] App ID 916440: The log is completely normal, but the game cannot launch after fake adding to library.

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `G9963`
- **Created:** `2026-06-02T15:57:55Z` | **Updated:** `2026-06-03T02:35:50Z` | **Closed:** `2026-06-03T02:00:39Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/91

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1780352834

### Windows version

_No response_

### Describe the bug

App ID 916440: The log is completely normal, but the game cannot launch after fake adding to library.

### Steps to reproduce

App ID 916440: The log is completely normal, but the game cannot launch after fake adding to library.

### Expected behavior

App ID 916440: The log is completely normal, but the game cannot launch after fake adding to library.

### Actual behavior

App ID 916440: The log is completely normal, but the game cannot launch after fake adding to library.

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (3)

#### Comment 1 by `Jacob-pixil` at `2026-06-03T01:00:17Z`

this is a denuvo-protected game, do you have authentic appticket or not?

#### Comment 2 by `OpenSteam001` at `2026-06-03T02:00:39Z`

Thanks for the report.

AppID 916440 requires a Ubisoft Account.

OpenSteamTool currently has no plans to support third-party platforms or launchers, so this is outside the scope of the project.

#### Comment 3 by `G9963` at `2026-06-03T02:35:50Z`

Thank you very much for your answer. Will it be supported in the future?

---

## Issue #94: [BUG] Why are achievements not displaying and cannot be earned in the game Ova Magica?

- **State:** `open`
- **Labels:** bug
- **Author:** `Blil-l`
- **Created:** `2026-06-04T16:31:36Z` | **Updated:** `2026-06-06T07:30:33Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/94

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1780352834

### Windows version

win10

### Describe the bug

I found a collection of Lua scripts. For some of the games in it, achievements didn't show up at first but suddenly appeared later. However, in Ova Magica, achievements have never shown up, and I am completely unable to unlock them.

### Steps to reproduce

do

### Expected behavior

?

### Actual behavior

?

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (4)

#### Comment 1 by `OpenSteam001` at `2026-06-05T09:43:07Z`

Please refer to the Stats and Achievements section in the README:
https://github.com/OpenSteam001/OpenSteamTool#stats-and-achievements

For Ova Magica, you most likely haven’t configured a dedicated `setStat(appid, "steamid")`.

If no `setStat` is configured for an app, OpenSteamTool falls back to the default SteamID `76561198028121353` to fetch stat data. However, that account does not own Ova Magica, so Steam cannot return the achievement data for this game.

You need to configure a SteamID that owns Ova Magica, for example:

```lua
setStat(appid, "steamid")
```

Also, I have started a poll discussion about whether OpenSteamTool should provide an official stats SteamID API #93 

If you need this feature, you can vote or leave your feedback there.


#### Comment 2 by `darkesth2o` at `2026-06-05T21:46:48Z`

Have you thought about using more than that one SteamID? So there is a 2nd or even 3rd chance for a game to be owned. 

#### Comment 3 by `Blil-l` at `2026-06-06T07:25:26Z`

> Have you thought about using more than that one SteamID? So there is a 2nd or even 3rd chance for a game to be owned.

How do we operate it? That's a great idea.

#### Comment 4 by `Blil-l` at `2026-06-06T07:30:33Z`

> Please refer to the Stats and Achievements section in the README: https://github.com/OpenSteam001/OpenSteamTool#stats-and-achievements
> 
> For Ova Magica, you most likely haven’t configured a dedicated `setStat(appid, "steamid")`.
> 
> If no `setStat` is configured for an app, OpenSteamTool falls back to the default SteamID `76561198028121353` to fetch stat data. However, that account does not own Ova Magica, so Steam cannot return the achievement data for this game.
> 
> You need to configure a SteamID that owns Ova Magica, for example:
> 
> setStat(appid, "steamid")
> Also, I have started a poll discussion about whether OpenSteamTool should provide an official stats SteamID API [#93](https://github.com/OpenSteam001/OpenSteamTool/discussions/93)
> 
> If you need this feature, you can vote or leave your feedback there.

After the game version update, the achievement count has not updated. For example, the old version had 65 achievements, and the updated version has 70, but it still displays 65. I am using the game developer's ID (setStat(appid, "steamid")), and while opening their profile page shows 70 achievements, my profile still only shows 65.


---

## Issue #95: [FEATURE] PLEEEEEEEEEEEASE, DO THIS

- **State:** `open`
- **Labels:** enhancement
- **Author:** `CachorristaXD-BR`
- **Created:** `2026-06-05T03:12:13Z` | **Updated:** `2026-06-29T12:57:15Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/95

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

OPENSTEAMTOOL DEVELOPERS, PLEASE, MAKE A LINUX VERSION, MAKE IT AND MY SOUL IS YOOOOOOOOOOOOOOOUUUURS

### Proposed solution

TAKE MY SOUL AS PAYMENT, MAKE ONE VERSION AND LET IT TO ROT AND I'LL BE HAPPY

### Alternatives considered

TAKE MY SOUL, DONT MAKE IT AND LET ME SAAAAAAD😭😭😭😭😭😭😭😭😭😭😭😭

### Additional context

IM A POOR ASS DUDE AND I **********NEEEEEEEED********** GAMES

### Comments (8)

#### Comment 1 by `CachorristaXD-BR` at `2026-06-05T03:12:49Z`

😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭😭

#### Comment 2 by `LazyPie12` at `2026-06-05T03:13:38Z`

You can use slssteam

#### Comment 3 by `Jacob-pixil` at `2026-06-05T07:44:46Z`

accela exists, bruh.

#### Comment 4 by `OpenSteam001` at `2026-06-05T09:46:03Z`

I can’t promise anything right now,becasue a Linux version would require extra research, testing, and long-term maintenance. 

Whether I work on it will mainly depend on my available time and motivation after the current Windows-side work is more stable.

#### Comment 5 by `Hintay` at `2026-06-10T10:36:51Z`

As @LazyPie12 mentioned, SLSsteam is the primary Linux alternative. OpenSteamTool is exclusive to Windows because it relies on a DLL injected into the Windows client, meaning it cannot run on Linux directly.

If you are specifically looking for OpenSteamTool style workflows on Linux, I maintain a fork called SLSsteam-Plus. I created this separate fork because my goals of adding a Lua driven configuration layer and extended manifest support (including depot keys, access tokens, and manifest pinning) diverged from the core design philosophy of AceSLS. My version adapts these features for Linux and runs smoothly on both standard distributions and the Steam Deck.

Please note that since this fork is primarily built for my own personal use, you will likely encounter some bugs or rough edges. If you run into any problems while using it, please feel free to open an issue on the repository.

Latest release: https://github.com/Hintay/SLSsteam-Plus/releases

Credit goes to AceSLS for the foundational SLSsteam project and to @OpenSteam001 for the original inspiration.

#### Comment 6 by `CachorristaXD-BR` at `2026-06-11T00:54:45Z`

@Hintay sure lad, i'll try, im very new on the linux piracy scene and i want get my games back and never come back do microslop. Thanks


would be too much ask where i find the .manifests and .lua?

#### Comment 7 by `QianYI-Yan` at `2026-06-22T19:44:31Z`

> [@Hintay](https://github.com/Hintay) sure lad, i'll try, im very new on the linux piracy scene and i want get my games back and never come back do microslop. Thanks
> 
> would be too much ask where i find the .manifests and .lua?

https://hubcapmanifest.com/
just link discord
25free everyday

#### Comment 8 by `ghost` at `2026-06-29T12:57:15Z`

@OpenSteam001 Steam machine has been released. Do you have any plan for linux? I'm using steamos.

---

## Issue #96: [FEATURE] Add Support for CloudRedirect

- **State:** `open`
- **Labels:** enhancement
- **Author:** `MohandL3G`
- **Created:** `2026-06-05T09:07:00Z` | **Updated:** `2026-08-02T18:18:11Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/96

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

Can you add support for [CloudRedirect](https://github.com/Selectively11/CloudRedirect).

in CloudRedirect [latest release](https://github.com/Selectively11/CloudRedirect/releases/tag/v2.1.5) it has this:

```
Start of support for third party (non-ST) Steam unlock solutions.
Needs some work on the part of authors of the unlock solution.
Once someone implements it, I'll add deployment stuff into the UI.
Documented in code (it's very simple) with formal docs on the way.
```

Can you please look into it? I use it so much to keep my saves synced, it's great, easy and does it's job really well, have linux Support.

### Proposed solution

Look into the documents in the code and add the support for CloudRedirect

### Alternatives considered

I'm using CloudRedirect more than anything else, as I really need the Cloud Sync, I'm using SteamTools as of now but I hate it as it has so many issues

### Additional context

_No response_

### Comments (8)

#### Comment 1 by `OpenSteam001` at `2026-06-05T09:35:39Z`

CloudRedirect is undoubtedly a great project, and I can understand why you rely on it so much for save syncing.

However, I probably won’t work on Steam Cloud-related integration immediately. Right now, my main focus is finishing the Denuvo-related save handling and automatic authorization solution.

Also, for Steam Cloud synchronization support, my preferred direction is to restore the native Steam Cloud save system rather than redirecting saves to another place. I’ve already managed to restore native Steam Cloud saves in my testing, but the NetPacket-layer code still needs some refactoring, which will take some time.

I may be able to finish this within about two weeks, but the exact timing depends on my free time. After that, I can take another look at CloudRedirect support.


#### Comment 2 by `MohandL3G` at `2026-06-05T09:45:45Z`

> Also, for Steam Cloud synchronization support, my preferred direction is to restore the native Steam Cloud save system rather than redirecting saves to another place. I’ve already managed to restore native Steam Cloud saves in my testing, but the NetPacket-layer code still needs some refactoring, which will take some time.

if this works out it'll be far way better than any other solutions, hopefully you can get to it.

> I may be able to finish this within about two weeks, but the exact timing depends on my free time. After that, I can take another look at CloudRedirect support.

alright, thank you so much, wish ya the best luck.

#### Comment 3 by `ghost` at `2026-06-05T21:00:47Z`

> Also, for Steam Cloud synchronization support, my preferred direction is to restore the native Steam Cloud save system rather than redirecting saves to another place.

This is a **_bad_** idea. The only thing that Valve has done any enforcement about since they stopped being a game developer and started being a rent seeker (around 2007ish) was abuse of Steam Cloud. They have patched multiple different ways that people have used in the past to store files that are not the game save that corresponds to the owned AppID.

It is trivial to redirect saves to an owned appID that happens to be compatible with this idea, but **please don't**. Valve pays Microsoft and Google to store your saves. It's not bandwidth; it's not a trivial amount of money. They will patch whatever you are doing and may delete the files uploaded. Or they may leave them against the app you abused forever, as a marker of sorts. I'm implementing a deletion thing now for people who have nonsense in their 760 cloud storage, but if I didn't....that stuff would be there indefinitely for everyone who let ST sync that way (before Valve patched it server side). 

The entire reason that CloudRedirect works the way it does (rather than comparatively trivially making uploads to Steam Cloud itself work) is because of how _dumb_ it is to rely on a hostile party to store your saves.

Also, making AutoCloud work natively when you are redirecting to an owned appid that (by the nature of the attack) is _not_ an AutoCloud game is unpleasant.

I had actual Steam Cloud working on the very first day of actual development (rather than research) of CloudRedirect. It's not hard. It's just not a good idea.

#### Comment 4 by `Anatharias` at `2026-06-07T20:07:06Z`

Also, consider the fact that you'll be getting Steam's attention on any account bypassing their cloud save storage.
CloudRedirect is a great alternative, it also allows save versioning if used with Google drive.
Any implementation that uses Steam servers for anything else but bandwidth will get their attention.

#### Comment 5 by `Kristijan1001` at `2026-06-20T09:17:50Z`

I am +1 On adding this, and if you are adding native steam cloud support, it should be OPT IN. Because i wouldn't feel comfortable using something Valve specifically patched out. Just playing with fire at that point.

#### Comment 6 by `Smealm` at `2026-06-21T17:39:51Z`

+1 on this

#### Comment 7 by `Kristijan1001` at `2026-07-01T08:58:56Z`

> CloudRedirect is undoubtedly a great project, and I can understand why you rely on it so much for save syncing.
> 
> However, I probably won’t work on Steam Cloud-related integration immediately. Right now, my main focus is finishing the Denuvo-related save handling and automatic authorization solution.
> 
> Also, for Steam Cloud synchronization support, my preferred direction is to restore the native Steam Cloud save system rather than redirecting saves to another place. I’ve already managed to restore native Steam Cloud saves in my testing, but the NetPacket-layer code still needs some refactoring, which will take some time.
> 
> I may be able to finish this within about two weeks, but the exact timing depends on my free time. After that, I can take another look at CloudRedirect support.

Can we publish the CloudRedirect patch.

#### Comment 8 by `pyn0813` at `2026-08-02T18:18:11Z`

look forward to

---

## Issue #99: [GAME] <227300> <Euro Truck Simulator 2>:

- **State:** `open`
- **Labels:** (none)
- **Author:** `Temlpe`
- **Created:** `2026-06-06T15:27:36Z` | **Updated:** `2026-06-08T02:50:40Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/99

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this game has not been reported.
- [x] I am using the latest build from the releases page.

### AppID

227300

### Game name

Euro Truck Simulator 2

### Game protection (if known)

_No response_

### Steam client version

1779918128

### Lua configuration

```lua
addappid(227300,1,"4efc6eb3aea74680b954e5b88327ec42ef52984cb390f9dc905aab42a4ae6652")
addappid(227301, 1, "1baf18f6181ad3f9ce663dab07f93ba0f3f5194c82b64785e4cd9f63f3a56b28")
addappid(227302, 1, "edfb6f81d8ec91175145051344fdf788840b2235df88cca912a7602de47f54af")
addappid(227303, 1, "f764a1a949001dd100176a10f3f0b50531c353122118ba0e41bea9eaafb0437f")
addappid(227304, 1, "32ab4f23d2cb9a8cb610b299d0012509d1b2b64dc694616d8a8c711a2d605057")
addappid(388473, 1, "22cd4aa20d6c0e57938157b6ad3001ebb15b2b82ed99ee59b7beeda3d720d358")
addappid(388478, 1, "37e441d79e75d5e2fc7af4075ea3afbb4309ce05a27fc63f81419867ee29cc84")
addappid(227310)
addappid(227310, 1, "b06666dc044784f4331b6572132630cb7b36fd1c83688aa215f808fc8460729d")
addappid(258460)
addappid(258460, 1, "a3f49706464f613855bdb86f4aa8ad16370390f18c059398495dbd76e22bae01")
addappid(266930)
addappid(266930, 1, "f4d470f5465831a9dd38238f63c9cb1dc198f2c71fbfd95ec811c3d536083afb")
addappid(266931)
addappid(266931, 1, "e7e3ea706608c68f2c98adad6195b9e99224b03a061dab06708283110249b71e")
addappid(292320)
addappid(292320, 1, "90f9db92d02b768332a169e698883316b4f8390294a000dbb728bf8db4bb6ea6")
addappid(297790)
addappid(297790, 1, "0233fe7dd02c1e88ba24e3f1d37532b77a850bf9ab456d7ebc6277b8a40360ef")
addappid(297791)
addappid(297791, 1, "59ec65b036441b6041336c12e035f557aa24ec9a76339b833b97eea3bc599f5f")
addappid(297792)
addappid(297792, 1, "bdfd47562c2dbc16d82fd2874062d5ec0719c39f0e4651a024750b36efb56aeb")
addappid(297793)
addappid(297793, 1, "6884199428ed7ac5db8a1c7fce8fff2dfe0b9c64f83bc5e2c5983a055e7b31a3")
addappid(301180)
addappid(301180, 1, "1392869053d38e8512ccf586fafc2dcf914a4a7e5eb73c11b4ce7a5f0dbc19a6")
addappid(304020)
addappid(304020, 1, "da29a5daa49c3470f56dd4cac21ad1ad4e1b4a3fa9c9d0ba84936ec1b14f81ec")
addappid(304140)
addappid(304140, 1, "3eda1b6792cc2682797d1c86e5d38cb50fa601d5f2f62d367ab00b03254e23a9")
addappid(304210)
addappid(304210, 1, "ca10ce279520e0e9a9d898a436497106b4dbb5afd82e990c56309ea5f6ea7f16")
addappid(304211)
addappid(304211, 1, "0aca8cf58b08cbc0381262d0e6ba19d5dccb4aebd904243553cb8fab44358890")
addappid(304212)
addappid(304212, 1, "e4eb05d826bd438b1cf3adbd187291b77b593745a3d9cb20a415c85cfc380bb6")
addappid(304213)
addappid(304213, 1, "faf0dd632893269bcc953ed6acba65f4cc31d09fbf7ba4d52c73e21bf5f5f5d2")
addappid(304214)
addappid(304214, 1, "884afba8823c2c7f29594929bea51b3b4d104c94d1eed509f7cbb74e6879a4b9")
addappid(318500)
addappid(318500, 1, "d4684f2f1f482c5946d5ee03422739c055a78754c205f6817efe66c40a028bd0")
addappid(318510)
addappid(318510, 1, "70f48e349fc6d019a92411b5390a3ca0ea301ced3b96a234ce62b843a9aaf5a2")
addappid(318511)
addappid(318511, 1, "a2af29b1f466408287baa92fe53a054c5edee9ad5bbcbbd31c518a6af9664281")
addappid(318520)
addappid(318520, 1, "2c83753aedd232b4abaadc6192612fb42037a951ffd0c5a7704f6049f90e6fc0")
addappid(318521)
addappid(318521, 1, "e86fdf8ee51e4b5f471c801c2685c034bf527852dd45e2b7875a1148bad09920")
addappid(347190)
addappid(347190, 1, "6e38118275d80be4547dbc47591536f9115b7371c9740190eb84e9b28ea2cf4a")
addappid(347210)
addappid(347210, 1, "c6f97f2a29f4373af3f5f4288de1c7652edaf2ccdc83d19b0908abdb920699c7")
addappid(347211)
addappid(347211, 1, "3e727c3f2459b02345df4ba755343cc85e568f11e00d2921a6ae7a3eaaea80ea")
addappid(347212)
addappid(347212, 1, "d45d628eb639b8998835fd40634312e5b41366ab44f7041d4e712934c6687753")
addappid(347213)
addappid(347213, 1, "891169b29f28bd734fcd67f7711d95cbb9d6f8ebf9a9dfe0bbd257a4b0505ccb")
addappid(388470)
addappid(388470, 1, "a729fbd028cfa164dba072e2c6c9ee3c1766f0c59f99b4a208f3e8e3b87e2702")
addappid(388471)
addappid(388471, 1, "f3a39ad83fc8e32da3e0cb5795388a19c1b9ffa33408f14dbc6a8d00324f5d08")
addappid(388472)
addappid(388472, 1, "aeb199820883929e63403f977bbc64a9074e190bc15e9c63c69c62b207828d8c")
addappid(388474)
addappid(388474, 1, "77991e467d4682641e5ce0cecec31522985864eb6fb73ed256452da4406a536e")
addappid(388475)
addappid(388475, 1, "ab0619b51d856c6c0de489a9bb68bc90dd7719b154438352d22ca0d3cb19bcb1")
addappid(388476)
addappid(388476, 1, "87711c8a894df742f5b3b2bef8de98b514577fd683c89d40d2341bcfef24ddef")
addappid(388477)
addappid(388477, 1, "68c0c97eb4e09492c0a3e486fb76265f9e16869ccbb5dda4bf6d4025d075724c")
addappid(388479)
addappid(388479, 1, "dbe25d6a318f8f1c1596ed31f20e1b46d80d8a8c6bd6132d1de4aacee59e3c4f")
addappid(461240)
addappid(461240, 1, "fa0637146d19b8b2d950139cf43a17d6e9cb310e1890e6b51bbd8c0dd7a86667")
addappid(461241)
addappid(461241, 1, "7646ba3063910ff501e7eaf351220bbca90e90966948eab097163537b4b4094e")
addappid(461242)
addappid(461242, 1, "55b64424abcb936aa720b487af255b65658fb43250fda2182e3e9a78db56eeae")
addappid(461243)
addappid(461243, 1, "ec1615229bc77d971fe9d99fddb9ea4208b87edad45b7d374724592b13409b73")
addappid(461244)
addappid(461244, 1, "5179b4667e35b10483b6e4d6e920cae7aa1466119c369d60f817daf39a182b6b")
addappid(461245)
addappid(461245, 1, "d8594320bae45917c8c163c392d336c6b2434a7864476f0a362522a401769aeb")
addappid(461246)
addappid(461246, 1, "478e411d19999bd79bb97f6bdfd26bcde124255f77758980b6b1eb5b941ebee3")
addappid(461247)
addappid(461247, 1, "85e8e82506156b32a06db9dcc41e42060f78434b047c7ce8e24b9757efe117fd")
addappid(461248)
addappid(461248, 1, "170a233de5371a3103a336b9e16c8af6af2231301cbe72d3c95defa393526e62")
addappid(461249)
addappid(461249, 1, "1d99a3412d2a4c03edeeeb15e8a0a8058556a2982f93ea3d90ded2a92c289dce")
addappid(526950)
addappid(526950, 1, "cc767e163423b6b03dc66f7c695212b4deb1978c89bb0000a4427db2a39bcf0d")
addappid(531130)
addappid(531130, 1, "2009ea02e74e2e3438c16df3475863ac4fea7a409bef60a339fad9781f1b3185")
addappid(531131)
addappid(531131, 1, "3cac01adc92d11de7a91d5e413a3762670847261f8cf7bb131faec3ba9b99db3")
addappid(540720)
addappid(540720, 1, "b3f6c3fbc60c3b5ebafb8b7d8f80a3b1985e8958f41920fd4f12777d266a90f5")
addappid(540721)
addappid(540721, 1, "273635bd103f2ca132ec8ca31f65b805ee59b498741edeea4a037d62edb1f9e4")
addappid(558240)
addtoken(558240, "7693758108019961089")
addappid(558240, 1, "998330b0c6bf49c43a810186d568047bce0cca54226dec5195eaef5f1e06d997")
addappid(558241)
addappid(558241, 1, "3f1d8d6a37ec6ac17285059ac7ffceaac561e83b78c5e3f8c19159393a0fcb1c")
addappid(558242)
addappid(558242, 1, "7748a8e37c27b371b7692d2ad50f4d210e8c3bb6683047a4b97774c89bfd247c")
addappid(558243)
addappid(558243, 1, "84f20ef511071ab8920d5d2a1396660e156023cfa9dbb74ab956dbc58fbeba8e")
addappid(558244)
addappid(558244, 1, "9719afc41fd0ac583693e96fb57d47629e70b466ed8e1ba653f9e584741551ff")
addappid(558245)
addappid(558245, 1, "78a96462ea125cfa8fcc98f7832146f9e1e8a3205a57b18773cd243b535f47ce")
addappid(876980)
addappid(876980, 1, "cf85cedf09ec405f21338fce1cf9efa360710fd5be02c97420b2534d871680bd")
addappid(909640)
addappid(909640, 1, "93a0622d37996d65d3ebccfe109847c6be9118dcb5f980bb5d317d29c89f4616")
addappid(925580)
addappid(925580, 1, "aec0bb982622c145e437172016f65040db8b8d005d7de9ddff758f292f035ab1")
addappid(925650)
addappid(925650, 1, "754a3ef9021990cf28a11008df0387fb87e9b799e83ad10090edc69bf0bbc276")
addappid(933610)
addappid(933610, 1, "ddec5ac79ef43babb022170583cf8dde89b8806caccfca75ead38d8adf53ee3f")
addappid(980590)
addappid(980590, 1, "e94dd3368f57beea8e661d243f7106b88befdd6e6f448810fa65a00de6a2300f")
addappid(980591)
addappid(980591, 1, "5f01151bee644c449f49705841a63539f3c18cface0c0475f004a8d766595ebf")
addappid(980592)
addappid(980592, 1, "6938e01c6c62fc7cf4492da3d71ae843704d183710e00f3f5b853dc6facd4d42")
addappid(1056760)
addappid(1056760, 1, "1e46ab2ee8de2d7e67a7c961d64814862e8323729f0be7deeb7f9ac75820e83e")
addappid(1056761)
addappid(1056761, 1, "0407379a627760ba025f05a1d3ea50ce1bb0dfc7b8491b768b688b225e05e2c4")
addappid(1068290)
addappid(1068290, 1, "1107c219b4ea21a4ac372e06a6a62dec61bcd18479e1ac038b0a6ad52cb6a3c8")
addappid(1117140)
addappid(1117140, 1, "416b302255b34e7a36475012121166f0bdeeabec65ad6819ac2f7f36535d041f")
addappid(1159030)
addappid(1159030, 1, "7817bf09d17d1f4323c498b4dfba69731fe237a79c1880d2d5d5ffa631795084")
addappid(1209460)
addappid(1209460, 1, "f0e1ecc5f7ea5b844363c51ecf8ba76ab4f0166bbbb36f93e51a45134426a924")
addappid(1209461)
addappid(1209461, 1, "b7f8219f8fed4e94ff74b2b35e16da761eea7fd3e9ef505d77a90e4208cd050a")
addappid(1299530)
addappid(1299530, 1, "b2782485e3ba8e8c186d72a545cc77af9a7f535768efd8f7be77f8486ac1e6fa")
addappid(1415700)
addappid(1415700, 1, "4e2401eead464d941dad26b180105b715e5d5116066c00176789f32001b6ad59")
addappid(1456860)
addappid(1456860, 1, "d686ee647b9eb5e7fcd89fd7c82e7b0d201e7ca7402129d7e2de233b8bffcf8e")
addappid(1650650)
addappid(1650650, 1, "18a31f4193d242da5acc55e09f2959070cfe4a0260c63766f4b90962382a4f26")
addappid(1704460)
addappid(1704460, 1, "38c81d058e71a846f9021921aa37ddd348f9af87fd48670737deef33385cc2f9")
addappid(1918370)
addappid(1918370, 1, "33151097e4f013798a168cca80b589372225a7ac4c36f618632464a0f38629d2")
addappid(1967640)
addappid(1967640, 1, "12ad16eb6961ac01cbbb168c905eef4913188ee2ff7ee94083de1399ea9a1b08")
addappid(1967650)
addappid(1967650, 1, "8ef5c45e8e7037babf87a4985e6dbff0963fe9fbce85cea103fec9e58701335d")
addappid(2004210)
addappid(2004210, 1, "c9d6379e66ca8737ffb17de5f52a289094a0fef253746a049d15576d849d6235")
addappid(2193220)
addappid(2193220, 1, "b215faf14c32591707fbef62e913ce317843165ca9b2927ccd681a0509c2b817")
addappid(2371170)
addappid(2371170, 1, "1fcd77106389d142c555008bba4ce9bff600547c679de34c5193180067dbc949")
addappid(2455690)
addappid(2455690, 1, "aaca7608313f96a5a2ce8adc1e5ad98340690c6f2ed4c506d4efc67be45c2f31")
addappid(2569750)
addappid(2569750, 1, "27584c1ad2058a5cc6660a7728f2a7d7901d9ed31f8f6fe15d4500aac2554d32")
addappid(2579670)
addappid(2579670, 1, "ef02b23e6509e898231b08901860784e12be5be0480fec8e271171d7c79c1528")
addappid(2604420)
addappid(2604420, 1, "322d1b2e394c5b4a188fffc43809b8f8c4bb9c260e14a27c24ea217a4cb26a0c")
addappid(2611740)
addappid(2611740, 1, "72f023418f51891b17a771cd733b110c092a6a17d8dddbecc476f0fdc506fcfd")
addappid(2780800)
addappid(2780800, 1, "3e7a55f4a90a70ff249cbab7994485d13859bfb8922f22265b09b21f4b25b19c")
addappid(2780810)
addappid(2780810, 1, "c68b6cdbf16729474fb886f2a7d3a77f113ed7d4f606b0001144a95591035627")
addappid(2833100)
addappid(2833100, 1, "c4a281a6503a6911a8ed7f583a3bcfcd95738ed8f9302533c3fc53a24199ed5e")
addappid(2932420)
addappid(2932420, 1, "1bb65d2da60e4acf76f3539c02dc2a89ca727e99a4276f7c7dc3084abe451f46")
addappid(3034940)
addappid(3034940, 1, "6169b53b430db7a91db51a83ed73aa01c33f330c9f34ce1c67742a678b43b561")
addappid(3034950)
addappid(3034950, 1, "97726a24a42f14c92d1be5d998742e20c7dfaebe3c517719c0406100e472dbc1")
addappid(3035040)
addappid(3035040, 1, "265987b6be428d11dfc1ce48fabe6cd08e1382d83f8f4fea2b873f5bf04413cc")
addappid(3323350)
addappid(3323350, 1, "f052b8b9da688d69eb6b7d9162ddf68fb0caa23dcb84a22cbf5f4125399db031")
addappid(3323360)
addappid(3323360, 1, "3759b4df13b1da02928e0a58473807f4ddc07f9b1f3513dff867458136e36715")
addappid(3335300)
addappid(3335300, 1, "2a256b173394ae795423eeb99d57400944ea92248ee22379541c4f63b5e5273c")
addappid(3354860)
addappid(3354860, 1, "7ab4299e2db99a337ec4ecbda76dcd0530766e8c3790e8a0419e98f8847fa833")
addappid(3872920)
addappid(3872920, 1, "b8e6dce270a9c23586386a0b33b8815e9ca3dfaf0c0061353832ef483047ea1e")
addappid(3977520)
addappid(3977520, 1, "7aaa899d41f514cf7cb89c490327d090fd2b07fb94d058ead93b4656b71bb09b")
addappid(4159240)
addappid(4159240, 1, "904248995cb6ad9e37ff4571f34b9b6a7f9ad213b63aed13fda017cd070c8bc0")

addappid(3796990)
addappid(3809270)
addappid(3851260)
addappid(4400930)
```

### What happens

Due to the excessive number of manifests in Euro Truck Simulator 2, frequently requesting them via the WUDRM API can trigger the WUDRM API firewall and result in your IP being blocked. To prevent this, you can implement rate limiting when dealing with a large number of manifests.
You can also consider supporting the use of multiple Manifest APIs at the same time. For example, when the wudrm API is unavailable, you can automatically switch to the ManifestAPI:manifest.opensteamtool.com. This method may be more flexible when obtaining the list. When the wudrm API is blocked or cannot be accessed, you can automatically switch to the ManifestAPI:manifest.opensteamtool.com.

### Log files

_No response_

### Additional context

<img width="1414" height="764" alt="Image" src="https://github.com/user-attachments/assets/f9fcff48-52c0-4c14-902d-51c554210c6a" />

### Comments (2)

#### Comment 1 by `OpenSteam001` at `2026-06-06T16:02:32Z`

For now, I recommend using our official Manifest API: `manifest.opensteamtool.com`, since it does not currently have strict rate limiting for these manifest requests.

As for automatically switching to another Manifest API when the current one is unavailable, I think this is a reasonable idea, and I will consider it for future improvements.


#### Comment 2 by `Temlpe` at `2026-06-08T02:50:40Z`

In China, the official Manifest API’s real-world performance is unstable, so most users have switched to the wudrm API. Hope to realize the automatic switching function of Manifest API, thank you for your reply.

---

## Issue #100: [FEATURE] steam://install/oyunid komutu ile bulut üzerinden eklemek

- **State:** `closed` (`completed`)
- **Labels:** enhancement
- **Author:** `0rchi0`
- **Created:** `2026-06-06T17:56:52Z` | **Updated:** `2026-06-21T12:09:16Z` | **Closed:** `2026-06-21T12:09:16Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/100

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

Hello, instead of manually uploading a Lua file, is it possible to add a game instantly using the `steam://install/appid` command? Or is there a similar example in your project?

### Proposed solution

-

### Alternatives considered

-

### Additional context

-

### Comments (2)

#### Comment 1 by `Temlpe` at `2026-06-08T02:42:03Z`

The OST should only provide you with the unlock, not the corresponding Lua key.

#### Comment 2 by `OpenSteam001` at `2026-06-10T09:00:55Z`

not sure what exact behavior you want to achieve here.please describe it in more detail

---

## Issue #101: [FEATURE] Game Auto Update

- **State:** `closed` (`completed`)
- **Labels:** enhancement
- **Author:** `nimestyedits-oss`
- **Created:** `2026-06-07T16:19:58Z` | **Updated:** `2026-06-10T08:59:32Z` | **Closed:** `2026-06-10T08:59:32Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/101

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

when the game release new patch/version, opensteamtool doesnt detect the new patch, it stay on same version, no update button, for example, i put .lua for v1, i download the game on v1, then theres new patch v1.1, OST doesnt detect v1.1, and stay on v1 version, so i need to add newest .lua for v1.1, then OST will show update button, so thats the only way i can update game to latest

tested on stool, i replace OST .dll to stools .dll, stools can detect update v1.1 without updating .lua and show the update button, yes i know right now error "no internet connection" and need to manually copy .manifest to depotcache

is this just me that dont get auto update for opensteamtool? or is this feature not here yet on OST?

### Proposed solution

able to detect game update version to latest patch, like stools, without needing to add newest .lua, also auto download .manifest and put it in depotcache, so stools "no internet connection" issue is gone

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (3)

#### Comment 1 by `h0kd33` at `2026-06-07T19:13:04Z`

OST supports manifest binding, while ST's manifest binding function is no longer working
Please try changing setManifestid (which binds the manifest) in your .lua file to --setManifestid (which doesn't bind the manifest)

I just tested changing the manifest binding of an installed game (older version) to the unbound manifest while Steam is open
Updates don't seem to work (the update button doesn't appear); you need to restart Steam for the update button to appear

#### Comment 2 by `nimestyedits-oss` at `2026-06-08T03:18:59Z`

ahh yes adding -- solve the update issue, thank you!

#### Comment 3 by `OpenSteam001` at `2026-06-10T08:59:32Z`

not an ost issue,closing as this is caused by the lua manifest binding.

---

## Issue #102: [BUG] OST v1.4.7 Debug: Issue with modifying the .lua binding manifest while Steam is open

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `h0kd33`
- **Created:** `2026-06-08T16:22:47Z` | **Updated:** `2026-06-13T12:04:15Z` | **Closed:** `2026-06-13T12:04:15Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/102

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1780352834

### Windows version

Windows 11 25H2 (26200.8457)

### Describe the bug

While Steam is open, modify the .lua binding manifest of the installed game (old version) to an unbound manifest
The update will not take effect; you need to restart Steam for the update to take effect

### Steps to reproduce

1. Install an older version of the game .lua is the binding manifest -> setManifestid (01.png)
2. After the game is installed, modify .lua to an unbound manifest -> --setManifestid (02.png) updates will not take effect
3. Try changing the game update options in Steam -> from the global setting "Only update when launching the game" to "Immediately download updates" (03.png) The update does not take effect
4. Try deleting the .lua file that is unbound manifest and then adding it again; the update will not take effect
5. After restarting Steam, the update will take effect (04.png)

### Expected behavior

While Steam is open, modify the .lua binding manifest of the installed game (old version) to an unbound manifest
The update will take effect; no Steam restart is required

### Actual behavior

While Steam is open, modify the .lua binding manifest of the installed game (old version) to an unbound manifest
The update will not take effect; you need to restart Steam for the update to take effect

### Log files

https://mega.nz/folder/aawhQToa#odwB0_77_k6blls5mrYt-Q

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (6)

#### Comment 1 by `h0kd33` at `2026-06-09T07:41:59Z`

In the second test, while Steam is open, after modifying the .lua file to not be bound to the manifest, it was confirmed that the actually downloaded .manifest file was bound to the manifest

1. With Steam is open, add .lua binding manifest -> setManifestid(2114741, "466708966389785670")
2. Then change the bound manifest to the unbound manifest -> --setManifestid(2114741, "466708966389785670")
3. Install the game and confirm that the downloaded .manifest file in the depotcache folder is the bound manifest 466708966389785670, not the public branch manifest 24047744758957954 (01.png)
4. After restarting Steam, confirm that the .manifest downloaded during the update is from the public branch, file 24047744758957954 (02.png & 03.png)
https://mega.nz/folder/TbRxATrB#RFfkeyvlqAUU1pcg_liEhA

#### Comment 2 by `h0kd33` at `2026-06-09T21:12:30Z`

Binding manifest and Non-Binding manifest Switching (Modification) Cross-Test (Test while Steam is open and without restarting Steam)

1. setManifestid -> 2. setManifestid -> 3. --setManifestid -> 4. setManifestid -> 5. --setManifestid

If the .manifest files downloaded into the depotcache folder in steps 1, 2, and 4 are all correct, it means that the .lua binding manifest functions properly when switching only between binding manifest (setManifestid -> setManifestid) without switching to a non-binding manifest

Confirm that when switching (modifying) from a binding manifest to a non-binding manifest, the issue of --setManifestid (non-binding manifest) not being applied occurs (this issue appears when Steam is open and has not been restarted). If Steam is restarted, --setManifestid (non-binding manifest) will be applied

1. Create a new .lua binding manifest -> setManifestid(2114741, "466708966389785670")  
   Confirm that the .manifest downloaded into the depotcache folder is 466708966389785670 (01.png)  
   Delete the game  
   Delete the .lua file
2. Create another .lua binding manifest -> setManifestid(2114741, "24047744758957954")  
   Confirm that the .manifest downloaded into the depotcache folder is 24047744758957954 (02.png)  
   Delete the game  
   Delete the .lua file
3. Create another .lua non-binding manifest -> --setManifestid(2114741, "466708966389785670")  
   Confirm that the .manifest downloaded into the depotcache folder is 24047744758957954 (possibly leftover from step 2, indicating that --setManifestid was not applied) (03.png)  
   Delete the game  
   Delete the .lua file
4. Create another .lua binding manifest -> setManifestid(2114741, "466708966389785670")  
   Confirm that the .manifest downloaded into the depotcache folder is 466708966389785670 (04.png)  
   Delete the game  
   Delete the .lua file
5. Create another .lua non-binding manifest -> --setManifestid(2114741, "466708966389785670")  
   Confirm that the .manifest downloaded into the depotcache folder is 466708966389785670 (confirming it is leftover from step 4 and that --setManifestid was not applied) (05.png)  
   Delete the game  
   Restart Steam  
   Confirm that the .manifest downloaded into the depotcache folder is 24047744758957954

https://mega.nz/folder/HaIyTSiS#PKvGvrTz09maEoCI1Xmj5Q

#### Comment 3 by `OpenSteam001` at `2026-06-10T08:57:47Z`

Thanks for the detailed test.

The previous design did not consider hot reload behavior for `setManifestid`. I’ll add support for this in the next version.


#### Comment 4 by `OpenSteam001` at `2026-06-12T01:55:17Z`

ple try the build from #109

#### Comment 5 by `h0kd33` at `2026-06-12T08:25:42Z`

> ple try the build from [#109](https://github.com/OpenSteam001/OpenSteamTool/pull/109)

OST Debug pr109 & Steam v1781041600 Network connection issue
During the first download test, there was a network connection issue (01.png)
Switching between "opensteamtool" -> "wudrm" -> "steamrun" in the [manifest] was ineffective
After closing Steam, copying dwmapi.dll, OpenSteamTool.dll, and xinput1_4.dll to the Steam root directory again, and then restarting Steam, the download worked normally
A network connection issue also occurred previously when testing setManifestid (OST v1.4.7 & Steam v1780352834)

OST Debug pr109 & Steam v1781041600 The test has been fixed
The second test of setManifestid, including modification, overwriting, update after installation, and downgrade update, the test has been fixed
https://mega.nz/folder/2X5EgRAT#Z64lYNyH2UyZ-50yKiFCVg

#### Comment 6 by `OpenSteam001` at `2026-06-13T03:54:20Z`

@h0kd33 
Thanks for the logs. I checked this further.

The manifest provider switch itself is working. Your main.log shows the config was reloaded from `opensteamtool` to `wudrm`, then `steamrun`, then back to `opensteamtool`. In a normal run, this can be confirmed clearly in manifest.log, for example by lines like `Manifest opensteamtool status=200` or `Manifest wudrm status=200`, or by packet capture.

This specific “No network connection” case does not look like a provider issue. Your `netpacket.log` shows Steam was receiving CM responses such as `Authentication.BeginAuthSessionViaQR#1`, `Authentication.PollAuthSessionStatus#1`, `ContentServerDirectory.GetManifestRequestCode#1`, and `ContentServerDirectory.GetServersForSteamPipe#1`, so Steam did communicate with CM.

The unusual part is that the corresponding client-to-CM send packets were not captured by OpenSteamTool in that session. For example, I would normally expect to see outgoing messages such as `k_EMsgServiceMethodCallFromClientNonAuthed(9804)`, `k_EMsgClientLogon(5514)`, and later `k_EMsgServiceMethodCallFromClient(151)`. In your log, those send-side messages are missing, so `Hooks_NetPacket_Manifest::HandleSend()` was never reached and OpenSteamTool could not inject the manifest request code.

I plan to refactor the netpacket layer later to make this path easier to diagnose and handle more robustly.

---

## Issue #103: 什么时候可以出切号授权，这个是最重要的，是否需要赞助

- **State:** `closed` (`completed`)
- **Labels:** enhancement
- **Author:** `ggtt777123-pixel`
- **Created:** `2026-06-09T05:43:45Z` | **Updated:** `2026-06-13T12:04:14Z` | **Closed:** `2026-06-13T12:04:14Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/103

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

什么时候可以出切号授权，这个是最重要的，是否需要赞助？？麻烦你展示下打赏码

### Proposed solution

什么时候可以出切号授权，这个是最重要的，是否需要赞助？？麻烦你展示下打赏码

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (2)

#### Comment 1 by `OpenSteam001` at `2026-06-10T08:55:59Z`

I’m planning to finish the part this weekend. Sorry for the delay, I’ve been a bit busy recently.

I don’t have any plans for donations at the moment, but thanks for the support!

#### Comment 2 by `OpenSteam001` at `2026-06-12T01:54:46Z`

please try the build from #109

---

## Issue #104: [BUG] denuvo 88500005

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `SYS-0xA7`
- **Created:** `2026-06-09T12:44:16Z` | **Updated:** `2026-06-14T00:00:15Z` | **Closed:** `2026-06-14T00:00:15Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/104

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

stabel 1780352834

### Windows version

win 11

### Describe the bug

I created a Lua script using an extracted ticket for Denuvo-protected games.

I'm sure the ticket is correct. It worked with Pragmata, but it did not work with 007 First Light or Crimson Desert.

I also checked the registry, and both the AppTicket and eTicket appear to be written correctly.

I tried multiple different tickets, but it still didn't work.

I shared the error below.




Also, this is unrelated to the topic, but I think you should improve OnlineFix much more. It doesn't work in some games—in fact, it hardly works in almost any of them. If this feature actually worked properly, it would be excellent.

### Steps to reproduce

Place the required DLL files in the Steam root directory.
Configure the Lua script with the target AppID and extracted ticket.
Set both AppTicket and eTicket using setAppTicket() and setETicket().
Launch Steam and start the game.
Observe that Denuvo authentication fails with error code 88500005.

### Expected behavior

The game should launch successfully after setting a valid AppTicket and eTicket. Since the same method and ticket extraction process worked with Pragmata, I expected 007 First Light and Crimson Desert to accept the ticket and proceed normally without returning a Denuvo error.

### Actual behavior

The game fails during the Denuvo authentication stage and returns error code 88500005. The AppTicket and eTicket appear to be written correctly in the registry, and multiple extracted tickets were tested, but the result remains the same. The issue only occurs with certain Denuvo-protected games, while others (such as Pragmata) work correctly using the same setup.

### Log files

[winhttp.log](https://github.com/user-attachments/files/28839762/winhttp.log)
[achievement.log](https://github.com/user-attachments/files/28839755/achievement.log)
[decryptionkey.log](https://github.com/user-attachments/files/28839750/decryptionkey.log)
[ipc.log](https://github.com/user-attachments/files/28839759/ipc.log)
[keyvalue.log](https://github.com/user-attachments/files/28839752/keyvalue.log)
[main.log](https://github.com/user-attachments/files/28839751/main.log)
[manifest.log](https://github.com/user-attachments/files/28839756/manifest.log)
[misc.log](https://github.com/user-attachments/files/28839763/misc.log)
[netpacket.log](https://github.com/user-attachments/files/28839760/netpacket.log)
[onlinefix.log](https://github.com/user-attachments/files/28839753/onlinefix.log)
[package.log](https://github.com/user-attachments/files/28839754/package.log)
[pics.log](https://github.com/user-attachments/files/28839761/pics.log)
[richpresence.log](https://github.com/user-attachments/files/28839757/richpresence.log)
[steamui.log](https://github.com/user-attachments/files/28839758/steamui.log)


### Lua configuration (if relevant)

```lua
addappid(3768760)
addappid(3950810)
addappid(3950820)
addappid(3950830)
addappid(3950850)
addappid(3950870)
addappid(3950880)
addappid(3950900)
addappid(3950910)
addappid(3950930)
addappid(3954230)
addappid(3954250)
addappid(3954260)
addappid(3986520)
addappid(4521800)
addappid(4521810)
addappid(4521820)
addappid(4521830)
addappid(4521840)
addappid(4601250)
addappid(4626160)
addappid(4707780)
addappid(3768761,0,"8284c5e8921ec5acbe53f4d45af0260905841dc698ca179dd218ce5a2657ef09")


setAppTicket(3768760, "xxx")

setETicket(3768760, "yyy")
```

### Additional context

<img width="537" height="199" alt="Image" src="https://github.com/user-attachments/assets/203af538-fb04-45c3-a7bc-8be436693bf1" />



### Comments (15)

#### Comment 1 by `Temlpe` at `2026-06-09T14:02:12Z`

It’s possible that the account you used to obtain the license no longer has any available slots, as Denuvo limits each account to five slots.

Additionally, the Ticket you provided in Lua is xxx, yyy, which is clearly not a valid Ticket.

#### Comment 2 by `SYS-0xA7` at `2026-06-09T16:17:09Z`

I’m aware of the daily limit of 5 devices, and there are currently fewer than 5 devices associated with the account. As far as I remember, the error message shown when the 5-device limit is reached is different. If there are any other restrictions besides the 5-device limit, could you explain them in a bit more detail?
Also, I used "xxx" and "yyy" because I preferred not to share the actual ticket details.

#### Comment 3 by `OpenSteam001` at `2026-06-10T09:08:36Z`

Thank you for the detailed issue report. Please set the log level to `debug` in `opensteamtool.toml`, then reproduce the issue and upload the new logs.

#### Comment 4 by `SYS-0xA7` at `2026-06-11T13:10:29Z`

I updated the log files


#### Comment 5 by `SYS-0xA7` at `2026-06-11T13:58:41Z`

I also tried it without the DLCs, and it still didn't work.

#### Comment 6 by `OpenSteam001` at `2026-06-11T14:32:10Z`

Thanks for the report.

Based on the logs you provided, the eTicket itself looks fine and appears to be written correctly. I don’t currently see an obvious issue on the OpenSteamTool side with the ticket handling.

Do you know whether the eTicket was used within Denuvo’s validity window? As far as I know, Denuvo has a roughly 30-minute time window for the generated eTicket. If the ticket is older than that, Denuvo authentication may fail with error `88500005`, even if the AppTicket/eTicket data itself is correct.

Could you try again with a freshly generated eTicket and make sure it is used immediately after extraction?


#### Comment 7 by `SYS-0xA7` at `2026-06-11T14:37:19Z`

I know, yes, that's why I recreated the ticket and tried many times, and the same error occurred again. I think there's a different problem. 

#### Comment 8 by `SYS-0xA7` at `2026-06-11T14:46:42Z`

Perhaps the game is giving an error because the Steam ID in the ticket doesn't match the Steam ID of the account currently active on Steam?

#### Comment 9 by `OpenSteam001` at `2026-06-11T14:56:37Z`

> Perhaps the game is giving an error because the Steam ID in the ticket doesn't match the Steam ID of the account currently active on Steam?

The spoofed SteamID from the registry is `76561198711743417`, located at:

`HKCU\Software\Valve\Steam\Apps\3768760\SteamID`

Is the SteamID inside the extracted eTicket the same as this one?


#### Comment 10 by `SYS-0xA7` at `2026-06-11T15:57:07Z`

> > Perhaps the game is giving an error because the Steam ID in the ticket doesn't match the Steam ID of the account currently active on Steam?
> 
> The spoofed SteamID from the registry is `76561198711743417`, located at:
> 
> `HKCU\Software\Valve\Steam\Apps\3768760\SteamID`
> 
> Is the SteamID inside the extracted eTicket the same as this one?


There was no value named SteamID in the place you mentioned. When I created one and entered it, a different problem occurred. It says "Try again in 24 hours, a problem occurred." It might be because I sent too many requests. I'll try again later.

#### Comment 11 by `OpenSteam001` at `2026-06-12T03:31:19Z`

@WolfGames156 
Sorry, I may not have described it clearly.

I don’t mean that there should be a registry key/path named:

`HKCU\Software\Valve\Steam\Apps\3768760\SteamID`

What I mean is:

Registry key/path:

`HKCU\Software\Valve\Steam\Apps\3768760`

Value name under that key:

`SteamID`

Value type:

`REG_SZ`

Value data:

`76561198711743417`

According to your log, OpenSteamTool read this `SteamID` value successfully:

`GetSpoofSteamID for AppId 3768760: SteamID REG_SZ -> 0x11000012CCAA3B9(76561198711743417)`

So I want to confirm: is the SteamID inside the extracted eTicket also `76561198711743417`? In other words, was the eTicket extracted from the same Steam account?


#### Comment 12 by `Temlpe` at `2026-06-12T03:35:52Z`

For example, the account SteamID for extracting Ticket is 76561198711743417, and you need to write this value into the corresponding registry.

#### Comment 13 by `SYS-0xA7` at `2026-06-12T07:47:45Z`

yea 76561198711743417 this id same with extracted ticket steam account

#### Comment 14 by `JackRipper-Rips` at `2026-06-12T18:32:00Z`

the 00005 is usually when a ticket has become invalid, this is often caused by things like windows updates, game updates, bios changes or even sometimes force closing the game.

#### Comment 15 by `OpenSteam001` at `2026-06-13T02:57:29Z`

@WolfGames156 
After comparing the logs, I noticed something important.

Before rewriting the ticket, the game received this eTicket:

```log
[2026-06-11 16:06:27.227] [debug] [tid=12304] [Hooks_IPC_ISteamUser.cpp:106 `anonymous-namespace'::HandlerPost_IClientUser_GetEncryptedAppTicket()] GetEncryptedAppTicket: AppId=3768760 GetEncryptedAppTicketResp{returnValue=1 pcbTicket=207 pTicket(207B)=hex[
  0000: 08 02 10 e6 ea f0 4d 18 00 20 90 01 2a c0 01 48
  0010: 7c 8f 14 c5 fd d2 c2 5b 70 24 b8 74 8a fb b2 fd
  0020: 08 5b 06 99 5f ca 52 12 9e a2 87 b0 25 4c cd 19
  0030: 27 19 a1 4a 24 e6 f4 fe d3 41 ab fa 49 58 78 fa
  0040: 1a c4 69 10 61 67 8d b5 32 77 00 55 1e 23 db de
  0050: 1f 43 04 31 8a aa f1 90 df f4 89 19 6d 03 e9 7c
  0060: 0f 1f 95 b8 57 9e fa a3 e8 ab 7f 7e 4c 11 14 31
  0070: 45 5e 10 62 7b e4 1e a9 2e a1 ad 9f 55 d9 ff 14
  0080: 01 c4 7a 4d e8 05 ff b7 e0 d0 d2 1c 07 8c 09 c9
  0090: c6 d4 29 c3 59 a5 79 e4 ce 46 f1 2d c1 b2 03 ee
  00a0: 59 2d 2c 61 1d 4d 1c 5a 16 a0 8b ee 18 a3 7e 62
  00b0: b1 a8 7d d8 56 c7 bf 3d 1e b1 36 4d 52 a5 75 46
  00c0: 1e 1d 4e f6 fe d8 4c 06 fe c0 3d 0c d2 d3 2d
]}
```

Then OpenSteamTool wrote the AppTicket and eTicket again:

```log
[2026-06-11 16:07:35.119] [info] [tid=15380] [AppTicket.cpp:174 AppTicket::WriteAppOwnershipTicket()] Wrote AppTicket for AppId 3768760 (244 bytes)
[2026-06-11 16:07:35.119] [info] [tid=15380] [AppTicket.cpp:193 AppTicket::WriteEncryptedTicket()] Wrote ETicket for AppId 3768760 (207 bytes)
[2026-06-11 16:07:41.739] [info] [tid=15380] [AppTicket.cpp:174 AppTicket::WriteAppOwnershipTicket()] Wrote AppTicket for AppId 3768760 (244 bytes)
[2026-06-11 16:07:41.739] [info] [tid=15380] [AppTicket.cpp:193 AppTicket::WriteEncryptedTicket()] Wrote ETicket for AppId 3768760 (207 bytes)
```

After that, the game still received the exact same 207-byte eTicket:

```log
[2026-06-11 16:07:57.268] [debug] [tid=12304] [Hooks_IPC_ISteamUser.cpp:106 `anonymous-namespace'::HandlerPost_IClientUser_GetEncryptedAppTicket()] GetEncryptedAppTicket: AppId=3768760 GetEncryptedAppTicketResp{returnValue=1 pcbTicket=207 pTicket(207B)=hex[
  0000: 08 02 10 e6 ea f0 4d 18 00 20 90 01 2a c0 01 48
  0010: 7c 8f 14 c5 fd d2 c2 5b 70 24 b8 74 8a fb b2 fd
  0020: 08 5b 06 99 5f ca 52 12 9e a2 87 b0 25 4c cd 19
  0030: 27 19 a1 4a 24 e6 f4 fe d3 41 ab fa 49 58 78 fa
  0040: 1a c4 69 10 61 67 8d b5 32 77 00 55 1e 23 db de
  0050: 1f 43 04 31 8a aa f1 90 df f4 89 19 6d 03 e9 7c
  0060: 0f 1f 95 b8 57 9e fa a3 e8 ab 7f 7e 4c 11 14 31
  0070: 45 5e 10 62 7b e4 1e a9 2e a1 ad 9f 55 d9 ff 14
  0080: 01 c4 7a 4d e8 05 ff b7 e0 d0 d2 1c 07 8c 09 c9
  0090: c6 d4 29 c3 59 a5 79 e4 ce 46 f1 2d c1 b2 03 ee
  00a0: 59 2d 2c 61 1d 4d 1c 5a 16 a0 8b ee 18 a3 7e 62
  00b0: b1 a8 7d d8 56 c7 bf 3d 1e b1 36 4d 52 a5 75 46
  00c0: 1e 1d 4e f6 fe d8 4c 06 fe c0 3d 0c d2 d3 2d
]}
```

The eTicket before and after rewriting is identical, I strongly suspect that the account used to extract the eTicket may not actually own AppId `3768760`.

Please confirm that the account used to extract the eTicket really owns this game.


---

## Issue #106: [FEATURE] MAYBE A GUI

- **State:** `closed` (`completed`)
- **Labels:** enhancement
- **Author:** `Baba-code-star`
- **Created:** `2026-06-10T14:26:54Z` | **Updated:** `2026-06-15T12:03:05Z` | **Closed:** `2026-06-15T12:03:05Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/106

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

No GUI

### Proposed solution

Hi i think it could be cool if the app can have a gui it would be more easier to use . 

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (9)

#### Comment 1 by `Baba-code-star` at `2026-06-10T15:13:16Z`

yes i already look this repo https://github.com/rev2ret/OpenSteamTool-GUI but its not working at all i keep getting the error of the steam build dont work

#### Comment 2 by `oraphiio` at `2026-06-12T07:58:34Z`

also this gui uses the wudrm from the red country. is it safe?
https://github.com/Hegxib/SteamTools-Deep-Analyze

or is it another backdoor for hackers through the manifest downloader?

#### Comment 3 by `ghost` at `2026-06-12T23:37:46Z`

> also this gui uses the wudrm from the red country. is it safe? https://github.com/Hegxib/SteamTools-Deep-Analyze
> 
> or is it another backdoor for hackers through the manifest downloader?

That "report" is purposeful misinformation. Multiple different parts of the "report" consist of analysis right up to the part where things look scary and end analysis right there rather than continuing the analysis to see _why_ ST touches X. You can ignore it.

#### Comment 4 by `Temlpe` at `2026-06-13T00:42:00Z`

> also this gui uses the wudrm from the red country. is it safe? https://github.com/Hegxib/SteamTools-Deep-Analyze
> 
> or is it another backdoor for hackers through the manifest downloader?

Because wudrm is the API it developed.

#### Comment 5 by `OpenSteam001` at `2026-06-13T08:29:26Z`

no such plan

#### Comment 6 by `rev2ret` at `2026-06-13T17:17:20Z`

Hi @Baba-code-star! The issue with the GUI fork throwing "steam build dont work" / crashing on recent Steam builds (specifically build 1781041600) has been fully resolved. 

We've updated the memory signatures to resolve collisions, fixed the DLL path resolution bug (which failed depending on how Steam was launched), and fixed a bug that kept added games invisible in the library by correcting the size tracking on the vector. Additionally, we added an **Unpatch** button so you can cleanly remove/restore the patch files directly from the GUI.

You can download the updated release here: https://github.com/rev2ret/OpenSteamTool-GUI/releases/tag/v1.1


#### Comment 7 by `dmagicone` at `2026-06-14T20:54:28Z`

You are welcome to try my UI. I've used it for a while personally and with a friend. I only decided to share it after seeing this ticket a few days ago. It's basic but fits our needs.  https://github.com/dmagicone/OpenSteamTool-UI

#### Comment 8 by `Baba-code-star` at `2026-06-14T20:56:37Z`

@dmagicone send some picture here

#### Comment 9 by `dmagicone` at `2026-06-14T21:10:00Z`

> [@dmagicone](https://github.com/dmagicone) send some picture here

<img width="731" height="299" alt="Image" src="https://github.com/user-attachments/assets/24b1121e-89a9-4531-ae27-d034cca5f61b" />

Has a game list pop-out for the luas that are installed, where you can see and delete.



---

## Issue #107: [BUG] BUILD NOT SUPPORTED

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `Baba-code-star`
- **Created:** `2026-06-10T15:58:10Z` | **Updated:** `2026-06-12T01:57:44Z` | **Closed:** `2026-06-12T01:57:44Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/107

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1780352834

### Windows version

_No response_

### Describe the bug

<img width="572" height="357" alt="Image" src="https://github.com/user-attachments/assets/0a04fa9f-bd4c-4e96-babe-471081e9b5aa" />

### Steps to reproduce

i just follow the normal step

### Expected behavior

to work

### Actual behavior

not working

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (17)

#### Comment 1 by `Baba-code-star` at `2026-06-10T16:13:27Z`

and is it possible to add auto update ?

#### Comment 2 by `xv0t` at `2026-06-10T18:31:08Z`

not a bug, it's your responsibility to keep steam from updating, especially since this project is very WIP (same with people using these tools in beta, it's prone to break)
you can do it by creating a steam.cfg file in the root folder containing this:
```
BootStrapperInhibitAll=enable 
BootStrapperForceSelfUpdate=disable 
```


#### Comment 3 by `Baba-code-star` at `2026-06-10T18:41:13Z`

oh ok thank for the information , so its impossible for me to get an older version or smthg else ?

#### Comment 4 by `Baba-code-star` at `2026-06-10T18:45:37Z`

and do you know wich steam version i need to get ?

#### Comment 5 by `xingshuntong` at `2026-06-10T19:36:07Z`

I ran into this problem today too. As it happens, my other computer hasn't been updated, and this version works. https://github.com/xingshuntong/steamclient/tree/20260602

#### Comment 6 by `Baba-code-star` at `2026-06-10T19:45:50Z`

i  correctly replace these 3 dll but still got 

<img width="582" height="358" alt="Image" src="https://github.com/user-attachments/assets/a846c31c-0fe7-41fc-a9e8-acc9a2bb89e5" />

#### Comment 7 by `xingshuntong` at `2026-06-10T19:59:10Z`

This version has no problem, can only wait for the author to reply.

<img width="497" height="300" alt="Image" src="https://github.com/user-attachments/assets/66999110-05c8-4c5e-b15f-dfd6a2c36aab" />

#### Comment 8 by `Baba-code-star` at `2026-06-10T20:01:15Z`

hum strange i will try again and can you help me because i dont understand how to add game i only have .lua and some .manifest

#### Comment 9 by `xingshuntong` at `2026-06-10T20:10:44Z`

The author provided a detailed tutorial. You can ask AI to tell you how to do it.

#### Comment 10 by `Baba-code-star` at `2026-06-10T20:11:52Z`

yep i did it but same error

#### Comment 11 by `jackazoug` at `2026-06-10T22:20:14Z`

use wayback machine to reroll to a previous update. Create a steam shortcut and add this to the end in properties -> Target:.  -forcesteamupdate -forcepackagedownload -overridepackageurl http://web.archive.org/web/20260603000000if_/media.steampowered.com/client -exitsteam . This rerolls back to the June 2nd 2026 patch. You can then run steam normally and delete the shortcut after it's finished.

#### Comment 12 by `Baba-code-star` at `2026-06-10T22:21:33Z`

yep already did ts but i think i just didnt update the dll so let me do it


#### Comment 13 by `Baba-code-star` at `2026-06-10T22:24:38Z`

yep 

#### Comment 14 by `jackazoug` at `2026-06-10T22:31:33Z`

> yep already did ts but i think i just didnt update the dll so let me do it

what updated dll? I didn't do that and just rerolled back and it works 

#### Comment 15 by `Baba-code-star` at `2026-06-10T22:32:43Z`

ye i already rerolled back but i forgot to update the 3 dll

#### Comment 16 by `Baba-code-star` at `2026-06-11T13:49:58Z`

yep its working i just updated the dll and its working perfeclty ( btw i use open steam tool gui the fork )

#### Comment 17 by `OpenSteam001` at `2026-06-12T01:57:39Z`

please use the latest version

---

## Issue #111: [BUG] Double-click steam.exe to launch it, but the graphical login interface does not appear—only the background Steam process is running

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `zyw19871007`
- **Created:** `2026-06-12T01:26:51Z` | **Updated:** `2026-06-16T05:00:12Z` | **Closed:** `2026-06-16T05:00:12Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/111

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1779486452  and 1781041600

### Windows version

win10 22h2

### Describe the bug

After placing the three DLL files as instructed, this issue occurred. Everything works normally once dwmapi.dll is removed.



### Steps to reproduce

I tested launching steam.exe with the following methods:
1. When starting steam.exe via Python subprocess, the login interface appears normally after packaging with PyInstaller, but fails to show when running the raw Python code.
2. When launching steam.exe using C# process calls, the login interface does not display whether running the source code or the compiled program.

### Expected behavior

Double-click steam.exe to launch it and  show  the graphical login interface

### Actual behavior

 the graphical login interface does not appear—only the background Steam process is running

### Log files

[logs.zip](https://github.com/user-attachments/files/28861125/logs.zip)
[opensteamtool.zip](https://github.com/user-attachments/files/28861126/opensteamtool.zip)

### Lua configuration (if relevant)

```lua

```

### Additional context

<img width="1023" height="67" alt="Image" src="https://github.com/user-attachments/assets/461812e6-90aa-462c-ab33-072b4b896a14" />

<img width="398" height="224" alt="Image" src="https://github.com/user-attachments/assets/0e810d43-b03d-47ac-84e1-0f06fd8c9ce9" />
The steamwebhelper process appears intermittently and then disappears shortly after.
Could this be caused by some security policy of steam.exe? What should I do next to locate the root cause?

### Comments (6)

#### Comment 1 by `OpenSteam001` at `2026-06-13T08:50:16Z`

Thanks for the report.

Could you confirm whether this also happens when manually double-clicking steam, or only when launching Steam through Python/C# code?

If it only happens with code-based launching, please provide a minimal demo of the Python/C# launch code.

I checked the OpenSteamTool log, but did not find anything obvious. The Steam logs are quite much, so I have not fully analyzed them yet.

Could you try one more test?

After Steam is running in the background, open Task Manager and terminate the Steam Client WebHelper process, but do not terminate steam.exe.

Normally, Steam should detect this and restart steamwebhelper.exe, and the GUI should appear again. Please check whether Steam can restore the WebHelper process correctly in your case.


#### Comment 2 by `rev2ret` at `2026-06-13T17:17:12Z`

The root cause of this issue on Steam build `1781041600` is due to **signature collisions** and a **working directory path resolution bug** in the sideloaded DLLs:

1. **Signature Collisions**: In build `1781041600`, the signature patterns for `CUtlMemoryGrow`, `MarkLicenseAsChanged`, and `BBuildAndAsyncSendFrame` matched multiple functions inside `steamclient64.dll`. This resulted in hook collisions and memory corruption, causing Steam to crash/hang silently on startup.
   - We updated `src/Hook/Patterns.h` in our fork with unique signature patterns:
     - `CUtlMemory::Grow`: `"40 56 48 83 EC 30 8B 41 0C"` (RVA `0xCCB110`).
     - `MarkLicenseAsChanged`: `"48 89 5C 24 20 89 54 24 10 55 56 57 48 83 EC 20"` (RVA `0x9C3E90`).
     - `BBuildAndAsyncSendFrame`: `"48 8B C4 55 48 8D 68 A1 48 81 EC C0 00 00 00 48 89 70 18"` (RVA `0xD16890`).

2. **DLL Directory Path Resolution**: The DLL was resolving the patch folder using `GetCurrentDirectoryA()`. When Steam is launched from other locations (like python/C# processes or launchers), the working directory differs, causing the DLL to fail to locate `diversion.dll` or log files.
   - We resolved this by replacing `GetCurrentDirectoryA()` with a helper that dynamically retrieves the path of the injected DLL module using `GetModuleFileNameA()`.

3. **Invisible Library Games**: We also resolved a bug in `Hooks_Package.cpp` and `Hooks_Misc.cpp` where newly added App IDs grew the vector but did not increment the `m_Size` field, keeping added games invisible in the Steam UI.
   - Fixed by explicitly setting `AppIdVec.m_Size = oldSize + numToAdd` inside the hooks.

If you are using the GUI frontend fork, all these fixes have been built and compiled into the latest **v1.1 Release** of [OpenSteamTool-GUI](https://github.com/rev2ret/OpenSteamTool-GUI), which also features a new **Unpatch** button to cleanly remove/restore sideloaded files:
👉 https://github.com/rev2ret/OpenSteamTool-GUI/releases/tag/v1.1


#### Comment 3 by `zyw19871007` at `2026-06-15T00:55:16Z`

> Thanks for the report.
> 
> Could you confirm whether this also happens when manually double-clicking steam, or only when launching Steam through Python/C# code?
> 
> If it only happens with code-based launching, please provide a minimal demo of the Python/C# launch code.
> 
> I checked the OpenSteamTool log, but did not find anything obvious. The Steam logs are quite much, so I have not fully analyzed them yet.
> 
> Could you try one more test?
> 
> After Steam is running in the background, open Task Manager and terminate the Steam Client WebHelper process, but do not terminate steam.exe.
> 
> Normally, Steam should detect this and restart steamwebhelper.exe, and the GUI should appear again. Please check whether Steam can restore the WebHelper process correctly in your case.

this also happens when manually double-clicking steam. Among all the issues, the steamwebhelper.exe process keeps appearing and disappearing on its own in a recurring loop.  In python，just subprocess.Popen([path]) and packaged，start steam ok. In  c#, all test failed(Process.Start + UseShellExecute=true、Process.Start + UseShellExecute=false、CreateProcess API、ShellExecuteEx API、cmd.exe /c start、PowerShell Start-Process、CreateProcessAsUser API、Launch via explorer.exe、Launch via rundll32、Launch via wmic) 

#### Comment 4 by `zyw19871007` at `2026-06-15T01:02:33Z`

> The root cause of this issue on Steam build `1781041600` is due to **signature collisions** and a **working directory path resolution bug** in the sideloaded DLLs:
> 
> 1. **Signature Collisions**: In build `1781041600`, the signature patterns for `CUtlMemoryGrow`, `MarkLicenseAsChanged`, and `BBuildAndAsyncSendFrame` matched multiple functions inside `steamclient64.dll`. This resulted in hook collisions and memory corruption, causing Steam to crash/hang silently on startup.
>    
>    * We updated `src/Hook/Patterns.h` in our fork with unique signature patterns:
>      
>      * `CUtlMemory::Grow`: `"40 56 48 83 EC 30 8B 41 0C"` (RVA `0xCCB110`).
>      * `MarkLicenseAsChanged`: `"48 89 5C 24 20 89 54 24 10 55 56 57 48 83 EC 20"` (RVA `0x9C3E90`).
>      * `BBuildAndAsyncSendFrame`: `"48 8B C4 55 48 8D 68 A1 48 81 EC C0 00 00 00 48 89 70 18"` (RVA `0xD16890`).
> 2. **DLL Directory Path Resolution**: The DLL was resolving the patch folder using `GetCurrentDirectoryA()`. When Steam is launched from other locations (like python/C# processes or launchers), the working directory differs, causing the DLL to fail to locate `diversion.dll` or log files.
>    
>    * We resolved this by replacing `GetCurrentDirectoryA()` with a helper that dynamically retrieves the path of the injected DLL module using `GetModuleFileNameA()`.
> 3. **Invisible Library Games**: We also resolved a bug in `Hooks_Package.cpp` and `Hooks_Misc.cpp` where newly added App IDs grew the vector but did not increment the `m_Size` field, keeping added games invisible in the Steam UI.
>    
>    * Fixed by explicitly setting `AppIdVec.m_Size = oldSize + numToAdd` inside the hooks.
> 
> If you are using the GUI frontend fork, all these fixes have been built and compiled into the latest **v1.1 Release** of [OpenSteamTool-GUI](https://github.com/rev2ret/OpenSteamTool-GUI), which also features a new **Unpatch** button to cleanly remove/restore sideloaded files: 👉 https://github.com/rev2ret/OpenSteamTool-GUI/releases/tag/v1.1

No steam.exe process is running in the background, and the tools remain stuck at this point.

<img width="875" height="669" alt="Image" src="https://github.com/user-attachments/assets/a490ddfe-8622-41b4-9bd1-9d03abf02a69" />

#### Comment 5 by `OpenSteam001` at `2026-06-15T12:10:19Z`

@zyw19871007 
In this case, I suggest trying a different loading method.

Instead of using `dwmapi.dll` or `xinput1_4.dll` DLL hijacking to load `OpenSteamTool.dll` during Steam startup, you can first start Steam normally. After the Steam UI has fully appeared and Steam is running normally, inject `OpenSteamTool.dll` directly into the Steam process.

This should still allow OpenSteamTool to add games to the library normally. However, it may take some time before the library is fully updated and displayed. The exact time depends on several factors, including the number of apps being added.

Since `steamwebhelper.exe` keeps appearing and disappearing even when Steam is launched manually, this may be related to Steam's own startup behavior or some environment-specific issue. Avoiding the early startup DLL loading path may help bypass this problem.


#### Comment 6 by `zyw19871007` at `2026-06-16T05:00:12Z`

> [@zyw19871007](https://github.com/zyw19871007) In this case, I suggest trying a different loading method.
> 
> Instead of using `dwmapi.dll` or `xinput1_4.dll` DLL hijacking to load `OpenSteamTool.dll` during Steam startup, you can first start Steam normally. After the Steam UI has fully appeared and Steam is running normally, inject `OpenSteamTool.dll` directly into the Steam process.
> 
> This should still allow OpenSteamTool to add games to the library normally. However, it may take some time before the library is fully updated and displayed. The exact time depends on several factors, including the number of apps being added.
> 
> Since `steamwebhelper.exe` keeps appearing and disappearing even when Steam is launched manually, this may be related to Steam's own startup behavior or some environment-specific issue. Avoiding the early startup DLL loading path may help bypass this problem.

ok,thanks

---

## Issue #112: [FEATURE] 创意工坊mod下载

- **State:** `closed` (`completed`)
- **Labels:** enhancement
- **Author:** `High-cla`
- **Created:** `2026-06-12T07:56:28Z` | **Updated:** `2026-06-15T14:12:02Z` | **Closed:** `2026-06-15T14:11:02Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/112

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

打算什么时候支持创意工坊

### Proposed solution

1

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (7)

#### Comment 1 by `Temlpe` at `2026-06-13T00:41:13Z`

Has supported the creative workshop download

#### Comment 2 by `High-cla` at `2026-06-13T05:56:41Z`

> 支持创意工作坊下载

可是我订阅之后触发下载了但是卡死了

#### Comment 3 by `Temlpe` at `2026-06-13T05:58:20Z`





> > 支持创意工作坊下载
> 
> 可是我订阅之后触发下载了但是卡死了

The lua file needs to have the KEY of the creative workshop, otherwise it cannot be downloaded from the creative workshop.

#### Comment 4 by `High-cla` at `2026-06-13T06:04:52Z`

> > > 支持创意工作坊下载
> > 
> > 
> > 可是我订阅之后触发下载了但是卡死了
> 
> The lua file needs to have the KEY of the creative workshop, otherwise it cannot be downloaded from the creative workshop.

manifest?有的

#### Comment 5 by `OpenSteam001` at `2026-06-13T08:31:38Z`

Need more details. Please try the debug version and upload the log files.

#### Comment 6 by `xinjunyu` at `2026-06-14T15:56:37Z`

*.vdf结尾的工坊密钥你有嘛，如果有的话，应该是可以下载创意工坊的

#### Comment 7 by `High-cla` at `2026-06-15T14:12:02Z`

> *.vdf结尾的工坊密钥你有嘛，如果有的话，应该是可以下载创意工坊的

有的,就是卡死在下载也停止不了而且登陆steam就卡死了,现在换别的了

---

## Issue #113: [FEATURE] ## Feature Request: Implement CloudRedirect API compatibility

- **State:** `open`
- **Labels:** enhancement
- **Author:** `TAEDIUM-OFFICIEL`
- **Created:** `2026-06-13T00:12:24Z` | **Updated:** `2026-06-23T03:04:07Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/113

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

Hi,

First of all, great work on OpenSteamTools — having an open-source and safe alternative to SteamTools is really valuable!

I contacted the developer of **CloudRedirect** (https://github.com/Selectively11/CloudRedirect) to ask if it could support OpenSteamTools. CloudRedirect is a tool that properly redirects Steam Cloud saves for games unlocked via SteamTools to Google Drive / OneDrive, fixing the broken native SteamTools cloud implementation.

His response was:
> *"There is an API! OpenSteamTools can implement it and then CR will work just fine. Once something implements the API, I'll add support for it in the actual CR UI app."*


### Proposed solution


This means that **if OpenSteamTools implements CloudRedirect's API, everything will work automatically** — including the CloudRedirect UI app.

I'd suggest reaching out to the CloudRedirect developer directly for the API specs:
 https://github.com/Selectively11/CloudRedirect

Thanks for your time and keep up the amazing work!

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (4)

#### Comment 1 by `OpenSteam001` at `2026-06-13T08:52:34Z`

I have also been paying attention to CloudRedirect recently. I think this integration makes sense, and I plan to look into CloudRedirect's API and work on OpenSteamTool support next week.

If everything goes well, OpenSteamTool and CloudRedirect should be able to work together in a future update.

#### Comment 2 by `dmagicone` at `2026-06-13T15:39:01Z`

I would be careful there. Selectively11 is known to have a "my way or the highway" approach to things. 

#### Comment 3 by `ghost` at `2026-06-13T23:38:33Z`

> I would be careful there. Selectively11 is known to have a "my way or the highway" approach to things.

Hi. 

1: Who are you? Clearly you have some opinions about me, so I'd love to know who you are so I can share with the class why we have issues. 

2: I have an API. It's not going anywhere. My project is licensed under a 'do what you want license' (I generally am not a fan of the GPL/other licenses that compel speech) and I invite anyone to fork it if they want. The only thing I  _request_  is that the developers of a fork change the folder names (in appdata, in the steam folder, on the cloud provider) to avoid incompatibility issues with main line. The purpose of that request is to prevent support load on me from user data loss that was not caused by actual CR. Even that is a small thing that currently is not a actual problem, which is why the request is buried in an old CR issue that no one has read.

I really don't care what anyone does with a fork so long as it doesn't cause a support load for me and doesn't negatively impact the reputation of my project. Changing the name of the project, giving credit and changing the folder names used on the local disk as well as in the cloud are more than enough to satisfy me. My primary and near exclusive concern is about user data integrity, followed by support load.

3: The CR API exists specifically to enable third-party clients to work with CR. It is my preferred, supported, intended way for third-party clients to integrate with CR without having to fork it. 

4: Even for clients that I do not think should exist (SteamIdra, which is hyperslop built on outright theft from the community, bundles software by authors that have outright prohibited the inclusion of their software in that tool) it is still preferable that the API be used if the tool must be used at all....

5: I *do* want OpenSteamTool support! 


#### Comment 4 by `OpenSteam001` at `2026-06-23T03:04:07Z`

I don't have enough time to implement this feature myself right now, but PRs are welcome.

---

## Issue #114: [FEATURE] ADD A CHINESE README DOCUMENT

- **State:** `closed` (`not_planned`)
- **Labels:** enhancement
- **Author:** `xiaoyu777-coder`
- **Created:** `2026-06-13T13:39:09Z` | **Updated:** `2026-06-14T14:11:25Z` | **Closed:** `2026-06-14T14:11:25Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/114

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

Add a chinese README document

### Proposed solution

Add a README in Chinese so that native Chinese speakers can easily understand it

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `OpenSteam001` at `2026-06-14T03:35:55Z`

Related translation PRs are always welcome.

---

## Issue #115: [BUG] Unable to unlock new game

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `barryhamsy`
- **Created:** `2026-06-13T15:43:04Z` | **Updated:** `2026-06-13T16:48:07Z` | **Closed:** `2026-06-13T16:48:07Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/115

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1781041600

### Windows version

Windows 11 24H2 (OS Build 26100.7171)

### Describe the bug

I have 105 games added so far, when i want to add more games, it doesnt detect the unlocking at all, then i've tried using the debug version. i dont see the game being Marking as owned in package.log. Existing game has no issue re-unlocking.



### Steps to reproduce

1. Place DLL in steam directory
2. Add lua
3. game not showing or unlock

only these logs shows up with data.


### Expected behavior

Unlock new game

### Actual behavior

Not unlocking new lua 

### Log files

[netpacket.log](https://github.com/user-attachments/files/28914676/netpacket.log)
[manifest.log](https://github.com/user-attachments/files/28914675/manifest.log)
[achievement.log](https://github.com/user-attachments/files/28914674/achievement.log)
[decryptionkey.log](https://github.com/user-attachments/files/28914671/decryptionkey.log)
[package.log](https://github.com/user-attachments/files/28914670/package.log)
[misc.log](https://github.com/user-attachments/files/28914673/misc.log)
[winhttp.log](https://github.com/user-attachments/files/28914672/winhttp.log)

### Lua configuration (if relevant)

```lua
addappid(1115990) -- Echo Generation 2
-- MAIN APP DEPOTS
addappid(1115992, 1, "15159ada5583ce839b711c8669d4ba59654f7fab952e39bcdd2224106bd10f94") -- Depot 1115992
setManifestid(1115992, "5952113283505922181", 6142749157)
```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `barryhamsy` at `2026-06-13T16:48:07Z`

Nevermind, my steam was corrupted, clean reinstall steam fixed it.

---

## Issue #116: [BUG] STEAM CLOUD ERROR

- **State:** `open`
- **Labels:** bug
- **Author:** `Baba-code-star`
- **Created:** `2026-06-13T16:53:55Z` | **Updated:** `2026-06-17T02:18:38Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/116

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1781041600

### Windows version

_No response_

### Describe the bug

<img width="124" height="38" alt="Image" src="https://github.com/user-attachments/assets/4a5dbb53-ae02-4049-9c37-96c434886afc" /> 

<img width="190" height="20" alt="Image" src="https://github.com/user-attachments/assets/c75ccc5d-44ae-471f-b17c-80d2a3a6132c" />

### Steps to reproduce

i did everything correcly

### Expected behavior

to sync

### Actual behavior

not syncing

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (4)

#### Comment 1 by `darkesth2o` at `2026-06-13T19:17:14Z`

https://github.com/OpenSteam001/OpenSteamTool#future

Disable cloud sync. Not supported in non owned games yet. 

#### Comment 2 by `Baba-code-star` at `2026-06-13T19:31:28Z`

@darkesth2o  oh ye thx u

#### Comment 3 by `JuniorSantana93` at `2026-06-14T14:45:34Z`

That was the only reason I didn't switch from ST to OpenST. This cloud-related error drives me crazy. If they could fix it by enabling local saving and getting rid of this annoyance, I'd already be using OpenST.

#### Comment 4 by `nomi541` at `2026-06-17T02:18:38Z`

> That was the only reason I didn't switch from ST to OpenST. This cloud-related error drives me crazy. If they could fix it by enabling local saving and getting rid of this annoyance, I'd already be using OpenST.

you could toggle off steam cloud in that game properties or directly in the settings if the notification bother you.

---

## Issue #118: [BUG] OST v1.4.8 Before downloading, the required space is the size of all the DEPOTS contained in the .lua file

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `h0kd33`
- **Created:** `2026-06-14T13:03:58Z` | **Updated:** `2026-06-15T12:29:28Z` | **Closed:** `2026-06-15T12:23:11Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/118

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1781041600

### Windows version

Windows 11 25H2 (26200.8457)

### Describe the bug

Before downloading, the required space is the size of all the DEPOTS contained in the .lua file
Required space is 27.74GB & 27.62GB (including DEPOTS 236432 and 236434). Switching between downloaded DEPOTS will not immediately refresh the required space

Before downloading the .manifest
Required space: 27.74GB
MAIN APP DEPOTS
1. 236432 DARK SOULS II TechDev Depot (Required space 13.93GB)
2. 236434 DARK SOULS II JP Depot (Required space 13.93GB)

After downloading the .manifest
Required space: 27.62GB
MAIN APP DEPOTS
1. 236432 DARK SOULS II TechDev Depot (Required space 13.81GB)
2. 236434 DARK SOULS II JP Depot (Required storage space 13.81GB)

### Steps to reproduce

1. Before downloading, the required space is the size of all the DEPOTS contained in the .lua file -> 27.74GB & 27.62GB
01-1.png ~ 01-3.png
2. Simulate selecting the DEPOTS to download -> 236432 DARK SOULS II TechDev Depot
--addappid(236434
--setManifestid(236434
DEPOTS size -> 13.93GB & 13.81GB
02-1.png ~ 02-3.png
3. Simulate selecting the DEPOTS to download -> 236434 DARK SOULS II JP Depot
--addappid(236432
--setManifestid(236432
DEPOTS size -> 13.93GB & 13.81GB
03-1.png ~ 03-3.png
4. Restore all DEPOTS contained in the .lua file
addappid(236432
setManifestid(236432
addappid(236434
setManifestid(236434
The required space is the total size of the DEPOTS contained in the .lua file -> 27.74GB & 27.62GB (the required storage space is displayed as 13.93GB, but it doesn't immediately refresh to show 27.74GB and 27.62GB)
04-1.png ~ 04-3.png

### Expected behavior

Before downloading, the required storage space should not be the total size of the depots contained in the entire .lua file, but rather the size of the depots you choose to download
MAIN APP Depots
1. 236432 DARK SOULS II TechDev Depot (Required storage space 13.93GB & 13.81GB)
2. 236434 DARK SOULS II JP Depot (Required storage space 13.93GB & 13.81GB)

### Actual behavior

Before downloading, the required space is the size of all the DEPOTS contained in the .lua file

### Log files

https://mega.nz/folder/STZADSyY#lr1R_PpaDX11aiRDkvId0g

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (2)

#### Comment 1 by `OpenSteam001` at `2026-06-15T11:45:07Z`

I may not fully understand what you mean here.

> Before downloading, the required storage space should not be the total size of the depots contained in the entire .lua file, but rather the size of the depots you choose to download 
> MAIN APP Depots
> 
> 1. 236432 DARK SOULS II TechDev Depot (Required storage space 13.93GB & 13.81GB)
> 2. 236434 DARK SOULS II JP Depot (Required storage space 13.93GB & 13.81GB)

For this part, if both depots are present in the lua file and both depots pass Steam's filtering conditions, Steam will show both of them and calculate the required space based on both depots. I am not sure what the issue is in this case.

I also do not quite understand what you mean by "the depots you choose to download". Currently, the lua file itself defines which depots are exposed to Steam. If you comment out one depot, then Steam no longer sees that depot, so the required space becomes the size of the remaining depot. That looks like expected behavior to me.

The delayed refresh after restoring the lua file seems to be a smaller cache issue.


#### Comment 2 by `h0kd33` at `2026-06-15T12:22:07Z`

> For this part, if both depots are present in the lua file and both depots pass Steam's filtering conditions, Steam will show both of them and calculate the required space based on both depots. I am not sure what the issue is in this case.

Then I must have misunderstood this mechanism. Thank you for your explanation, I will close this issue.

---

## Issue #119: [FEATURE]game beta version

- **State:** `closed` (`completed`)
- **Labels:** enhancement
- **Author:** `bmoqing`
- **Created:** `2026-06-14T14:00:26Z` | **Updated:** `2026-06-21T07:25:11Z` | **Closed:** `2026-06-21T07:25:11Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/119

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

If a game has both a full release version and a beta test version, OpenSteamTool will fail to download updates when switching to the beta version, leaving you only able to launch the full release version.

### Proposed solution

Switching between the official release and beta versions will automatically download the corresponding build, allowing OpenSteamTool to run the beta version normally.

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (6)

#### Comment 1 by `OpenSteam001` at `2026-06-15T11:28:01Z`

please provide the related lua files

#### Comment 2 by `bmoqing` at `2026-06-15T12:29:16Z`

[1966720.lua.txt](https://github.com/user-attachments/files/28955472/1966720.lua.txt)
Files with the .lua extension cannot be uploaded, so their suffix has been changed to .txt. Removing the .txt extension will restore the original lua file for the corresponding game.

#### Comment 3 by `OpenSteam001` at `2026-06-15T12:34:11Z`

I checked your Lua file and found the cause.

You have pinned the manifest GID for depot `1966721`:

```lua
setManifestid(1966721, "1749099131234587692")
```

After removing it, the update should work normally.


#### Comment 4 by `bmoqing` at `2026-06-15T13:09:00Z`

I just ran the test as you suggested. When I don't remove `setManifestid(1966721, "1749099131234587692")`, no matter how I switch between the official and test versions of the game, it stays locked on the official version. However, when I remove `setManifestid(1966721, "1749099131234587692")`, the opposite happens — no matter how I switch between the official and test versions, it stays locked on the test version. That can't be normal, right?

#### Comment 5 by `OpenSteam001` at `2026-06-20T12:33:33Z`

@bmoqing 
According to [SteamDB](https://steamdb.info/app/1966720/depots/#branches), AppID `1966720` currently uses the same Build ID for both `public` and `public_beta`, so the public version is already in sync with the beta version.

#### Comment 6 by `bmoqing` at `2026-06-20T14:56:53Z`

Alright, I understand. Thank you for your reply.

---

## Issue #120: Denuvo auth fails on titles missed by ProtectionScan (e.g. Sniper Elite 4 / appid 312660) — root cause + fix

- **State:** `open`
- **Labels:** (none)
- **Author:** `xingcheng1423-cmyk`
- **Created:** `2026-06-15T11:37:21Z` | **Updated:** `2026-06-15T14:09:23Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/120

### Body

Follow-up to the symptom in #117 (Denuvo error `8850000A` when a non-owner account plays with an owner's ticket injected). I traced it end-to-end with a Debug build + trace logs and found two concrete bugs in `ProtectionScan`, plus a fragile spot in the auth window. A one-line `ProtectionScan` fix is enough to make detection engage; PR incoming for that part.

## Repro
- Game: **Sniper Elite 4** (appid **312660**), Denuvo-protected.
- Non-owner account logged in; owner's AppOwnershipTicket + EncryptedAppTicket injected via lua `setAppTicket` / `setETicket`.
- Result: game refuses to launch with Denuvo `8850000A`.

## Finding 1 — the size floor skips the game executable
`kMinPackedModuleBytes = 80 MB` in `ProtectionScan.cpp` is applied to **every** module including the main `.exe`. `SniperElite4_DX11.exe` is 70.97 MB, so it is skipped before any scan:

```
DenuvoAuth: module skipped below packed size floor path=...\SniperElite4_DX11.exe size=74420224 (70.97 MB) min=83886080 (80.00 MB)
DenuvoAuth: pid=... enumerated 0 candidate module(s)
DenuvoAuth: pid=... no Denuvo match scanned=0
```

→ `denuvo=false` → the authorization window never opens → `GetSteamID` returns the real (non-owner) SteamID while the owner ETicket is still served (it's not gated) → identity mismatch → `8850000A`.

**Fix** (exempt the main executable from the floor; keep it for DLLs):
```cpp
// EnumerateModules() in ProtectionScan.cpp
- if (module.size < kMinPackedModuleBytes) {
+ // Denuvo packs the .exe itself; some titles (e.g. Sniper Elite 4, 71MB) fall
+ // under the 80MB floor and get skipped. Always scan the main executable.
+ if (!executable && module.size < kMinPackedModuleBytes) {
```

## Finding 2 — after lifting the floor, neither signature matches this build
With the .exe scanned, it is still not detected:
```
DenuvoAuth: OEP section timing  ... section=.edata raw_start=0x30CE00 scan_size=512 (0.00 MB) matched=false
DenuvoAuth: OEP section scanned ... section=.edata oep=0xF4C151 raw_start=0x30CE00 scan_size=512 matched=false
DenuvoAuth: legacy section present but DENUVO string not found ... section=.srdata
DenuvoAuth: no Denuvo match scanned=1
```
Two issues:
- The OEP (RVA `0xF4C151`) resolved to section **`.edata`** (the export directory, 512 bytes). The OEP almost certainly shouldn't land in `.edata`; this looks like a `SectionContainingRva` resolution problem on this binary's (Denuvo-rewritten) section table, so the `DODENUVO` scan reads the wrong 512 bytes. Worth checking `SectionContainingRva` / `EntryPointRva` for PEs with this layout.
- The legacy path **does** find a known Denuvo section (`.srdata`) but bails because the literal `DENUVO` ASCII string isn't present in this build (newer Denuvo obfuscates it). So requiring section **and** literal string misses this title.

Most Denuvo titles trigger the OEP pattern or the legacy string and detect fine — this is specifically about titles that slip both heuristics.

## Additional: the authorization window is timing-fragile (separate from detection)
Even once `denuvo=true`, `DenuvoAuth.cpp` closes the window after a fixed count of pipe handshakes:
```cpp
constexpr uint32 kEndDenuvoVerificationHandshake = 2;
...
if (stage == Stage::Authorizing && handshakeCount >= kEndDenuvoVerificationHandshake) {
    stage = Stage::EndAuthorization; // window closed permanently; bound to the first pipe only
}
bool CanUseAuthorizedIdentity(const PipeKey& key) const {
    return denuvo && stage == Stage::Authorizing && authorizationPipe == key;
}
```
`handshakeCount` counts pipe handshakes for the process and increments on the selecting handshake itself, so the window effectively closes on the process's 2nd pipe handshake — which has no relationship to when Denuvo actually performs its ownership/SteamID verification (often later and/or on a different pipe). When that happens, `GetSteamID` is no longer spoofed and `GetAppOwnershipTicket` falls back to `ForgeOnly`, so Denuvo sees the owner ETicket paired with the real SteamID → mismatch.

For the "playing account ≠ owning account" case there is no real identity to restore, so we widened it downstream:
```cpp
bool CanUseAuthorizedIdentity(const PipeKey& key) const {
    if (!denuvo) return false;
    if (!LuaConfig::IsOwned(authorizedAppId)) return true;          // non-owner: serve owner identity for the whole session, any pipe
    return stage == Stage::Authorizing && authorizationPipe == key; // owned: keep your narrow window
}
```
This is more of a design question for you than a clean fix, so I'm not putting it in the PR — just flagging it.

## What worked
With Finding 1 fixed (or detection otherwise forced on for this app) **plus** persistent owner-identity spoofing, Sniper Elite 4 launches on a non-owner account. So the pipeline itself is sound; the blocker was purely that `ProtectionScan` didn't recognize this Denuvo build.

I'll open a PR for the Finding 1 one-liner (it's unambiguous). Happy to share full trace logs, the test binary, or help investigate the `SectionContainingRva` issue in Finding 2.

### Comments (3)

#### Comment 1 by `OpenSteam001` at `2026-06-15T12:02:31Z`

Thanks for the detailed investigation and analysis.

For Sniper Elite 4 / appid 312660, I think the main reason is that this game is very old. Its last update was around 2017, so the Denuvo version used by this title is also very old. My current heuristic rules are mainly based on newer Denuvo builds, so this older version may not be detected correctly. I will take some time to improve this compatibility issue.

About the authorization window timing:

> handshakeCount counts pipe handshakes for the process and increments on the selecting handshake itself, so the window effectively closes on the process's 2nd pipe handshake

This behavior is based on both the intended design and practical testing. In most cases, unless the game developer and Denuvo have made some special handling, the Denuvo authentication stage uses its own Steam IPC pipe and then releases it after the authentication is finished. Other normal Steam IPC calls usually do not reuse the Denuvo authentication pipe.

There are exceptions, for example some 2K titles such as 1285190 Borderlands® 4 appear to have special handling after certain versions, where other Steam IPC calls may reuse the pipe from the Denuvo authentication stage. In that case, only one pipe may be created during the whole process.

However, most of the games I tested do not reuse that pipe and instead release it directly after the DRM authentication stage, which also matches the expected behavior of a DRM authentication flow.

So I agree that the old Denuvo detection compatibility needs improvement, but the current pipe handshake window logic is intentional and based on the common behavior observed in testing.


#### Comment 2 by `xingcheng1423-cmyk` at `2026-06-15T12:05:26Z`

**Suggested fallback for the detection miss (also pushed to #121 as a 2nd commit):**

Since `setAppTicket`/`setETicket` are documented as only being needed for ticket-gated (Denuvo) games, an injected `EncryptedAppTicket` for an app is a reliable signal that the user *intends* Denuvo authorization. So when `ScanProtection` misses (as for SE4 — it slips both the OEP pattern and the legacy-string check), we can fall back to that signal instead of giving up:

```cpp
// EnsureScanned(...), right after the normal scan
auth.denuvo = ScanProtection(process.pid).denuvoDetected;
+ if (!auth.denuvo &&
+     !AppTicket::GetEncryptedTicketFromCredentialStore(appId).empty()) {
+     auth.denuvo = true;   // injected eticket => user intends Denuvo auth
+ }
```
(threading `appId` into `EnsureScanned` from `Apply`'s `ctx.appId`).

This catches present **and future** detection misses for any ticket-injecting setup, not just specific titles.

**Caveats (your call whether to take it):**
- It's a *fallback*, only after signature detection fails — the precise fix is still teaching `ScanProtection` to recognize these builds (Finding 1 size-floor is in #121; Finding 2 OEP→`.edata` / legacy-string is separate).
- Small false-positive surface: a *non-Denuvo* game that legitimately uses `EncryptedAppTicket` (own-backend ownership checks) would also get the auth path enabled if a user injected an eticket for it. Narrow, but real.
- Independent of the auth-window fragility noted above — our end-to-end SE4 test also had that window widened, so detection alone may not suffice for every title until the window is addressed.

Happy to drop it from the PR if you'd rather keep that one to just the size-floor one-liner.

#### Comment 3 by `xingcheng1423-cmyk` at `2026-06-15T14:09:23Z`

Thanks, that makes sense — agreed on both points.

On the window: your rationale is convincing. To be clear, SE4's failure in our logs was purely the detection miss (`denuvo=false`), not the window — so I over-flagged the window here. The "serve owner identity for the whole session" tweak we use downstream is specific to the non-owner-with-injected-ticket case (no real local identity to restore), which is exactly why we kept it out of #121. Once detection engages for SE4 it isn't a pipe-reusing title like the 2K ones you mentioned, so your standard window should be fine.

On detection: glad it's on your radar. #121 has the two pieces that helped us — (1) the size-floor exemption so the sub-80MB `.exe` gets scanned at all, and (2) the eticket fallback as a generic safety net for builds the signatures don't recognize yet (old Denuvo like SE4). Take either/both, or just use them as reference while you improve the old-Denuvo heuristics — whatever fits. Happy to share the SE4 test binary or full trace logs if they'd help you tune the older signatures.

Thanks for maintaining this.

---

## Issue #122: [BUG] IPC spec missing

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `En918614`
- **Created:** `2026-06-16T16:59:05Z` | **Updated:** `2026-07-22T00:48:22Z` | **Closed:** `2026-06-20T12:24:42Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/122

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1781041600

### Windows version

Windows 11 25H2 26200.8457

### Describe the bug

运行 steam 会弹出以下三个弹窗：
1.Unsupported Steam Version
2.Unsupported Steam Version
3.IPC spec missing
<img width="1723" height="1279" alt="Image" src="https://github.com/user-attachments/assets/5669dc2f-c548-482a-906d-8df84b77b2f5" />

### Steps to reproduce

1.我正常将1.4.8放入steam目录启动steam就会弹出3个报错弹窗并且游戏也不会显示
2.我查看了open steamtool文件夹里面的所有文件夹都是空的
3.我尝试将主机电脑的open steamtool文件夹复制在我出问题的笔记本上再次尝试打开steam没有弹窗报错，但是游戏需要很长一段时间才会显示并且下载会显示无互联网连接，当我再次重启steam时也没有报错但是游戏始终不会显示
4.我尝试给我的笔记本安装和主机一样的系统并且多次重装steam确保和主机的steam版本一致但还是和3的情况一样。

### Expected behavior

能够正常运行

### Actual behavior

不能正常运行

### Log files

<img width="2271" height="1279" alt="Image" src="https://github.com/user-attachments/assets/e7d9fbc2-4d71-4427-b2e0-0f8147661dfb" />

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (3)

#### Comment 1 by `HonKer-Dynamo` at `2026-06-20T11:55:12Z`

正确方式是：删除steam根目录的steamclient64.dll和SteamUI.dll文件


#### Comment 2 by `OpenSteam001` at `2026-06-20T12:24:42Z`

internet problems

#### Comment 3 by `3533872416-debug` at `2026-07-22T00:48:21Z`

我也遇到了，求大神解决


---

## Issue #123: [FEATURE] Community/Discord Server

- **State:** `closed` (`not_planned`)
- **Labels:** enhancement
- **Author:** `nomi541`
- **Created:** `2026-06-17T02:14:30Z` | **Updated:** `2026-06-20T12:23:20Z` | **Closed:** `2026-06-20T12:23:20Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/123

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

As the user base grows and more and more people are using this tool, there is a chance that Steam or GitHub may flag this repo and remove it entirely.

### Proposed solution

It would be a good idea to have a backup solution, such as a Discord server and a repo hosted on an alternative platform.

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (0)

_No comments._

---

## Issue #124: [BUG] Steam game delay display

- **State:** `open`
- **Labels:** bug
- **Author:** `shoulder0`
- **Created:** `2026-06-17T14:20:52Z` | **Updated:** `2026-06-18T04:52:01Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/124

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1781041600

### Windows version

_No response_

### Describe the bug

When I launch Steam, the game delay is displayed and it takes a while to load. However, accessing GitHub is normal

### Steps to reproduce

This issue has been present in recent versions

### Expected behavior

The game will be displayed normally during the startup meeting

### Actual behavior

The game delay is displayed, and it will take a while to load

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (2)

#### Comment 1 by `ggtt777123-pixel` at `2026-06-17T14:47:54Z`

I've also encountered this problem; I need to restart frequently for the game to appear, and Denuvo DRM also works.

#### Comment 2 by `OpenSteam001` at `2026-06-18T04:52:01Z`

Thanks for the report.

Yes, this issue does exist, and it is my fault that I did not mention it clearly in the README.md.

This delay is caused by the current license injecting implementation.If the added games already have appinfo cache, the startup delay should usually be within about 1 minute. However, if there are many newly added games without appinfo cache, Steam needs more time to load them, and the delay will become longer depending on the number of added games.

I will try to optimize it in future versions.

---

## Issue #127: [BUG] OST v148 When performing a clean install of Steam, some games require clicking the "Install" button or "download game" before the required space and language options are displayed

- **State:** `open`
- **Labels:** bug
- **Author:** `h0kd33`
- **Created:** `2026-06-20T16:41:46Z` | **Updated:** `2026-06-23T03:20:11Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/127

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1781041600

### Windows version

Windows 11 25H2 (26200.8457)

### Describe the bug

First Test
When performing a clean install of Steam and loading 299 .lua files, some games require clicking the "Install" button before the required space and language options are displayed
For example
Risk of Rain 2 (632360)
OneShot (420530)
Xuan-Yuan Sword 2 (1508740)
01-1.png ~ 03-1.png
01-2.png ~ 03-2.png

Additional testing
After loading 299 .lua files, it was confirmed that the game did not display the required space size and language options before clicking the "Install" button
Keep the .lua files of the three games mentioned above and でびるコネクショん (3054820), then delete the rest of the .lua files
Before clicking the "Install" button, the three games mentioned above will display the required storage space and language options

Second Test
When performing a clean install of Steam, loading only the .lua files of the three games mentioned above, the required space and language options are displayed without needing to click the "install" button
01-1.png ~ 03-1.png

First Test & Second Test
When performing a clean install of Steam, you need to "download game" before the required space size will be displayed
でびるコネクショん (3054820)
04-1.png ~ 04-2.png

### Steps to reproduce

First Test
1. Fresh Steam Installation
2. When loading 299 .lua files, the game does not display the required space and language options before clicking the "Install" button
Risk of Rain 2 (632360)
OneShot (420530)
Xuan-Yuan Sword 2 (1508740)
3. The required space and language options only appear after clicking the "Install" button
4. でびるコネクショん (3054820) does not display the required space size and language menu options after clicking the "Install" button. The required space size will only be displayed after "Downloading the Game"

Second Test
1. Fresh Steam Installation
2. When loading 3 .lua files, the game displays the required space and language options before clicking the "Install" button
Risk of Rain 2 (632360)
OneShot (420530)
Xuan-Yuan Sword 2 (1508740)
3. でびるコネクショん (3054820) does not display the required space size and language menu options after clicking the "Install" button. The required space size will only be displayed after "Downloading the Game"

### Expected behavior

The required space and language options will appear without clicking the "Install" button

### Actual behavior

The required space and language options will only appear after clicking the "Install" button or downloading the game

### Log files

https://mega.nz/folder/Gfg10CSI#HbAsA9IPUiEGwlnOSxpUHg

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `OpenSteam001` at `2026-06-23T03:20:11Z`

After taking a quick look, this seems to be normal behavior when there is no local appinfo cache available.

In some cases, especially for games that require PICS tokens, Steam may not have enough install metadata ready at first. As a result, the required space and language options may only appear after clicking the Install button or after the game starts downloading.

I will try to look into this further when I have time

---

## Issue #129: [BUG] Win 10 not working

- **State:** `open`
- **Labels:** bug
- **Author:** `Fluxerr`
- **Created:** `2026-06-20T22:27:40Z` | **Updated:** `2026-06-23T03:01:20Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/129

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1763795278

### Windows version

Windows 10

### Describe the bug

My friend who is on windows 10 doesnt seem to have his work. We dont know the problem. Setup for both me on windows 11 and him on windows 10 was the exact same but his doesnt seem to work at all. The setup is correct

### Steps to reproduce

Place dlls in steam folder
Create lua folder in config\lua
run steam and check if game is in library

### Expected behavior

Game should show up and SteamTools should load

### Actual behavior

No game shows and the opensteamtool doesnt do anything


### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (2)

#### Comment 1 by `devg0dceo-commits` at `2026-06-22T20:44:05Z`

just reinstall steam, and try again. goodluck

#### Comment 2 by `OpenSteam001` at `2026-06-23T03:01:20Z`

Instead of using DLL hijacking, try launching Steam normally first, then inject `opensteamtool.dll` into the Steam process afterward.

---

## Issue #132: [GAME] <42640> <Blur> Show CDKey On Launch(IClientUser::RequiresLegacyCDKey)

- **State:** `open`
- **Labels:** bug
- **Author:** `zion511`
- **Created:** `2026-06-23T10:52:59Z` | **Updated:** `2026-06-24T13:13:37Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/132

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this game has not been reported.
- [x] I am using the latest build from the releases page.

### AppID

42640

### Game name

Blur

### Game protection (if known)

Probably GFWL

### Steam client version

1781041600

### Lua configuration

```lua
addappid(42640)
addappid(42641,0,"7fd381835206979098b6d74d15b4459af93c8d20edd9478a4d9cdc6b3e673be8")
setManifestid(42641,"5399815915869662542")
addappid(42642,0,"b585d2fda89feab62a58948bfde754cc015630975f2a95051fa0cdaed6c8c02a")
setManifestid(42642,"8028346188358184224")
addappid(42643,0,"fbb2035348dd7275ac7f266e72aaedbc8997b8cdce280866d1dca438d81eccb8")
setManifestid(42643,"8780236876070902353")
addappid(42644,0,"97dbc61579a4faec0ba0310bc076aedd8f9b38df7b4afaa514bb91fffd06a7e9")
setManifestid(42644,"4638572730022213031")
addappid(42645,0,"3af3dde08d829052fa0a3ac3d8499225db58fe511d3c46f8122810801530da9f")
setManifestid(42645,"7480600611192023897")
addappid(42646,0,"666520cdd401c4557c4caa0eb18d085bc2d275896353a6bc78304778b2a1717b")
setManifestid(42646,"4270604789026608887")
```

### What happens

When launching game, it shows up to "Updating product key", then nothing happens. Game dosent launch.

### Log files

[opensteamtool.zip](https://github.com/user-attachments/files/29247287/opensteamtool.zip)

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `zion511` at `2026-06-23T10:59:42Z`

No idea if its related but it also hangs on "Installing" after first downloading the game. Restarting steam allows you to press play but the thing above happens.

---

## Issue #133: [FEATURE]

- **State:** `open`
- **Labels:** enhancement
- **Author:** `ggtt777123-pixel`
- **Created:** `2026-06-23T17:02:17Z` | **Updated:** `2026-06-24T11:48:26Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/133

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

Is it possible to hijack Steam's hijacking input box and CDK input box? This is very important to me.

### Proposed solution

Is it possible to hijack Steam's hijacking input box and CDK input box? This is very important to me.

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (2)

#### Comment 1 by `idkjace` at `2026-06-24T11:41:55Z`

lol, what is this feature
this is concerning feature 

#### Comment 2 by `LazyPie12` at `2026-06-24T11:48:26Z`

It seems this friend wants to sell so-called fake CD keys.

---

## Issue #134: [DOCS] How to pin a Game to it's current version  to prevent updates

- **State:** `closed` (`completed`)
- **Labels:** documentation
- **Author:** `zoldrise`
- **Created:** `2026-06-23T19:40:18Z` | **Updated:** `2026-06-23T20:55:28Z` | **Closed:** `2026-06-23T20:55:28Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/134

### Body

### Location

README.md

### Kind of issue

Missing information

### Description

I saw that pinApp is no longer supported, what is the equivalent now to block an app from updating?

### Suggested change

_No response_

### Comments (2)

#### Comment 1 by `h0kd33` at `2026-06-23T20:48:10Z`

Are you referring to the binding manifest?
https://github.com/OpenSteam001/OpenSteamTool/issues/101
https://github.com/OpenSteam001/OpenSteamTool/issues/102

#### Comment 2 by `zoldrise` at `2026-06-23T20:55:26Z`

> Are you referring to the binding manifest? [#101](https://github.com/OpenSteam001/OpenSteamTool/issues/101) [#102](https://github.com/OpenSteam001/OpenSteamTool/issues/102)

Yup, just tried the manifest binding and it worked thanks!

---

## Issue #135: [BUG] Unsupported Steam Version

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `ToxcGang`
- **Created:** `2026-06-24T05:09:40Z` | **Updated:** `2026-10-16T20:46:57Z` | **Closed:** `2026-07-27T02:45:20Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/135

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1782257239

### Windows version

Windows 11 25H2 26200.8655

### Describe the bug

Unsupported Steam version.

### Steps to reproduce

1. Launch Steam.
2. Get error.

### Expected behavior

OpenSteamTool to hook correctly.

### Actual behavior

Unsupported Steam version error.

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (11)

#### Comment 1 by `xv0t` at `2026-06-24T06:32:45Z`

not a bug, block steam updates.

#### Comment 2 by `ToxcGang` at `2026-06-24T07:27:48Z`

> not a bug, block steam updates.

The error said to report it 

#### Comment 3 by `QianYI-Yan` at `2026-06-24T08:40:08Z`

back to 1.4.5 and wait updated

#### Comment 4 by `ghost` at `2026-06-24T09:45:17Z`

The problem has been resolved; you can log in now

#### Comment 5 by `ToxcGang` at `2026-06-24T16:13:48Z`

> back to 1.4.5 and wait updated

@QianYI-Yan How do I roll back an update?

#### Comment 6 by `ToxcGang` at `2026-06-24T16:14:55Z`

> The problem has been resolved; you can log in now

@prettysurest No it hasn't.

#### Comment 7 by `dmagicone` at `2026-06-25T03:48:46Z`

I just let steam update to steam client version 1782344391 , Jun 24, 2026 and it works fine with v1.4.8

#### Comment 8 by `QianYI-Yan` at `2026-06-25T05:12:00Z`



> > back to 1.4.5 and wait updated
> 
> [@QianYI-Yan](https://github.com/QianYI-Yan) How do I roll back an update?


download opensteamtool 1.4.5
and now can use 1.4.8



#### Comment 9 by `ToxcGang` at `2026-06-25T18:34:29Z`

> download opensteamtool 1.4.5 and now can use 1.4.8

@QianYI-Yan Thank you!



#### Comment 10 by `alfahadksa44-sudo` at `2026-10-15T20:20:41Z`

how do i download it?

#### Comment 11 by `Ashheart2010` at `2026-10-16T20:46:57Z`

Getting same error since Steam just updated recently

---

## Issue #136: [BUG] manifest.opensteamtool.com returns 403 Forbidden — all downloads fail with "no internet" error

- **State:** `closed` (`duplicate`)
- **Labels:** bug
- **Author:** `ghost`
- **Created:** `2026-06-24T10:17:55Z` | **Updated:** `2026-07-13T18:54:23Z` | **Closed:** `2026-07-13T18:53:52Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/136

### Body

(empty)

### Comments (0)

_No comments._

---

## Issue #137: [BUG] OFFLine mode Steam run cannot Decrypt game

- **State:** `open`
- **Labels:** bug
- **Author:** `mayfan11`
- **Created:** `2026-06-24T14:05:10Z` | **Updated:** `2026-06-24T21:55:44Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/137

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

10.76.72.86

### Windows version

_No response_

### Describe the bug

OFFLine mode Steam run cannot Decrypt game

### Steps to reproduce

As the log, Offline Mode is 21：39：10 before，game is not Decrypted. Online Mode is 21:40.01, the game is Decrypted.


### Expected behavior

Offline Mode can Decrypted game.

### Actual behavior

Only Online Mode can Decrypted game.

### Log files

[2026-06-24 21:38:57.929] [debug] [tid=16416] [Hooks_Decryption.cpp:13 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStoreGetBinary: captured local ConfigStore at 0x1e4f87113c8
[2026-06-24 21:38:57.930] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='friends\162760625\avatar'
[2026-06-24 21:38:57.931] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='SharedAuth\AuthData'
[2026-06-24 21:39:03.593] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='friends\textfilterbannedwords'
[2026-06-24 21:39:03.593] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='friends\textfilterbannedwords'
[2026-06-24 21:39:03.593] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='friends\textfiltercleanwords'
[2026-06-24 21:39:03.593] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='friends\textfiltercleanwords'
[2026-06-24 21:39:03.593] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='friends\84231228\avatar'
[2026-06-24 21:39:03.593] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='friends\125172902\avatar'
[2026-06-24 21:39:03.593] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='friends\136240748\avatar'
[2026-06-24 21:39:03.593] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='friends\138354415\avatar'
[2026-06-24 21:39:03.593] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='friends\139941521\avatar'
[2026-06-24 21:39:03.971] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='apptickets\228980'
[2026-06-24 21:39:03.971] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='apptickets\1449850'
[2026-06-24 21:39:03.971] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='apptickets\2302160'
[2026-06-24 21:39:03.971] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='apptickets\4300500'
[2026-06-24 21:39:03.971] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='apptickets\4347080'
[2026-06-24 21:39:03.971] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='apptickets\4453430'
[2026-06-24 21:39:03.971] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='apptickets\4597250'
[2026-06-24 21:39:03.971] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='apptickets\4663910'
[2026-06-24 21:39:03.971] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='apptickets\4729880'
[2026-06-24 21:39:04.965] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='streaming_v2\ClientConfig'
[2026-06-24 21:39:04.968] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='streaming_v2\ClientConfig'
[2026-06-24 21:39:10.619] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='friends\1227021298\avatar'
[2026-06-24 21:39:10.619] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='friends\1144831264\avatar'
[2026-06-24 21:39:10.619] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='friends\1485010818\avatar'
[2026-06-24 21:40:01.709] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x7ffe9c59f448, eConfigStore=1, KeyName='Software\Valve\Steam\Perf\GameProfiles\App\4663910\0\0'
[2026-06-24 21:40:01.709] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x7ffe9c59f448, eConfigStore=1, KeyName='Software\Valve\Steam\Perf\GameProfiles\App\4663910\0\0'
[2026-06-24 21:40:01.709] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x7ffe9c59f448, eConfigStore=1, KeyName='Software\Valve\Steam\Perf\GameProfiles\Global\0\0'
[2026-06-24 21:40:01.709] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x7ffe9c59f448, eConfigStore=1, KeyName='Software\Valve\Steam\Perf\GameProfiles\Global\0\0'
[2026-06-24 21:40:04.200] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='nettickets\4663910'
[2026-06-24 21:40:04.200] [debug] [tid=16416] [Hooks_Decryption.cpp:18 `anonymous-namespace'::hkConfigStoreGetBinary()] ConfigStore::GetBinary called for pObject=0x1e4f87113c8, eConfigStore=3, KeyName='nettickets\4663910'

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `bilibili8888` at `2026-06-24T21:55:44Z`

This issue does indeed exist; after launching in offline mode, unlocked games become inaccessible!

---

## Issue #139: [BUG] Specific Denuvo titles (old + new) fail with error ...012 despite ticket being read correctly

- **State:** `open`
- **Labels:** bug
- **Author:** `Tesla697`
- **Created:** `2026-06-24T15:44:51Z` | **Updated:** `2026-06-26T10:31:10Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/139

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1782257239

### Windows version

Windows 11 25H2 (OS Build 26200.8655)

### Describe the bug

A bunch of specific Denuvo games just refuse to launch and throw a Denuvo error
that ends in 012. the weird part is the game is definitely reading the ticket -
the AppTicket and ETicket are sitting in HKCU\Software\Valve\Steam\Apps\<AppId>
and they're getting picked up fine, but Denuvo still rejects it and won't start.

it's not an old vs new thing either. some old games fail (Sonic Forces 637100,
Planet Coaster 1), some newer ones fail too, and then some old games work
totally fine. so it really seems to be per game.

from what i can tell digging through the hooks, the 012 is basically an identity
mismatch - the ticket has the owner's SteamID in it but GetSteamID is handing
back the real SteamID of whoever's logged in, so Denuvo sees they don't match
and throws 012. the SteamID spoof only kicks in when the auth window is open
(IsAuthorizedPipe), and that only opens once ProtectionScan actually detects the
game as Denuvo. for these specific titles it looks like ProtectionScan just
isn't catching the protection, so the window never opens and the ticket gets
rejected.

one thing i noticed that might be part of it - in ProtectionScan.cpp the
EnumerateModules function skips anything under 80MB before it even parses the PE.
a few of the older games that fail have exes smaller than that, so the exe gets
dropped before it ever gets scanned. that would explain the old ones. but some
of the new games that fail have way bigger exes so that's clearly not the whole
story, there's probably titles where neither the OEP pattern nor the legacy
DENUVO string scan matches and it just misses them.

happy to send logs or the full list of affected games if that helps.


### Steps to reproduce

1. set up a game normally(sonic forces or planet coaster 1 as an example)with the lua + tickets, AppTicket/ETicket get written
   to HKCU\Software\Valve\Steam\Apps\<AppId>
2. launch one of the affected titles (Sonic Forces 637100, Planet Coaster 1, etc)
3. game starts the Denuvo check, reads the ticket, then throws the error ending
   in 012 and won't boot


### Expected behavior

ProtectionScan detects the game as Denuvo, the auth window opens, GetSteamID
returns the owner's SteamID from the ticket, and the game launches - same as it
does for the titles that already work.


### Actual behavior

the ticket is read but ProtectionScan doesn't seem to detect the protection, so
the auth window never opens. GetSteamID hands back the real logged in SteamID
instead of the owner's, Denuvo sees the mismatch and throws 012, game doesn't
launch.


### Log files

_No response_

### Lua configuration (if relevant)

```lua
-- 637100 Sonic Forces - standard unlock lua (depot keys + tokens redacted)
-- note: manifest pinning is all commented out, so this game is NOT pinned to
-- an old build. tickets aren't in here either - we write the AppTicket/ETicket
-- straight to the registry, so the lua is purely ownership unlock.

addappid(637100) -- Sonic Forces
addappid(637101, 1, "<REDACTED>") -- SonicForces Content

-- shared redists
addappid(228985, 1, "<REDACTED>") -- VC 2013 Redist
addappid(228990, 1, "<REDACTED>") -- DirectX Jun 2010 Redist

-- DLCs
addappid(715850)
addappid(715850, 1, "<REDACTED>") -- Episode Shadow DLC
addappid(715860)
addtoken(715860, "<REDACTED>")
addappid(715860, 1, "<REDACTED>") -- Super Sonic DLC
addappid(715870)
addappid(715870, 1, "<REDACTED>") -- SEGA Pack DLC
addappid(715890)
addtoken(715890, "<REDACTED>")
addappid(715890, 1, "<REDACTED>") -- Sanic T-Shirts DLC
addappid(715900)
addappid(715900, 1, "<REDACTED>") -- Shadow Costume DLC
addappid(715910)
addappid(715910, 1, "<REDACTED>") -- Persona 5 Costume DLC
```

### Additional context

these are steam's own logs (i don't have the OST debug log handy yet, can grab
that next), but they show the launch-then-die pattern for Sonic Forces (637100)
pretty clearly - game starts, spawns the denuvo/game processes, then everything
gets killed within a couple seconds:

streaming_log.txt:
[2026-06-24 04:28:05] Adding process 18436 for gameID 637100
[2026-06-24 04:28:24] Game Recording - game stopped [gameid=637100]
[2026-06-24 04:28:24] Removing process 18436 for gameID 637100

second attempt - spawns the full process cluster, window shows, then instant death:
[2026-06-24 04:30:26] Adding process 16188 for gameID 637100
[2026-06-24 04:30:26] Adding process 15676 for gameID 637100
[2026-06-24 04:30:26] Adding process 19104 for gameID 637100
[2026-06-24 04:30:26] Adding process 20976 for gameID 637100
[2026-06-24 04:30:27] Adding process 5912 for gameID 637100
[2026-06-24 04:30:27] Adding process 1668 for gameID 637100
[2026-06-24 04:30:30] Adding process 16172 for gameID 637100
[2026-06-24 04:30:30] Adding window 2099404 (1) for process 16172 and gameID 637100
[2026-06-24 04:30:32] Game Recording - game stopped [gameid=637100]
[2026-06-24 04:30:32] Removing process 16172 for gameID 637100

webhelper_js.txt:
[2026-06-24 04:28:04] OnGameActionUserRequest: 637100 LaunchApp CreatingProcess
[2026-06-24 04:29:45] OnGameActionUserRequest: 637100 LaunchApp CreatingProcess

window comes up at 04:30:30 and the whole thing is dead by 04:30:32, so denuvo is
rejecting it basically the moment it boots. i'll get the OST DenuvoAuth debug log
next so you can see the actual scan result.


### Comments (2)

#### Comment 1 by `gamergirlarial` at `2026-06-26T07:41:16Z`

This is a significant compatibility issue that should be addressed as soon as possible, as it affects a considerable number of Denuvo-protected game titles. Resolving this promptly will help restore normal functionality and improve the experience for users relying on these features.

#### Comment 2 by `epixgamer15-tech` at `2026-06-26T10:31:10Z`

We've encountered the same issue, and it's quite frustrating. Testing each Denuvo-protected game individually is extremely time-consuming, especially since there are so many affected titles. Both older and newer games can produce "Error 012", making it difficult to determine which ones are impacted. The error simply appears when attempting to launch the game, disrupting the entire testing process.

---

## Issue #142: [FEATURE]  Add native support for Linux / Arch Linux

- **State:** `open`
- **Labels:** enhancement
- **Author:** `IsraTheKing98x`
- **Created:** `2026-06-24T23:57:13Z` | **Updated:** `2026-07-15T08:39:50Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/142

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

Hello!

First of all, thank you for the great work on this project.

I am writing to ask if there are any plans to implement the Linux backend and add native support for Linux, specifically for Arch-based distributions like CachyOS. With the growing number of people using the native Steam client on Linux, having this tool available for our ecosystem would be incredibly helpful for the community.

I understand this might require a lot of work since it involves interacting with native Linux processes instead of Windows .dll files, but I just wanted to express my interest and see if this is currently on your roadmap.

Thanks in advance for your time!

### Proposed solution

Add native support for Linux / Arch Linux

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (2)

#### Comment 1 by `xv0t` at `2026-06-27T02:14:59Z`

SLSteam is already a thing.

#### Comment 2 by `ppppplay2` at `2026-07-15T08:39:38Z`

> SLSteam已经存在了。

SLSsteam does not support downloading; you still need to use DepotDownloader yourself to download files


---

## Issue #147: [FEATURE] Option to skip connecting to api.steampowered.com during game launch

- **State:** `open`
- **Labels:** enhancement
- **Author:** `barlowhaydnb`
- **Created:** `2026-06-26T05:42:38Z` | **Updated:** `2026-06-26T05:42:38Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/147

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

Sometimes I cannot connect to api.steampowered.com, which causes the game to get stuck on the blue "Launching" text indefinitely when I try to start it. However, once I am able to connect to api.steampowered.com or if I switch Steam to Offline Mode, the game launches normally.



### Proposed solution

Could you please add a feature or a launch option that allows Steam to skip connecting to api.steampowered.com when launching a game?

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (0)

_No comments._

---

## Issue #149: [GAME] 22380 Fallout New Vegas:

- **State:** `open`
- **Labels:** (none)
- **Author:** `Smealm`
- **Created:** `2026-06-27T03:52:30Z` | **Updated:** `2026-06-27T03:52:30Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/149

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this game has not been reported.
- [x] I am using the latest build from the releases page.

### AppID

22380

### Game name

Fallout New Vegas

### Game protection (if known)

SteamStub

### Steam client version

1782437068

### Lua configuration

```lua
-- 22380's Lua and Manifest Created by Hubcap Manifest
-- Fallout: New Vegas
-- Created: November 28, 2025 at 06:05:11 EST
-- Website: https://hubcapmanifest.com/
-- Total Depots: 75
-- Total DLCs: 9
-- Shared Depots: 2
-- Blacklisted Depots: 1
--   Depot 22387: Blacklisted

-- MAIN APPLICATION
addappid(22380, 1, "redacted") -- Fallout: New Vegas
-- MAIN APP DEPOTS
addappid(22393, 1, "redacted") -- FalloutNV_Bin
--setManifestid(22393, "8227935753987096201", 26663666)
addappid(22381, 1, "redacted") -- FalloutNV_Base
--setManifestid(22381, "8327177303444281069", 5042891914)
addappid(22382, 1, "redacted") -- Fallout New Vegas English
--setManifestid(22382, "1869121858616960493", 2203492690)
addappid(22383, 1, "redacted") -- Fallout New Vegas French
--setManifestid(22383, "4908451661450393672", 2316444141)
addappid(22384, 1, "redacted") -- Fallout New Vegas Italian
--setManifestid(22384, "3154332352227781227", 2533080918)
addappid(22385, 1, "redacted") -- Fallout New Vegas German
--setManifestid(22385, "1254217014717060816", 2499051053)
addappid(22386, 1, "redacted") -- Fallout New Vegas Spanish
--setManifestid(22386, "8761564382862573338", 2549897990)
addappid(22461, 1, "redacted") -- Fallout New Vegas French CaravanPack
--setManifestid(22461, "5904002363925640566", 3040)
addappid(22462, 1, "redacted") -- Fallout New Vegas Italian CaravanPack
--setManifestid(22462, "4866927589704494894", 3061)
addappid(22463, 1, "redacted") -- Fallout New Vegas German CaravanPack
--setManifestid(22463, "2606574133782217517", 3054)
addappid(22464, 1, "redacted") -- Fallout New Vegas Spanish CaravanPack
--setManifestid(22464, "3566069208831073571", 3034)
addappid(22466, 1, "redacted") -- Fallout New Vegas French ClassicPack
--setManifestid(22466, "1510770969128417196", 6582)
addappid(22467, 1, "redacted") -- Fallout New Vegas Italian ClassicPack
--setManifestid(22467, "3538923246242403538", 6570)
addappid(22468, 1, "redacted") -- Fallout New Vegas German ClassicPack
--setManifestid(22468, "4054403017816647337", 6610)
addappid(22469, 1, "redacted") -- Fallout New Vegas Spanish ClassicPack
--setManifestid(22469, "2754265232492844016", 6587)
addappid(22471, 1, "redacted") -- Fallout New Vegas French MercenaryPack
--setManifestid(22471, "7317844635982217214", 3124)
addappid(22472, 1, "redacted") -- Fallout New Vegas Italian MercenaryPack
--setManifestid(22472, "1132709297122659322", 3124)
addappid(22473, 1, "redacted") -- Fallout New Vegas German MercenaryPack
--setManifestid(22473, "6438309698058593440", 3107)
addappid(22474, 1, "redacted") -- Fallout New Vegas Spanish MercenaryPack
--setManifestid(22474, "4369356280283756406", 3116)
addappid(22476, 1, "redacted") -- Fallout New Vegas French TribalPack
--setManifestid(22476, "4281683315724973816", 2365)
addappid(22477, 1, "redacted") -- Fallout New Vegas Italian TribalPack
--setManifestid(22477, "7147209989063233162", 2380)
addappid(22478, 1, "redacted") -- Fallout New Vegas German TribalPack
--setManifestid(22478, "6144308732856631726", 2380)
addappid(22479, 1, "redacted") -- Fallout New Vegas Spanish TribalPack
--setManifestid(22479, "5039947182700550471", 2359)
addappid(22493, 1, "redacted") -- Fallout New Vegas English
--setManifestid(22493, "2502952557192596705", 357332472)
addappid(22494, 1, "redacted") -- Fallout New Vegas Polish
--setManifestid(22494, "172761448805198342", 242493365)
addappid(22495, 1, "redacted") -- Fallout New Vegas Czech
--setManifestid(22495, "3899563573656223062", 233396735)
addappid(22496, 1, "redacted") -- Fallout New Vegas Russian
--setManifestid(22496, "2854660838749520858", 332507414)
addappid(72702, 1, "redacted") -- Fallout New Vegas Polish CaravanPack
--setManifestid(72702, "218001916733409543", 4238418)
addappid(72703, 1, "redacted") -- Fallout New Vegas Czech CaravanPack
--setManifestid(72703, "8704668556634681206", 4238419)
addappid(72704, 1, "redacted") -- Fallout New Vegas Russian CaravanPack
--setManifestid(72704, "5027314936807090238", 4240053)
addappid(72706, 1, "redacted") -- Fallout New Vegas Polish ClassicPack
--setManifestid(72706, "4769162033996668390", 8452127)
addappid(72707, 1, "redacted") -- Fallout New Vegas Czech ClassicPack
--setManifestid(72707, "2475543823682564198", 8452095)
addappid(72708, 1, "redacted") -- Fallout New Vegas Russian ClassicPack
--setManifestid(72708, "2833359475025167693", 8454864)
addappid(72710, 1, "redacted") -- Fallout New Vegas Polish MercenaryPack
--setManifestid(72710, "4444319566282062264", 1838481)
addappid(72711, 1, "redacted") -- Fallout New Vegas Czech MercenaryPack
--setManifestid(72711, "5188458997640746773", 1838466)
addappid(72712, 1, "redacted") -- Fallout New Vegas Russian MercenaryPack
--setManifestid(72712, "851361898012512096", 1840220)
addappid(72714, 1, "redacted") -- Fallout New Vegas Polish TribalPack
--setManifestid(72714, "2877250838608166760", 5842542)
addappid(72715, 1, "redacted") -- Fallout New Vegas Czech TribalPack
--setManifestid(72715, "7383312129410005891", 5842538)
addappid(72716, 1, "redacted") -- Fallout New Vegas Russian TribalPack
--setManifestid(72716, "6186740497873431344", 5844117)
addappid(72732, 1, "redacted") -- Fallout New Vegas English DLC1
--setManifestid(72732, "4131381354636064588", 365162995)
addappid(72733, 1, "redacted") -- Fallout New Vegas French DLC1
--setManifestid(72733, "4152591146727673335", 370761492)
addappid(72734, 1, "redacted") -- Fallout New Vegas Italian DLC1
--setManifestid(72734, "3274733605889166985", 369692344)
addappid(72735, 1, "redacted") -- Fallout New Vegas German DLC1
--setManifestid(72735, "8677900210824532806", 375815556)
addappid(72736, 1, "redacted") -- Fallout New Vegas Spanish DLC1
--setManifestid(72736, "7999052110491368290", 367426143)
addappid(72742, 1, "redacted") -- Fallout New Vegas English DLC2
--setManifestid(72742, "4517089570337326424", 410834942)
addappid(72743, 1, "redacted") -- Fallout New Vegas French DLC2
--setManifestid(72743, "5251151026503673295", 414245163)
addappid(72744, 1, "redacted") -- Fallout New Vegas Italian DLC2
--setManifestid(72744, "1305099132607763646", 415474632)
addappid(72745, 1, "redacted") -- Fallout New Vegas German DLC2
--setManifestid(72745, "1687258286902847069", 416974774)
addappid(72746, 1, "redacted") -- Fallout New Vegas Spanish DLC2
--setManifestid(72746, "8215456132420404126", 412128674)
addappid(72751, 1, "redacted") -- Fallout New Vegas English DLC3
--setManifestid(72751, "1624841217294494503", 697011037)
addappid(72752, 1, "redacted") -- Fallout New Vegas French DLC3
--setManifestid(72752, "7666384873706904799", 696583669)
addappid(72753, 1, "redacted") -- Fallout New Vegas Italian DLC3
--setManifestid(72753, "8226671937990042355", 699818723)
addappid(72754, 1, "redacted") -- Fallout New Vegas German DLC3
--setManifestid(72754, "6027990557909752884", 703098953)
addappid(72755, 1, "redacted") -- Fallout New Vegas Spanish DLC3
--setManifestid(72755, "2158729683026608055", 695075559)
addappid(72761, 1, "redacted") -- Fallout New Vegas English DLC4
--setManifestid(72761, "5717050455382180241", 792869800)
addappid(72762, 1, "redacted") -- Fallout New Vegas French DLC4
--setManifestid(72762, "7641337957345960590", 794323192)
addappid(72763, 1, "redacted") -- Fallout New Vegas Italian DLC4
--setManifestid(72763, "8371948547095099581", 802236564)
addappid(72764, 1, "redacted") -- Fallout New Vegas German DLC4
--setManifestid(72764, "4409623748397178295", 791957980)
addappid(72765, 1, "redacted") -- Fallout New Vegas Spanish DLC4
--setManifestid(72765, "4696146338252983690", 796974474)
addappid(72841, 1, "redacted") -- Fallout New Vegas English DLC5
--setManifestid(72841, "7404324045800590955", 252465)
addappid(72842, 1, "redacted") -- Fallout New Vegas French DLC5
--setManifestid(72842, "1434764155323580833", 254200)
addappid(72843, 1, "redacted") -- Fallout New Vegas Italian DLC5
--setManifestid(72843, "7904639580398839628", 254624)
addappid(72844, 1, "redacted") -- Fallout New Vegas German DLC5
--setManifestid(72844, "6599444621768713933", 253840)
addappid(72845, 1, "redacted") -- Fallout New Vegas Spanish DLC5
--setManifestid(72845, "7165809099252444575", 255011)
-- SHARED DEPOTS (from other apps)
addappid(228984, 1, "redacted") -- VC 2012 Redist (Shared from App 228980)
--setManifestid(228984, "2547553897526095397", 13742505)
addappid(228990, 1, "redacted") -- DirectX Jun 2010 Redist (Shared from App 228980)
--setManifestid(228990, "1829726630299308803", 102931551)
-- DLCS WITH DEDICATED DEPOTS
-- Fallout New Vegas CaravanPack (AppID: 22460)
addappid(22460)
addappid(22460, 1, "redacted") -- Fallout New Vegas CaravanPack - Fallout New Vegas CaravanPack
--setManifestid(22460, "7297705168696770122", 4238390)
-- Fallout New Vegas ClassicPack (AppID: 22465)
addappid(22465)
addappid(22465, 1, "redacted") -- Fallout New Vegas ClassicPack - Fallout New Vegas ClassicPack
--setManifestid(22465, "1831628242600766040", 8452077)
-- Fallout New Vegas Couriers Stash (AppID: 22470)
addappid(22470)
addappid(22470, 1, "redacted") -- Fallout New Vegas Couriers Stash - Fallout New Vegas MercenaryPack
--setManifestid(22470, "3345471689591269370", 1838466)
-- Fallout New Vegas TribalPack (AppID: 22475)
addappid(22475)
addappid(22475, 1, "redacted") -- Fallout New Vegas TribalPack - Fallout New Vegas TribalPack
--setManifestid(22475, "2098145519916214977", 5842502)
-- Fallout New Vegas Dead Money (AppID: 72730)
addappid(72730)
addappid(72731, 1, "redacted") -- Fallout New Vegas Dead Money - FNVDLC01 Base
--setManifestid(72731, "8907026380183228960", 105097622)
-- Fallout New Vegas Honest Hearts (AppID: 72740)
addappid(72740)
addappid(72740, 1, "redacted") -- Fallout New Vegas Honest Hearts - Fallout New Vegas Honest Hearts DLC
--setManifestid(72740, "4489420091293378368", 14267595)
-- Fallout New Vegas Old World Blues (AppID: 72750)
addappid(72750)
addappid(72750, 1, "redacted") -- Fallout New Vegas Old World Blues - Fallout New Vegas Old World Blues
--setManifestid(72750, "3995530604401716079", 67207292)
-- Fallout New Vegas Lonesome Road DLC (AppID: 72760)
addappid(72760)
addappid(72760, 1, "redacted") -- Fallout New Vegas Lonesome Road DLC - Fallout New Vegas DLC4
--setManifestid(72760, "4819448886064400670", 28827118)
-- Fallout New Vegas Gun Runners Arsenal (AppID: 72840)
addappid(72840)
addappid(72840, 1, "redacted") -- Fallout New Vegas Gun Runners Arsenal - Fallout New Vegas DLC5
--setManifestid(72840, "6228338984629967746", 132288070)
```

### What happens

when launching the game it gives me error

"application load error 5:0000065434"

### Log files

_No response_

### Additional context

<img width="1546" height="947" alt="Image" src="https://github.com/user-attachments/assets/77dd1ddf-1474-46b5-b765-9e0014084a2c" />

applying steamless to remove steamstub from the exe's (launcher and main game exe) fixes the issue and the game then boots normally from steam
<img width="1546" height="949" alt="Image" src="https://github.com/user-attachments/assets/adbe971e-ba9e-4341-9082-215111f4efa8" />

### Comments (0)

_No comments._

---

## Issue #150: [BUG] Possible conflict between games active via opensteamtools and original games.

- **State:** `open`
- **Labels:** bug
- **Author:** `daniel-types`
- **Created:** `2026-06-27T15:25:07Z` | **Updated:** `2026-06-27T15:25:07Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/150

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1782533657

### Windows version

Windows 11

### Describe the bug

Basically, I can't play a legitimate game that uses Denuvo while using the OpenSteamworks DLLs... that's basically the problem.

### Steps to reproduce

Description

### Expected behavior

Description

### Actual behavior

Description

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (0)

_No comments._

---

## Issue #151: [BUG] OpenSteamTool fails to launch Ubisoft games, Steam Workshop downloads are sometimes unsuccessful, and some Denuvo-encrypted games report an E12 error.

- **State:** `open`
- **Labels:** bug
- **Author:** `B-I-A-O`
- **Created:** `2026-06-27T16:34:39Z` | **Updated:** `2026-07-05T23:17:56Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/151

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1782533657

### Windows version

24h2

### Describe the bug

Issue 1: Almost all Ubisoft games won't open. Clicking the "Start Game" button briefly reverts to the "Start Game" state without launching the game. Example: Assassin's Creed Shadow. Switching to the SteamTools kernel allows the game to launch normally, indicating a bug in OpenSteamTools.

Issue 2: There's a chance of downloading 0B (zero-download) games from the Workshop without launching the download. This is not due to a missing Workshop key. Examples: Ghost Valley Eight Desolations and MECCHA CHAMELEON.

Issue 3: Some Denuvo-encrypted games will report an E12 error upon launch. Examples: NBA 2K26, some 2K Games titles, F124, etc.


### Steps to reproduce

none

### Expected behavior

none

### Actual behavior

none

### Log files

none

### Lua configuration (if relevant)

```lua
none
```

### Additional context

none

### Comments (4)

#### Comment 1 by `QianYI-Yan` at `2026-06-27T23:53:12Z`

育碧EA这种绑第三方平台的游戏不是除了微软第一方工作室不上验证的都玩不了吗

#### Comment 2 by `B-I-A-O` at `2026-06-28T04:26:37Z`

> 育碧EA这种绑第三方平台的游戏不是除了微软第一方工作室不上验证的都玩不了吗

Even if you own the genuine copy, you still can't play it.

#### Comment 3 by `barryhamsy` at `2026-07-01T13:57:14Z`

I can say this affected my monster hunter wild too, when i have OpenSteamTool.dll installed, it give this error 

<img width="419" height="186" alt="Image" src="https://github.com/user-attachments/assets/d895b82a-9dff-4828-8f15-daa4e7b9eb38" />

if i delete opensteamtool.dll, i dont have error, this game is legitly bought from steam.


#### Comment 4 by `Smealm` at `2026-07-01T16:38:48Z`

+1 on this bug. got watch dogs 2 and couldnt play the title until i removed the lua. tested and it does work with other unlockers so this is a OST issue.

---

## Issue #152: [BUG] Lag when launching apps with `steam://launch/<appid>`

- **State:** `open`
- **Labels:** bug
- **Author:** `starise`
- **Created:** `2026-06-28T23:30:09Z` | **Updated:** `2026-06-28T23:30:09Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/152

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1782533657

### Windows version

Windows 11 25H2 (26200.8655)

### Describe the bug

When launching apps using the link `steam://launch/<appid>` where `<appid>` is a ID matching a Lua script, there's a lag of like 5-6 seconds before opening the dialog for installation. While with a Steam owned app there's near zero lag.

### Steps to reproduce

1. Just launch `steam://launch/<lua_app_id>` from browser or link

### Expected behavior

Small lag.

### Actual behavior

Need to wait 5-6 seconds before something's happening.

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (0)

_No comments._

---

## Issue #155: [FEATURE] Is it possible to support configuring the Auth Session Ticket (ISteamUserAuth/AuthenticateUserTicket)?

- **State:** `closed` (`completed`)
- **Labels:** enhancement
- **Author:** `dc190`
- **Created:** `2026-07-01T16:37:11Z` | **Updated:** `2026-08-21T11:39:39Z` | **Closed:** `2026-08-21T11:39:39Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/155

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

The format can be roughly like this setauth_ticket(1361510, "14000000...")

### Proposed solution

Some games use this interface for online multiplayer. This way I can play online games on my alt account without enabling Family Sharing.

### Alternatives considered

_No response_

### Additional context

Hook related interfaces

### Comments (2)

#### Comment 1 by `AceSLS` at `2026-07-04T07:14:51Z`

AuthTickets get created from the AppOwnershipTickets. If you have one Steam should create it. Idk if it works with OST's method of injecting them though, so feel free to try.

#### Comment 2 by `dc190` at `2026-07-04T09:09:17Z`

Tickets can be generated, but I have no idea how to inject them.

---

## Issue #156: [FEATURE] Lock achievements after generating achievement schema

- **State:** `open`
- **Labels:** enhancement
- **Author:** `Smealm`
- **Created:** `2026-07-01T16:42:06Z` | **Updated:** `2026-07-08T18:57:15Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/156

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

some games when achievements are fetched come unlocked cause the accounts the achievements are fetched from already have some unlocked.

### Proposed solution

after fetching achievements for a lua game, lock them.
if a game is updated or new achievements are later added, lock the new ones.

### Alternatives considered
generate achievements via steamwebapi key rather than fetching from other steam accounts

### Additional context

_No response_

### Comments (3)

#### Comment 1 by `jacejupiter` at `2026-07-02T03:19:38Z`

its not easy to implement that..

#### Comment 2 by `Smealm` at `2026-07-02T19:23:02Z`

you can do this manually by using SAM to go to the game and lock them yourself after the game is initially added

#### Comment 3 by `Smealm` at `2026-07-08T18:57:02Z`

another idea considered: generate the achievements via steamwebapi key. achievement schema generated from your own api key when achievements schema needs to be fetched.

---

## Issue #157: [BUG] Not supported Steam version

- **State:** `open` (`reopened`)
- **Labels:** bug
- **Author:** `oyunbabaprosu3131-commits`
- **Created:** `2026-07-02T13:49:19Z` | **Updated:** `2026-10-20T14:42:52Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/157

### Body

### Prerequisites

- [ ] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

my account has uhm. the steam dont show the apı key

### Windows version

Windows 11 25H2  (26200.8737)

### Describe the bug

bro, please update supporting steamm ver, and th eror pages says TOML an other and:: Hi, I am receiving the "signature file not found" error after the latest Steam update. Here are my diagnostics:

Steam Build ID: 1766451605

Error Details:

OpenSteamTool version: 1.4.8

steamclient64.dll SHA: fbaf2bdc91b4d6ffc9b6d8626413c0bb1c9f842ce4666093f3c11c26677ae633

steamui.dll SHA: 069dc558ef3b3c929e53c50425a2efab6ca7e546c7a1b316df62a1c5732bf0

IPC spec missing error also occurring.

Could you please update the signatures for this build? Thanks!


### Steps to reproduce

<img width="1559" height="659" alt="Image" src="https://github.com/user-attachments/assets/343b5fd0-4e96-4ad7-a0eb-122c09df64fb" />
i launched steam with steamtoools 
and i see this think, 
but steam works, but, 
the game launc button chanced to "buy"

### Expected behavior

"I expect OpenSteamTool to hook into the latest Steam client (build 1766451605) without any signature errors and function normally."

### Actual behavior

The tool fails to hook into the Steam client and displays multiple 'signature file not found' and 'IPC spec missing' error dialogs upon startup."

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

<img width="1559" height="659" alt="Image" src="https://github.com/user-attachments/assets/a3b1ae54-03ae-4ff5-924c-c42a6232e656" />

<img width="423" height="202" alt="Image" src="https://github.com/user-attachments/assets/34f54c17-3c58-430a-a187-4fbd26080159" />

### Comments (3)

#### Comment 1 by `GanXinn` at `2026-07-03T17:27:03Z`

i can't find the public steam client version & my steam don't update the verison, could you please share the client's pack zip?

#### Comment 2 by `darkesth2o` at `2026-07-04T03:11:49Z`

june 25 build was 1782437068. Any reason you want support for an old build?

#### Comment 3 by `DaYang816` at `2026-07-20T13:11:10Z`

<img width="1437" height="534" alt="Image" src="https://github.com/user-attachments/assets/36c3a670-80ee-4726-a744-eaf90e867e0b" />
Steam Build ID: 1782866176
OpenSteamTool version: 1.4.8

---

## Issue #158: [BUG] Can't enable -onlinefix on owned game

- **State:** `open`
- **Labels:** bug
- **Author:** `hazre`
- **Created:** `2026-07-04T08:23:18Z` | **Updated:** `2026-08-11T19:46:25Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/158

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1783028805

### Windows version

Windows 11 25H2 (26200.8655)

### Describe the bug

It seems like onlinefix path is completely skipped if you own the game.

https://github.com/OpenSteam001/OpenSteamTool/blob/00984b41cc9713a278d87b5fcb7b6766be1948d8/src/Hook/Hooks_Misc.cpp#L31

### Steps to reproduce

Add `-onlinefix` to a game's launch argument.

### Expected behavior

Be able to force enable `-onlinefix` on owned games  and expect to do the spacewar trick.

### Actual behavior

It does nothing.

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

If this is intentional, can I ask why? I think there is a legit use case for situations where you want to play with someone that doesn't own the game and I think it would be a really good feature to just be able to force onlinefix to be able to do that.

### Comments (2)

#### Comment 1 by `pjy612` at `2026-07-04T08:42:00Z`

Add your own appid to lua

#### Comment 2 by `aitronz` at `2026-07-04T21:35:16Z`

there is a pull request that has not been merged yet with your issue: #146

---

## Issue #159: [FEATURE] Steam Input Community Layout support

- **State:** `open`
- **Labels:** enhancement
- **Author:** `ToxcGang`
- **Created:** `2026-07-06T04:52:24Z` | **Updated:** `2026-07-06T04:52:24Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/159

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

Steam Input Community Layouts are very useful for games with poor or missing controller support, especially on Steam Deck or for users who rely on controller accessibility. Right now, OpenSteamTool does not appear to fully support browsing, downloading, or applying Steam Input Community Layouts for added AppIDs.

This means users may have to manually recreate layouts, rely on personal templates, or try unreliable workarounds such as importing `steam://controllerconfig/...` links. It would be much more convenient if games added through OpenSteamTool could use Steam Input Community Layouts the same way normally owned Steam games do.

### Proposed solution

Please add support for Steam Input Community Layouts for AppIDs added through OpenSteamTool.

Ideally, this would allow:

- Browsing the Steam Input `Community Layouts` tab for the target AppID
- Downloading and applying community controller layouts
- Saving the selected layout per AppID
- Keeping compatibility with personal templates and custom user layouts

This would make controller support much better for games that need custom layout

### Alternatives considered

Current workarounds are limited:

- Manually recreating layouts
- Using personal templates
- Trying to import shared `steam://controllerconfig/...` links manually

These workarounds are inconvenient and do not provide the same experience as native Community Layout support.

### Additional context

Steam Input Community Layout support would be especially helpful for Steam Deck users and players who depend on controller accessibility. It would make OpenSteamTool feel more complete for games that need custom controller mappings.

### Comments (0)

_No comments._

---

## Issue #160: [BUG] When you start Steamfor the first time, you have to wait a minute before the fake added games show up.

- **State:** `open`
- **Labels:** bug
- **Author:** `Guiwow-am`
- **Created:** `2026-07-07T03:02:44Z` | **Updated:** `2026-09-13T18:10:40Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/160

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1782866176

### Windows version

Windows 11 25H2 26200.8037

### Describe the bug

在电脑开机之后，**首次**启动Steam客户端并登录你的Steam账户，我的Steam仓库里，并没有显示我假入库的游戏，必须等待大约1-2分钟之后，才可以正常显示出我假入库的游戏。（这个问题只发生在**首次**启动Steam的时候）

### Steps to reproduce

1.安装opensteamtools
2.注入游戏所对应的lua文件
3.重新启动电脑
4.**首次**打开Steam客户端
5.登录你的Steam账户
6.打开Steam仓库
7.并没有发现我要假入库的的游戏
8.等待大约1-2分钟
9.假入库的游戏出现

### Expected behavior

在重启电脑后，**首次**打开Steam客户端并登录我的Steam账号，应该立即显示假入库的游戏

### Actual behavior

在重启电脑后，**首次**打开Steam客户端并登录我的Steam账号，必须等待大约1-2分钟，才能显示假入库的游戏

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (5)

#### Comment 1 by `Guiwow-am` at `2026-07-07T03:27:33Z`

English：
**Describe the bug**
After turning on the computer, when you launch the Steam client for the first time and log into your Steam account, the games I Fake Added to my Steam library do not appear immediately. You have to wait about 1-2 minutes for the Fake Added games to show up properly. (This issue only happens the first time Steam is launched)

**Steps to reproduce**
1. Install opensteamtools
2. Inject the Lua file corresponding to the game
3. Restart your computer
4. Open the Steam client for the first time
5. Log in to your Steam account
6. Open your Steam library
7. Don’t see the game I want to fake-add
8. Wait about 1-2 minutes
9. The fake-added game will appear

**Expected behavior**
After restarting the computer, the first time I open the Steam client and log into my Steam account, it should immediately show the fake added games.

**Actual behavior**
After restarting the computer, when I first open the Steam client and log in to my Steam account, I have to wait about 1-2 minutes before the fake-added games show up.

#### Comment 2 by `Guiwow-am` at `2026-07-08T04:34:13Z`

<img width="2971" height="1824" alt="Image" src="https://github.com/user-attachments/assets/0c5bc554-f5a5-464d-856c-7d8ae91ef14a" />

<img width="3073" height="1824" alt="Image" src="https://github.com/user-attachments/assets/271e6360-4cd9-4380-91bd-87f976eabcef" />

#### Comment 3 by `bilibili8888` at `2026-07-08T11:03:28Z`

<img width="1102" height="736" alt="Image" src="https://github.com/user-attachments/assets/8fd8dca2-b17b-4e60-aefb-6d198c788928" />不都写了没网络啊。网络不行就用加速器



#### Comment 4 by `Guiwow-am` at `2026-07-09T04:02:15Z`

> <img alt="图片" width="1102" height="736" src="https://private-user-images.githubusercontent.com/230971626/618762869-8fd8dca2-b17b-4e60-aefb-6d198c788928.webp?jwt=eyJ0eXAiOiJKV1QiLCJhbGciOiJIUzI1NiJ9.eyJpc3MiOiJnaXRodWIuY29tIiwiYXVkIjoicmF3LmdpdGh1YnVzZXJjb250ZW50LmNvbSIsImtleSI6ImtleTUiLCJleHAiOjE3ODM1Njk5NDYsIm5iZiI6MTc4MzU2OTY0NiwicGF0aCI6Ii8yMzA5NzE2MjYvNjE4NzYyODY5LThmZDhkY2EyLWIxN2ItNGU2MC1hZWZiLTZkMTk4Yzc4ODkyOC53ZWJwP1gtQW16LUFsZ29yaXRobT1BV1M0LUhNQUMtU0hBMjU2JlgtQW16LUNyZWRlbnRpYWw9QUtJQVZDT0RZTFNBNTNQUUs0WkElMkYyMDI2MDcwOSUyRnVzLWVhc3QtMSUyRnMzJTJGYXdzNF9yZXF1ZXN0JlgtQW16LURhdGU9MjAyNjA3MDlUMDQwMDQ2WiZYLUFtei1FeHBpcmVzPTMwMCZYLUFtei1TaWduYXR1cmU9ZmY5Y2Y4YzNmYmNjZGQxMWZiM2Q0MTg1YmRkNWVlMTAzNDA5NDI4ZDQ1MGM3ZWQwMGI2NjQ4OGYzZWI1OThhOCZYLUFtei1TaWduZWRIZWFkZXJzPWhvc3QmcmVzcG9uc2UtY29udGVudC10eXBlPWltYWdlJTJGd2VicCJ9.K5aMX-KEDyAa0PwZNouCMgt80VVO_uDApMcWTnCUmpk">不都写了没网络啊。网络不行就用加速器

opensteamtools假入库是本地入库 无需网络 所以此问题与网络和加速器并无关联

#### Comment 5 by `bilibili8888` at `2026-07-09T09:15:12Z`

> > <img alt="图片" width="1102" height="736" src="https://private-user-images.githubusercontent.com/230971626/618762869-8fd8dca2-b17b-4e60-aefb-6d198c788928.webp?jwt=eyJ0eXAiOiJKV1QiLCJhbGciOiJIUzI1NiJ9.eyJpc3MiOiJnaXRodWIuY29tIiwiYXVkIjoicmF3LmdpdGh1YnVzZXJjb250ZW50LmNvbSIsImtleSI6ImtleTUiLCJleHAiOjE3ODM1Njk5NDYsIm5iZiI6MTc4MzU2OTY0NiwicGF0aCI6Ii8yMzA5NzE2MjYvNjE4NzYyODY5LThmZDhkY2EyLWIxN2ItNGU2MC1hZWZiLTZkMTk4Yzc4ODkyOC53ZWJwP1gtQW16LUFsZ29yaXRobT1BV1M0LUhNQUMtU0hBMjU2JlgtQW16LUNyZWRlbnRpYWw9QUtJQVZDT0RZTFNBNTNQUUs0WkElMkYyMDI2MDcwOSUyRnVzLWVhc3QtMSUyRnMzJTJGYXdzNF9yZXF1ZXN0JlgtQW16LURhdGU9MjAyNjA3MDlUMDQwMDQ2WiZYLUFtei1FeHBpcmVzPTMwMCZYLUFtei1TaWduYXR1cmU9ZmY5Y2Y4YzNmYmNjZGQxMWZiM2Q0MTg1YmRkNWVlMTAzNDA5NDI4ZDQ1MGM3ZWQwMGI2NjQ4OGYzZWI1OThhOCZYLUFtei1TaWduZWRIZWFkZXJzPWhvc3QmcmVzcG9uc2UtY29udGVudC10eXBlPWltYWdlJTJGd2VicCJ9.K5aMX-KEDyAa0PwZNouCMgt80VVO_uDApMcWTnCUmpk">不都写了没网络啊。网络不行就用加速器
> 
> opensteamtools假入库是本地入库 无需网络 所以此问题与网络和加速器并无关联

你离线启动试试就知道了，看他能不在无网的环境里加载成功！

---

## Issue #161: [BUG] CMake warning during compilation

- **State:** `open`
- **Labels:** bug
- **Author:** `s193067`
- **Created:** `2026-07-12T20:21:33Z` | **Updated:** `2026-07-12T20:21:33Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/161

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1782866176

### Windows version

_No response_

### Describe the bug

It's not really a bug, more of a minor CMake warning during compilation. Just passing that information along to you guys.

<img width="1796" height="1813" alt="Image" src="https://github.com/user-attachments/assets/d83b68d3-203f-43a5-b4c2-ed44f353bf2d" />

### Steps to reproduce

1. `git clone https://github.com/OpenSteam001/OpenSteamTool.git`
2. Open x64 Native Tools Command Prompt for VS
3. Navigate to the OpenSteamTool directory
4. Run build.bat

### Expected behavior

No warnings.

### Actual behavior

```
CMake Warning (policy) at cmake/Protobuf.cmake:31 (set):
  Policy CMP0218 is not set: The CMAKE_WARN_DEPRECATED and
  CMAKE_ERROR_DEPRECATED variables are ignored.  Run "cmake --help-policy
  CMP0218" for policy details.  Use the cmake_policy command to set the
  policy and suppress this warning.
Call Stack (most recent call first):
  CMakeLists.txt:42 (include)
This warning is for project developers.  Use -Wno-author or -Wno-policy to
suppress it.

CMake Warning (deprecated) at C:/Users/TRTSC/Documents/OpenSteamTool/.deps/protobuf-src/cmake/CMakeLists.txt:2 (cmake_minimum_required):
  Compatibility with CMake < 3.10 will be removed from a future version of
  CMake.

  Update the VERSION argument <min> value.  Or, use the <min>...<max> syntax
  to tell CMake that the project requires at least <min> but has been updated
  to work with policies introduced by <max> or earlier.
This warning is for project developers.  Use -Wno-author or -Wno-deprecated
to suppress it.
```

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (0)

_No comments._

---

## Issue #162: [BUG] Hello Kitty Island Adventure Denuvo dont work

- **State:** `open`
- **Labels:** bug
- **Author:** `MAX1MDEV`
- **Created:** `2026-07-13T11:27:34Z` | **Updated:** `2026-07-14T16:14:45Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/162

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1782866176

### Windows version

Windows 11 25H2 (26200.8655)

### Describe the bug

Denuvo dont work

### Steps to reproduce

1. Launch steam
2. Place manifest and lua
3. download game
4. launch game

### Expected behavior

game is launched

### Actual behavior

denuvo window message problem

### Log files

_No response_

### Lua configuration (if relevant)

```lua
addappid(2495100)
addappid(3359740)
addappid(3890520)
addappid(4055140)
addappid(2495101,0,"62b02a1a603b53787ec2fea81ea2b505fdca436fa17d52d82e3df9097e14fab7")
setManifestid(2495101,"4786979673709928496")
```

### Additional context

_No response_

### Comments (0)

_No comments._

---

## Issue #163: [DOCS] It doesn't explain how it actually works

- **State:** `closed` (`completed`)
- **Labels:** documentation
- **Author:** `wakeywakeynow`
- **Created:** `2026-07-16T10:44:48Z` | **Updated:** `2026-07-16T12:09:59Z` | **Closed:** `2026-07-16T12:09:59Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/163

### Body

### Location

README.md

### Kind of issue

Missing information

### Description

Yeah uhhh i have ZERO CLUE how to use this. I put the dll's and such from the latest release, then i made the config/lua, then i booted up steam and nothing changed! How do you use it?

### Suggested change

_No response_

### Comments (0)

_No comments._

---

## Issue #164: [BUG] No Internet Connection

- **State:** `open`
- **Labels:** bug
- **Author:** `Fluxerr`
- **Created:** `2026-07-17T21:44:14Z` | **Updated:** `2026-09-09T14:28:00Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/164

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1782866176

### Windows version

win 11

### Describe the bug

Suddely tried downloading a game that previously worked fine but now gets a No Internet Connection Error when downloading

### Steps to reproduce

1.Have latest dlls
2. Start steam 
3. Try downloading any game with the required lua installed
4. Notice the Error

### Expected behavior

App should download and run correctly without error

### Actual behavior

Leaves a No Internet Connection Error
ALL GAMES

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (4)

#### Comment 1 by `Jonathanchristianto` at `2026-07-18T15:41:40Z`

are you sure your lua config is correct?

#### Comment 2 by `Fluxerr` at `2026-07-19T18:53:32Z`

> are you sure your lua config is correct?

yes its for ever game that all used to work on the same version. It just suddenly stopped

#### Comment 3 by `RiCardolalala` at `2026-07-21T11:54:57Z`

You can create a manifest.lua file, paste the following code into it, and then place it in the <steam>/config/lua directory:
```
function fetch_manifest_code(gid)
    local body, st = http_get("https://20770407.xyz/manifest/" .. gid)
    if st == 200 and body and body:match("^%d+$") then
        return body
    end
    return nil
end

```

#### Comment 4 by `LIN949494` at `2026-09-09T14:27:59Z`

Me too, there's no internet connection for downloading now, and it stopped working after the update

---

## Issue #165: [FEATURE] 未来是否会考虑支持macos？

- **State:** `open`
- **Labels:** enhancement
- **Author:** `nekosayax`
- **Created:** `2026-07-20T07:40:22Z` | **Updated:** `2026-08-04T18:55:40Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/165

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

首先感谢作者开发和维护 OpenSteamTools，这是一款非常优秀的软件。

想请教一下，未来是否有计划支持 macOS（尤其是 Apple Silicon / M 系列芯片）？

### Proposed solution



无论是否有计划，都感谢作者一直以来对 OpenSteamTools 的维护与更新

### Alternatives considered



无论是否有计划，都感谢作者一直以来对 OpenSteamTools 的维护与更新

### Additional context

_No response_

### Comments (2)

#### Comment 1 by `ehgen0ng` at `2026-07-22T02:01:02Z`


https://github.com/ehgen0ng/OpenSteamTool/tree/macos-port

#### Comment 2 by `DarthGigi` at `2026-08-04T18:55:40Z`

+1 for macOS support

---

## Issue #166: [FEATURE] SUPPORT LINUX?

- **State:** `open`
- **Labels:** enhancement
- **Author:** `IsraTheKing98x`
- **Created:** `2026-07-21T18:16:00Z` | **Updated:** `2026-07-21T18:16:00Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/166

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

SUPPORT LINUX PLEASE

### Proposed solution

SUPPORT LINUX PLEASE

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (0)

_No comments._

---

## Issue #167: [FEATURE] How are things going with you lately, bro?

- **State:** `open`
- **Labels:** enhancement
- **Author:** `BIAO-001`
- **Created:** `2026-07-22T03:32:29Z` | **Updated:** `2026-07-22T03:32:29Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/167

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

How are things going with you lately, bro?

### Proposed solution

How are things going with you lately, bro?

### Alternatives considered

How are things going with you lately, bro?

### Additional context

How are things going with you lately, bro?

### Comments (0)

_No comments._

---

## Issue #168: [BUG] No longer working as of today

- **State:** `open`
- **Labels:** bug
- **Author:** `lambdastorm`
- **Created:** `2026-07-22T06:33:20Z` | **Updated:** `2026-07-24T17:01:49Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/168

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1784669098

### Windows version

Windows 10 21H2

### Describe the bug

Hi, I installed this program yesterday and it worked fine, was able to grab a few softwares. Today a steam update came and now the program doesn't work anymore. I tried reinstalling to no avail.

### Steps to reproduce

N/A

<img width="636" height="682" alt="Image" src="https://github.com/user-attachments/assets/e3f23c61-890a-4fdd-a0e2-f6964b9d89a9" />

### Expected behavior

Working

### Actual behavior

Does not work. 

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (4)

#### Comment 1 by `xiewenop-creator` at `2026-07-22T08:43:18Z`

me too

#### Comment 2 by `f0988` at `2026-07-22T15:36:54Z`

I found a fork (https://github.com/aitronz/OpenSteamTool-exp
) that works properly.

#### Comment 3 by `duziteng770` at `2026-07-23T01:29:20Z`

yes，i think this is the reason for Steam update.Steam released a new version yesterday.

#### Comment 4 by `133th4x0r` at `2026-07-23T04:16:27Z`

same

---

## Issue #169: [BUG] OST Debug v1.4.8 & Steam v1784669098 Network connection issue

- **State:** `open`
- **Labels:** bug
- **Author:** `h0kd33`
- **Created:** `2026-07-22T17:21:34Z` | **Updated:** `2026-09-09T08:30:12Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/169

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1784669098

### Windows version

Windows 11 25H2 (26200.8875)

### Describe the bug

OST Debug v1.4.8 & Steam v1784669098 Network connection issue
Switching between "opensteamtool" -> "wudrm" -> "steamrun" -> "opensteamtool" -> "wudrm" -> "steamrun" -> "opensteamtool" in the [manifest] was ineffective
After closing Steam, simply delete the opensteamtool folder and then restart Steam to download normally
Similar to the previous situation -> https://github.com/OpenSteam001/OpenSteamTool/issues/102#issuecomment-4689105183
However, this time, without recopying dwmapi.dll, OpenSteamTool.dll, and xinput1_4.dll to the Steam root directory, the download worked normally

### Steps to reproduce

The network connection issue appears to occur randomly, making it difficult to reproduce effectively

### Expected behavior

No network connection issue, downloads are working normally

### Actual behavior

Network connection issue, unable to download normally

### Log files

https://mega.nz/folder/CG4UXLZC#0EVsxi3Bjs_oxZN4Bs39Sw

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `h0kd33` at `2026-09-09T08:30:11Z`

@OpenSteam001
OST Debug v1.4.8 & Steam v1788652215 Network connection issue (update 20260909)
https://mega.nz/folder/nDBGxKZQ#uvd9Zdt_XAQ8YnVvGn8naQ

---

## Issue #171: [BUG] OpenSteamTools  Not working now

- **State:** `open`
- **Labels:** bug
- **Author:** `DarkLeaf172`
- **Created:** `2026-07-23T05:17:41Z` | **Updated:** `2026-10-01T15:06:47Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/171

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1784778118

### Windows version

Windows 11 24H2

### Describe the bug

when launching steam it says these 3 errors, but when i copy and pasted all the files in the opensteamtools zip it just fixed???? before i couldnt see my lua games and now i can play them normally



### Steps to reproduce

<img width="1268" height="544" alt="Image" src="https://github.com/user-attachments/assets/2a3a4c18-92d7-45b8-8d19-c9a2f93aadcb" />
[OpenSteamTool-1.4.8-Release.zip](https://github.com/user-attachments/files/30293263/OpenSteamTool-1.4.8-Release.zip)
<!-- Failed to upload "LowSpecsExperience_14_0_5_free.zip" -->
[Autoruns.zip](https://github.com/user-attachments/files/30293262/Autoruns.zip)
[AMD-APU-Tuning-Utility-2.0.5.8.zip](https://github.com/user-attachments/files/30293261/AMD-APU-Tuning-Utility-2.0.5.8.zip)

### Expected behavior

work normally showing alll games with play or install icon

### Actual behavior

for the first 2-3 opens, 3 windows pop up with errors

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (6)

#### Comment 1 by `RLlufee` at `2026-07-23T12:41:40Z`

@alwynjones3115-stack 
Is this bug related to Steam's DRM? And what is "DRM tokeer"? Is it an installer?

#### Comment 2 by `aitronz` at `2026-07-25T14:29:17Z`

You could try using my fork, but as the name states, it’s experimental: https://github.com/aitronz/OpenSteamTool-exp

#### Comment 3 by `xsohydra` at `2026-07-25T15:17:24Z`

just delete "opensteamtool.toml" in the steam root folder

#### Comment 4 by `StrikerFX` at `2026-07-25T20:40:03Z`

Something that has been happening to me since the last two opensteamtool updates is that Windows Defender deletes the DLLs from the zip file, flagging them as viruses. However, if I compile the build myself, it doesn't identify any of the three DLLs as viruses. Check to see if any of them were deleted. I compiled the current version (1.4.8) myself, and mine has been working normally ever since, even with the latest Steam updates.

#### Comment 5 by `DarkLeaf172` at `2026-07-29T06:18:14Z`

> just delete "opensteamtool.toml" in the steam root folder

this worked ty, and if u dont have the opensteamtool.toml file, make a new text document and rename it to opensteamtool.toml

#### Comment 6 by `lmfkeepup` at `2026-09-01T02:23:52Z`

> just delete "opensteamtool.toml" in the steam root folder

GOAT  
this really worked tysm

---

## Issue #174: PLEASE HELP THE GAME İS NOT LATEST VERSİON

- **State:** `open`
- **Labels:** bug
- **Author:** `suner-kf`
- **Created:** `2026-07-27T22:11:22Z` | **Updated:** `2026-07-28T13:40:36Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/174

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1784778118

### Windows version

_No response_

### Describe the bug

The Game luas are latest version of the game but opensteamtools downloading the old version of the game LİKE PEAK. the latest version of the game is 1.65 but OST is downloading 1.9.a its like 1 year ago!

### Steps to reproduce

1. Restart Steam
2. Download the game
3. Notice the game version is old

### Expected behavior

Downloading the latest version of the game

### Actual behavior

Downloading old version of the game

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (2)

#### Comment 1 by `h0kd33` at `2026-07-28T07:25:51Z`

During testing, please remove the game first, then re-download it to confirm the issue
1. Please confirm whether Lua is using the manifest binding -> setManifestid and whether it matches the manifest number you need
Refer to
https://github.com/OpenSteam001/OpenSteamTool/issues/101
https://github.com/OpenSteam001/OpenSteamTool/issues/102
2. Confirm if there is an older version manifest for the corresponding game in the Steam\depotcache folder. If so, please delete it (Important Please back up to another location before deleting)
3. Confirm the actual download manifest in the Steam\depotcache folder, the manifest that appeared during download, and whether it matches the manifest number you need
4. If you have confirmed the above steps but still have the problem, it is recommended to remove Steam and reinstall it, then re-confirm the first 3 steps. This may not solve the problem, but it's worth a try

#### Comment 2 by `suner-kf` at `2026-07-28T13:40:36Z`

ok i will test it thank you the lua is new my friend downloaded the game with ST. please contact me later

---

## Issue #176: [BUG] This is now DEAD, Some Games are not Booting anymore Showing Error 86.

- **State:** `open`
- **Labels:** bug
- **Author:** `Kristijan1001`
- **Created:** `2026-08-02T19:01:54Z` | **Updated:** `2026-08-27T11:32:46Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/176

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

..

### Windows version

_No response_

### Describe the bug

I dunno if DEV abandoned this but yeah, its pretty gg as of right now with some games. 

### Steps to reproduce

.

### Expected behavior

.

### Actual behavior

.

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (6)

#### Comment 1 by `crystalfreeze2k18-ctrl` at `2026-08-03T12:13:39Z`

how about you start fixing the error? instead opening issue
you can make OSTLua though I'm sure you can get over with it

#### Comment 2 by `Ran-Mewo` at `2026-08-03T12:22:08Z`

@crystalfreeze2k18-ctrl the main part of this project is closed source btw.
the thing that ensures it works on steam updates

#### Comment 3 by `idkjace` at `2026-08-03T13:52:29Z`

you mean steam-monitor? i have built the same system and each update it matches the original patterns that are uploaded, though im considering publish if there's something happened to this

#### Comment 4 by `Ran-Mewo` at `2026-08-03T14:14:48Z`

wah! please do >~<

#### Comment 5 by `FL1IP` at `2026-08-03T23:33:15Z`

@Kristijan1001 The patterns have been [updated](https://github.com/OpenSteam001/steam-monitor), just restart Steam

#### Comment 6 by `Ran-Mewo` at `2026-08-27T11:32:46Z`

@idkjace is it okay if you could publish your system? i'd love to have a look

---

## Issue #177: [BUG] A sudden Steam update has caused OpenSteamTool to stop working.

- **State:** `open`
- **Labels:** bug
- **Author:** `muzhi1374609`
- **Created:** `2026-08-03T23:13:45Z` | **Updated:** `2026-09-25T05:11:29Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/177

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1785787573

### Windows version

_No response_

### Describe the bug

steam今天的突然更新导致失效，重新下载了1.4.8版本重新导入lua文件失效，退出steam后重新登陆发现无法登录，且出现如文件所示报错，关闭报错后成功登录steam，但游戏全部恢复为购买状态。

<img width="582" height="643" alt="Image" src="https://github.com/user-attachments/assets/bb881570-167e-43fe-81d9-0209199cc24e" />

### Steps to reproduce

1.将dwmapi.dll，OpenSteamTool.dll和xinput1_4.dll文件放入steam根目录
2.在Steam\config\lua文件夹里放入lua文件
3.重启steam失败

### Expected behavior

OpenSteamTool 应该能正常识别我的 Steam 版本，顺利注入后游戏成功导入，启动时没有任何报错提示。

### Actual behavior

弹出了“Unsupported Steam Version”的警告，导致功能被禁用。

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (4)

#### Comment 1 by `CodingMoeButa` at `2026-08-04T02:00:43Z`

it seems that i have same problem

#### Comment 2 by `l972450649` at `2026-08-04T02:11:07Z`

一样


#### Comment 3 by `CodingMoeButa` at `2026-08-30T12:32:52Z`

这个项目还有人维护吗，不知道SteamTools那边是啥情况。

#### Comment 4 by `Hu-fu-L` at `2026-09-25T05:02:27Z`

README中写有steam版本兼容性，steam版本更新后需要重新在github raw或者jsDelivr CDN获取配置，但国区可能无法访问，导致使用的本地旧版配置，所以加载报错。可以尝试使用加速器加速GitHub后打开steam。我昨天有报错今天开加速器后没有了，并且可正常使用。
尝试后，之前使用清单下载的游戏可以正常开始游戏，但未下载的游戏无法下载，提示“网络错误”，这个只能等修复了


---

## Issue #179: [BUG] OnlineFix is not woking

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `dexter121212`
- **Created:** `2026-08-08T02:26:03Z` | **Updated:** `2026-08-09T11:16:18Z` | **Closed:** `2026-08-09T11:16:18Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/179

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1785799196

### Windows version

_No response_

### Describe the bug

when using -onlinefix  is ok to see or create the room in the lobby
but unable to connect to any or connect by anyother

test couple games but only 1 game is succeed connect

### Steps to reproduce

1

### Expected behavior

connect

### Actual behavior

disconnected

### Log files

[opensteamtool.zip](https://github.com/user-attachments/files/30849200/opensteamtool.zip)

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (0)

_No comments._

---

## Issue #180: [FEATURE] Can you upload the extract_tickets.exe tool?

- **State:** `open`
- **Labels:** enhancement
- **Author:** `Zzayyy`
- **Created:** `2026-08-09T03:52:34Z` | **Updated:** `2026-08-12T07:52:35Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/180

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

Can you upload the extract_tickets.exe tool?

### Proposed solution

Can you upload the extract_tickets.exe tool?

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `h0kd33` at `2026-08-09T07:40:28Z`

The v1.4.7 release page contains the URL for the build version of this tool
https://github.com/OpenSteam001/OpenSteamTool/releases/tag/v1.4.7

---

## Issue #181: [BUG] -onlinefix cant invite friends in spacewar

- **State:** `open`
- **Labels:** bug
- **Author:** `RingoCrystal`
- **Created:** `2026-08-10T04:09:57Z` | **Updated:** `2026-08-10T04:09:57Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/181

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1785799196

### Windows version

_No response_

### Describe the bug

I tried to create a room in the game “Peak” to invite friends to join. In theory, I should be able to use “spacewar” in the invitation, but there is no invitation button.

### Steps to reproduce

1. Adding a Game Using Lua
2. Add a startup item - onlinefix
3. Launch the game
4. Enter the Lobby and Invite Friends
5. Go to the Invitation Screen

### Expected behavior

The invitation interface is supposed to work by clicking on a friend to get an invitation link—the friend is also from the Lua-added version—but I can't send an invitation link here.

### Actual behavior

Unable to send an invitation link

### Log files

_No response_

### Lua configuration (if relevant)

```lua
addappid(3527290, 1, "499eb049b24a30730d5926e9cf72bfa9237d1a7f6de06e94a05e9c2c01348478")
addappid(3527291, 1, "f55585bb6a00ba332421256f80ba05e27afc38fec6170b9a763138244c506f05")
```

### Additional context

_No response_

### Comments (0)

_No comments._

---

## Issue #182: [BUG] A lots of bugs

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `NoSpEeDRU`
- **Created:** `2026-08-10T14:44:49Z` | **Updated:** `2026-11-27T20:12:57Z` | **Closed:** `2026-11-27T20:12:57Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/182

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

 1785799196 1785799196

### Windows version

Windows 10 

### Describe the bug

<img width="1920" height="1200" alt="Image" src="https://github.com/user-attachments/assets/6dc03079-c431-4b11-906b-5a3e38b6cfe5" />

### Steps to reproduce

Js launch steam

### Expected behavior

Games has buy button

### Actual behavior

Games has buy button

### Log files

[achievement.log](https://github.com/user-attachments/files/30903442/achievement.log)
[decryptionkey.log](https://github.com/user-attachments/files/30903441/decryptionkey.log)
[ipc.log](https://github.com/user-attachments/files/30903454/ipc.log)
[keyvalue.log](https://github.com/user-attachments/files/30903446/keyvalue.log)
[main.log](https://github.com/user-attachments/files/30903440/main.log)
[manifest.log](https://github.com/user-attachments/files/30903449/manifest.log)
[misc.log](https://github.com/user-attachments/files/30903447/misc.log)
[netpacket.log](https://github.com/user-attachments/files/30903445/netpacket.log)
[onlinefix.log](https://github.com/user-attachments/files/30903451/onlinefix.log)
[package.log](https://github.com/user-attachments/files/30903452/package.log)
[pics.log](https://github.com/user-attachments/files/30903453/pics.log)
[pipe.log](https://github.com/user-attachments/files/30903450/pipe.log)
[platform.log](https://github.com/user-attachments/files/30903444/platform.log)
[richpresence.log](https://github.com/user-attachments/files/30903443/richpresence.log)
[steamui.log](https://github.com/user-attachments/files/30903448/steamui.log)

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (0)

_No comments._

---

## Issue #185: [FEATURE] custom appid for the -onlinefix

- **State:** `open`
- **Labels:** enhancement
- **Author:** `HRTMC`
- **Created:** `2026-08-14T03:12:34Z` | **Updated:** `2026-08-14T11:15:57Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/185

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

it would be nice to able to change the appid for the onlinefix to something other than 480 (spacewar)

### Proposed solution

extend the launch option to something such as "-onlinefix 0000"

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (2)

#### Comment 1 by `madoiscool` at `2026-08-14T03:59:27Z`

Is this useful for any games specifically?

#### Comment 2 by `HRTMC` at `2026-08-14T11:15:42Z`

Some games such as Stronghold 2 and Stronghold Legends spam the lobby list with a bunch of fake lobbies when spacewar is used and some games straight up patched that id, like Resident Evil 6.

---

## Issue #186: [FEATURE] Is it possible to build a new release

- **State:** `open`
- **Labels:** enhancement
- **Author:** `pvzcxw`
- **Created:** `2026-08-17T04:32:24Z` | **Updated:** `2026-08-26T01:42:29Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/186

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

Is it possible to build a new release? I noticed there are new updates in the code area, but the release has not been rebuilt. To be honest, I am studying a new cloud archiving method, so I need support for this API.

### Proposed solution

build the latest opensteamtools 

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (5)

#### Comment 1 by `s193067` at `2026-08-21T16:06:38Z`

There's a guide on how to do it in the [README](https://github.com/OpenSteam001/OpenSteamTool#build) section, although it's not very detailed, so here's a better version:

1. Download "Build Tools for Visual Studio 2026" from [here](https://visualstudio.microsoft.com/downloads/#build-tools-for-visual-studio-2026).

2. In the installer select "Desktop development with C++".

<img width="1920" height="1080" alt="Image" src="https://github.com/user-attachments/assets/7642cba2-b139-4fc4-a430-0aa35aaf2889" />

3. You can uncheck all the optional components (as they take up space), but make sure to leave these 3, as they're neccesary.

<img width="384" height="133" alt="Image" src="https://github.com/user-attachments/assets/3f224b03-23f7-4ed1-81ef-c43afa202154" />

4. After it's installed, you should be able to launch "x64 Native Tools Command Prompt for VS" from Windows search.

<img width="1176" height="960" alt="Image" src="https://github.com/user-attachments/assets/c84ae8bf-882c-4f14-9639-8f2b52f8f26c" />

5. It will open a special command prompt. Navigate to where you downloaded the repository with the `cd` command, then run 'build.bat' and wait for it to finish (it might take a while).

<img width="1348" height="765" alt="Image" src="https://github.com/user-attachments/assets/430f79fa-bd66-4f3c-884e-32ecd47ce3c2" />

6. Once done, you will find the required dll files in `..\OpenSteamTool\build\Release\`

<img width="803" height="366" alt="Image" src="https://github.com/user-attachments/assets/238d5288-e0a7-4d3f-b430-4221ea19ebb1" />

7. Then just drop all of them in your Steam folder and you're done!

#### Comment 2 by `aitronz` at `2026-08-21T16:52:22Z`

I maintain a fork where I build releases with the latest merged upstream PRs. Since the upstream release hasn’t been updated in a while, you can check the fork for a build based on the latest changes.

https://github.com/aitronz/OpenSteamTool-exp

#### Comment 3 by `pvzcxw` at `2026-08-22T12:29:24Z`

I understand that for developers, building a new version is easy, but for ordinary users, the only update channel is still the official repository, and other dependent tools can only spread based on official updates. So what I really want to know is whether the official repository is still being updated. However, it now seems that the answer is no.

#### Comment 4 by `s193067` at `2026-08-23T11:59:32Z`

I made a step-by-step guide intended for ordinary users, not developers. Are any steps unclear? Please let me know if I can improve the guide.

#### Comment 5 by `mmxlyo` at `2026-08-26T01:42:29Z`

You can fork the project and use Actions to build it; this is the simplest and most convenient method.

---

## Issue #187: [FEATURE] How does the drm.steam.run website steamtools workflow work?

- **State:** `closed` (`completed`)
- **Labels:** enhancement
- **Author:** `luqman-v1`
- **Created:** `2026-08-24T14:05:23Z` | **Updated:** `2026-08-30T10:54:37Z` | **Closed:** `2026-08-30T10:54:37Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/187

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

The drm.steam.run website is no longer accessible; I don't know the reason why. All I know is that we used to be able to share Denuvo tokens via that site and input them directly using SteamTools, which made it easy for others to share their tokens through the website.

### Proposed solution

I would like to know how the drm.steam.run website works and whether that method can be applied to OpenSteamTool.

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (2)

#### Comment 1 by `mmxlyo` at `2026-08-26T01:40:46Z`

It would be best to contact the official SteamTools team, though it seems they haven't been active for quite some time.

#### Comment 2 by `luqman-v1` at `2026-08-27T03:17:13Z`

> It would be best to contact the official SteamTools team, though it seems they haven't been active for quite some time.

After reviewing the OpenSteamTool documentation, the process appears to be the same. The tool automatically saves these values to the Windows Registry at HKCU\Software\Valve\Steam\Apps\<AppId>.

i will try this later. thankyou

---

## Issue #188: [FEATURE] Add a way to to install games automatically

- **State:** `open`
- **Labels:** enhancement
- **Author:** `jvrcruzGAMES`
- **Created:** `2026-08-30T17:17:43Z` | **Updated:** `2026-09-06T15:50:24Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/188

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

Currently, you can only add games, users must manually click the install button on the Steam client to install the game

### Proposed solution

It would be great if it was possible to use some type of API (IPC, CLI, etc) to call the Steam client to add a game

### Alternatives considered

Tried using steam's built in console, but it gives the error that the game is not decrypted (but when I click to try again manually, it works)

### Additional context

_No response_

### Comments (2)

#### Comment 1 by `GanXinn` at `2026-09-06T04:08:35Z`

try steam://install/<appid>

#### Comment 2 by `jvrcruzGAMES` at `2026-09-06T15:50:24Z`

> try steam://install/<appid>

Steam's steam://install/<appid> always prompts the user for install options such as which library (disk) to install the game to, as well as short cut options
I wanted something fully automated, that would allow remote game installs (similar to what's possible via the official steam mobile app)

---

## Issue #189: [DOCS]steamclient64.dll updated, OST is not work. maybe need update version

- **State:** `open`
- **Labels:** documentation
- **Author:** `hu1110`
- **Created:** `2026-09-02T10:23:35Z` | **Updated:** `2026-09-13T02:57:10Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/189

### Body

### Location

steamclient64.dll

### Kind of issue

Missing information

### Description

<img width="476" height="562" alt="Image" src="https://github.com/user-attachments/assets/0efbee80-37f7-47ea-b958-37a0650028d5" />
The prompt function has failed. The steam dll has been updated and cannot be adapted. Request for update

### Suggested change

_No response_

### Comments (5)

#### Comment 1 by `hu1110` at `2026-09-02T10:25:32Z`

<img width="476" height="562" alt="Image" src="https://github.com/user-attachments/assets/11641d93-3bed-4e20-8b75-8231a38b5c0a" />

#### Comment 2 by `NightZed` at `2026-09-02T14:12:56Z`

> signature file not found

This might work: Try deleting the opensteamtool.toml file and then restarting Steam.

#### Comment 3 by `hazre` at `2026-09-10T10:49:46Z`

Yeah I get this now too 

<img width="224" height="152" alt="Image" src="https://github.com/user-attachments/assets/cac7b891-23df-4916-99df-4037bf86445a" />

#### Comment 4 by `hu1110` at `2026-09-12T17:38:51Z`

@hazre  delete a file to solve.   "steam/opensteamtool.toml" 

#### Comment 5 by `hazre` at `2026-09-13T02:57:10Z`

yeah it doesn't work. but I managed to get it working for myself on this fork https://github.com/hazre/OpenSteamTool

Also need update to date tomls since https://github.com/OpenSteam001/steam-monitor seems broken. Also made my own steam monitor https://github.com/hazre/steam-monitor that's automatic, done by github actions.

also set this in `opensteamtool.toml`, since both opensteamtool.com and steam.run are down.

```toml

[manifest]
url = "wudrm"
```

---

## Issue #190: [FEATURE] Support for additional with handling of IDs for Inv/MTX/Subs within manifests

- **State:** `open`
- **Labels:** enhancement
- **Author:** `rpcarvalheira`
- **Created:** `2026-09-03T12:09:00Z` | **Updated:** `2026-09-03T12:09:21Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/190

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

OST already knows how to register and validate most identifiers: `AppID`, `SubID`/`PackageID`, `DepotID`, `StoreID`, `GID` and the rest. What it has no support for yet is for another growing side of the store commerce. A large number of games sell DLC, items and subscriptions through the inventory and microtransactions systems instead of using plain package ownership. 

The request is twofold. First, let manifests declare `ItemDefID` and `ProductID` alongside the existing manifests. Second, have OST generate and validate the derived per-player IDs, so games that verify entitlements through inventory structures can actually run instead of failing on unknown fields. This covers subscription-based content, DLC sold through the inventory system, and games using the store `inventory`, `inventory market` and `microtransactions` as their storefront.

### Proposed solution

Two directive forms, depending on which identifier should lead:

```lua
addprodid(prodid_st_01,Test Item#1,20230419T025543Z,1,f,f,f)
# productID / ItemDefID / date created / quantity / tradable / marketable / commodity
```

```lua
additemdefid(Test Item#1,prodid_st_01,20230419T025543Z,1,f,f,f)
# ItemDefID / productID / date created / quantity / tradable / marketable / commodity
```
`ProductID` has nothing to do with `PackageID`/`SubID`, but some examples could overlap with existing `PackageID` terminology, so I've changed them to `prodid` for better readability.

Same data either way, one form anchored on the product and the other on the item definition while booleans keep the t/f convention used in the manifest files. A trailing price field is technically possible, since the inventory (defined as field "1" in store DB) schema carries localized prices like `USD100 JPY100 EUR100 GB100 RUB100 TWD100 BRL100 KRW100`, but I'd leave it out as it seems unuseful, as price being a store metadata contributes nothing to ownership checks or signature validation.

### Lifecycle to model

A studio registers an MTX item or subscription in the Sworks inventory dashboard, say `ItemDefID` 101 for a Golden Sword. A user decides to buy, and the game client asks the studio backend to initialize a transaction (`InitTxn`). The backend creates an OrderID tied to that `ItemDefID`, already registered on the Sworks side. The client resolves `MicroTxnAuthorizationResponse_t` locally and requests a overlay interaction, and the overlay pops up in front of the user for that `OrderID`. Payment gets approved. The backend then posts the official `FinalizeTxn` call, and on success, store generates a `TransID` derived from the `OrderID`, associated with both the user's `StoreID` and the `AppID`, recording ownership of the `ItemDefID` or `AgreementID`. The store mints a permanent `AssetID` for that player, linked to the `TransID` and back to the master `ItemDefID` schema. For recurring subscriptions the `TransID` related to the `AgreementID` renews each cycle, which is what lets the backend extend the expiration timestamp automatically.

The relationship in one line:

```text
TransID -> FinalizeTxn -> instances -> AssetID / ItemID (unique VIN)
                                        |
                                        +-> instantiated from ItemDefID / ProductID (blueprint)
```

### Alternatives considered

When a studio wants every item instance a player owns, it queries the Inventory Service, either on the client (convenient for UI) or from its own backend (required for anti-cheat validation). OST should be able to support both shapes of verification.

The offline path matters most here. Since the store client constantly maintains an encrypted, cached copy of the user's inventory, and `IStoreInventory (needs replacement of the name)` lets a game export that cache as a signed binary block and pass it back into the API `(StoreInventory()->DeserializeResult) - (needs replacement of the name)` to unpack, all signature validation against the store internal public keys happens locally, so it works without internet connection, provided the store client itself is running. To tamper with a single byte or inject an unowned `AssetID` means that the check fails instantly, so, for most single-player and offline titles, the launch check is still within the same usage of `DeserializeResult` on the cached blob before the game lets the player in.

Online, the flow is server-authoritative. On join, the client calls `GetAllItems` and sends the resulting payload to the server, which posts it to the store's `GetInventory` online API and only loads items into the active session once the cloud ledger confirms the player actually holds those AssetIDs. In this flow, I'm almost certain that a check between all kinds of unique IDs generated along the way (including the StoreID) happens, so it becomes way more complex.

In my personal opinion, the creation of keys could be emulated via a proxy that welcomes any value of keys as this is a offline check, or one that creates its own encrypted key and validates other keys with it (so that instead of emulation, OST would become a proxy for this operation). However, as I'm not a developer and not very well knowledgeable of OST code and how it works, I could be blatantly wrong.

### Additional context

One design point worth settling before any implementation. `AssetID`, `TransID` and `AgreementID` are issued by the store servers, and no manifest can derive them. When a purchase runs under emulation, OST can generate structurally correct values and keep the linkage so that every `AssetID` it mints points at a declared `ItemDefID` and is bound to the `StoreID` and `AppID` that performed the purchase, which is what makes locally built stubs and blobs verifiable, as the store client encrypts, game requests values, store client verifies and returns these as valid. For artifacts that originated on the store, the useful behavior is validation, meaning to check formats and confirm that referenced `ItemDefID` are actually declared, flagging anything inconsistent, since Valve's signing keys are private and nothing in this feature reproduces a genuine inventory signature. 

Where a game insists on verifying one locally, that's the same key-substitution problem OST already handles, and out of scope for this request. In the registry itself, it would help to keep the two classes visibly distinct, declared definitions (`ItemDefID`, `ProductID`) versus issued instance data (`AssetID`, `TransID`, `AgreementID`), including in error messages. This should only work for games that doesn't verify these online via APIs, meaning that it also wouldn't work with (most) online games.

### Expected Results

OST parses `additemdefid` and `addprodid` lines into the registry, a simulated purchase produces a `TransID` and a permanent `AssetID` bound to the buyer's `StoreID`, the `AppID` and the declared `ItemDefID`, the mapping survives a restart, and the docs spell out the `ProductID` versus `PackageID` distinction. Existing manifests keep working untouched, new manifests could also contain game items, as their IDs (except those unique ones) are available at the store DB.

### Comments (0)

_No comments._

---

## Issue #194: [FEATURE] 自动清单无了？

- **State:** `open`
- **Labels:** enhancement
- **Author:** `NilHenard`
- **Created:** `2026-09-09T06:08:16Z` | **Updated:** `2026-10-15T22:53:03Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/194

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been requested.

### Problem / motivation

自动获取manifest的上游API是steam官方的还是民间的，怎么封堵了？

### Proposed solution

不想回到找清单时代

### Alternatives considered

_No response_

### Additional context

_No response_

### Comments (13)

#### Comment 1 by `mmxlyo` at `2026-09-09T06:27:59Z`

没了，都一样

#### Comment 2 by `kdw-code` at `2026-09-09T06:51:56Z`

Valve patched the manifest request code exploit. 

#### Comment 3 by `shakebaby2023` at `2026-09-09T07:37:18Z`

一样，都来找作者了

#### Comment 4 by `bilibili8888` at `2026-09-09T07:56:22Z`

作者没有维护很久了，希望很渺茫！

#### Comment 5 by `chumenliuxiang` at `2026-09-09T10:56:08Z`

佬们现在还有能用的吗

#### Comment 6 by `luckkingboy66` at `2026-09-10T01:46:57Z`

获取清单的url返回的request code无法过验证，应该是后端换算法了，试了一下官方后端签发的code可以正常获取manifest，但是官方接口获取code需要账户有对应depot所有权，现在内置的三个上游的算法都过时了，这部分也没开源，跟本项目无关系

#### Comment 7 by `Erhuangjing` at `2026-09-10T18:46:50Z`

[Steam游戏下载修复指南（Agent执行手册）.md](https://github.com/user-attachments/files/32071501/Steam.Agent.md)
让ds写了一个引导用户手动更新manifest的方法，大佬们可以参考或者丢给自家ai让他帮你弄，这期间感觉可以临时替代一下

#### Comment 8 by `Berkecann` at `2026-09-13T10:04:33Z`

There is now a working solution for this.

Steam's September 9 update blocked the previous anonymous manifest request-code method. I found a new approach and made it available through https://manifest.manifestdex.com.

PR #200 adds it to OpenSteamTool as an optional provider:

```toml
[manifest]
url = "manifestdex"
```

#### Comment 9 by `Hey-lgtm23` at `2026-09-15T14:27:24Z`

> There is now a working solution for this.
> 
> Steam's September 9 update blocked the previous anonymous manifest request-code method. I found a new approach and made it available through https://manifest.manifestdex.com.
> 
> PR [#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200) adds it to OpenSteamTool as an optional provider:
> 
> [manifest]
> url = "manifestdex"

I am a beginner, could you teach me in detail how to do these?

#### Comment 10 by `Berkecann` at `2026-09-15T14:30:53Z`

> > There is now a working solution for this.
> > Steam's September 9 update blocked the previous anonymous manifest request-code method. I found a new approach and made it available through https://manifest.manifestdex.com.
> > PR [#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200) adds it to OpenSteamTool as an optional provider:
> > [manifest]
> > url = "manifestdex"
> 
> I am a beginner, could you teach me in detail how to do these?

You can simply place this 3 dlls to your steam folder, https://api.manifestdex.com/manifestdexcore-files.zip

#### Comment 11 by `Hey-lgtm23` at `2026-09-15T14:56:12Z`

> > > 现在已经有了可行的解决方案。 Steam在9月9日的更新封锁了之前的匿名清单请求代码方式。我找到了一种新方法，并通过 https://manifest.manifestdex.com 提供。 PR [#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200) 将其作为可选提供者添加到 OpenSteamTool： [manifest] URL = “manifestdex”
> > 
> > 
> > 我是初学者，你能详细教我怎么做吗？
> 
> 你可以把这3个DLL放到你的Steam文件夹里，https://api.manifestdex.com/manifestdexcore-files.zip

It doesn't seem to be working, but thanks for your reply anyway.

#### Comment 12 by `Hey-lgtm23` at `2026-09-16T12:27:09Z`

> > > 现在已经有了可行的解决方案。 Steam在9月9日的更新封锁了之前的匿名清单请求代码方式。我找到了一种新方法，并通过 https://manifest.manifestdex.com 提供。 PR [#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200) 将其作为可选提供者添加到 OpenSteamTool： [manifest] URL = “manifestdex”
> > 
> > 
> > 我是初学者，你能详细教我怎么做吗？
> 
> 你可以把这3个DLL放到你的Steam文件夹里，https://api.manifestdex.com/manifestdexcore-files.zip

I re-added it using the opensteamtool and found that it can now be downloaded. Games without Denuvo DRM are playable.

#### Comment 13 by `Lrx0329` at `2026-10-15T22:53:03Z`

> 13\. > > > 现在已经有了可行的解决方案。 Steam在9月9日的更新封锁了之前的匿名清单请求代码方式。我找到了一种新方法，并通过 https://manifest.manifestdex.com 提供。 PR [#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200) 将其作为可选提供者添加到 OpenSteamTool： [manifest] URL = “manifestdex”
>      > > 
>      > > 
>      > > 我是初学者，你能详细教我怎么做吗？
>      > 
>      > 
>      > 你可以把这3个DLL放到你的Steam文件夹里，https://api.manifestdex.com/manifestdexcore-files.zip
>      
>      
>      I re-added it using the opensteamtool and found that it can now be downloaded. Games without Denuvo DRM are playable.

how do you re-add three dlls,I just copy to my steam folder and nothing happened.

---

## Issue #195: [BUG] No Internet Connection, Fail to download games and updates

- **State:** `open`
- **Labels:** bug
- **Author:** `juliocoliveira`
- **Created:** `2026-09-09T17:24:29Z` | **Updated:** `2026-09-19T18:56:20Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/195

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1788652215

### Windows version

25H2 (26200.9445)

### Describe the bug

<img width="1900" height="948" alt="Image" src="https://github.com/user-attachments/assets/7c6eba45-9283-475f-bed6-908dd323436b" />

### Steps to reproduce

Put the DLLS.
Install steam.
Run.
Add games.
Download.

### Expected behavior

Download the game

### Actual behavior

No Internet Connection

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (32)

#### Comment 1 by `borgox` at `2026-09-09T19:23:32Z`

Same bug for me too, To fix you have to download the .manifest (s) file manually and place them in /depotcache.


#### Comment 2 by `MAX1MDEV` at `2026-09-09T19:33:25Z`

> Same bug for me too, To fix you have to download the .manifest (s) file manually and place them in /depotcache.

I do the same every time through sites that give me zip files, mb I dont understand what are u talk abt

#### Comment 3 by `juliocoliveira` at `2026-09-09T19:36:42Z`

> > Same bug for me too, To fix you have to download the .manifest (s) file manually and place them in /depotcache.
> 
> I do the same every time through sites that give me zip files, mb I dont understand what are u talk abt

Simple, If you use automatic ways like Lua Tools, or Sky Tools, to download the lua files, this makes the download of games not working.
If you download and paste the files in the lua folder and depotcache folder manually you are not affected.

#### Comment 4 by `WholeHorse` at `2026-09-09T19:42:21Z`

> Same bug for me too, To fix you have to download the .manifest (s) file manually and place them in /depotcache.

Thank you very much. It worked for me!

#### Comment 5 by `juliocoliveira` at `2026-09-09T19:58:52Z`

I guess the feature of "Support auto manifest download via opensteamtool" is not working anymore, That's why the "No Internet Connection".

#### Comment 6 by `k4fff` at `2026-09-09T21:41:26Z`

any good sources y'all get the full manifests from?

#### Comment 7 by `juliocoliveira` at `2026-09-09T22:05:21Z`

Putting the manifests don't work for me still "No internet Connection".

#### Comment 8 by `juliocoliveira` at `2026-09-09T22:05:46Z`

> any good sources y'all get the full manifests from?

https://hubcapmanifest.com/

#### Comment 9 by `GuiMasTerz7-dev` at `2026-09-10T02:46:00Z`

> Putting the manifests don't work for me still "No internet Connection".

 Clear the download cache in steam settings, after that, put the manifest in the depotcache folder and try install the game, this solved my problem

#### Comment 10 by `LIN949494` at `2026-09-10T07:20:55Z`

> > 你们是从哪些可靠的渠道获取完整清单的？
> 
> https://hubcapmanifest.com/

"Doctor, I've created a depotcache folder in the STEAM root directory. By putting all the .LUA and .manifest files into it, I can download normally. But what if there's no manifest file? Also, the manifest website you provided requires permission and I can't access it."

#### Comment 11 by `LIN949494` at `2026-09-10T08:48:34Z`

> <img alt="Image" width="1282" height="939" src="https://private-user-images.githubusercontent.com/230971626/649326990-88b8aa35-3288-4ca5-a7c1-f4df882eb2e5.png?jwt=eyJ0eXAiOiJKV1QiLCJhbGciOiJIUzI1NiJ9.eyJpc3MiOiJnaXRodWIuY29tIiwiYXVkIjoicmF3LmdpdGh1YnVzZXJjb250ZW50LmNvbSIsImtleSI6ImtleTUiLCJleHAiOjE3ODkwMzAzMDMsIm5iZiI6MTc4OTAzMDAwMywicGF0aCI6Ii8yMzA5NzE2MjYvNjQ5MzI2OTkwLTg4YjhhYTM1LTMyODgtNGNhNS1hN2MxLWY0ZGY4ODJlYjJlNS5wbmc_WC1BbXotQWxnb3JpdGhtPUFXUzQtSE1BQy1TSEEyNTYmWC1BbXotQ3JlZGVudGlhbD1BS0lBVkNPRFlMU0E1M1BRSzRaQSUyRjIwMjYwOTEwJTJGdXMtZWFzdC0xJTJGczMlMkZhd3M0X3JlcXVlc3QmWC1BbXotRGF0ZT0yMDI2MDkxMFQwODQ2NDNaJlgtQW16LUV4cGlyZXM9MzAwJlgtQW16LVNpZ25hdHVyZT1iNTU2OGE4OGYxYzIwZDlkZDQyYmIyZTMyOTY0MGY0NDFkNTE1YjVkMTczNTUyZWZkZjZiMDgzZWJhMTMxODRhJlgtQW16LVNpZ25lZEhlYWRlcnM9aG9zdCZyZXNwb25zZS1jb250ZW50LXR5cGU9aW1hZ2UlMkZwbmcifQ.wzl8l13ULxVNlivstTkjpKul2mymDmL9jnH4052My-0"> 目前这个可以
现在需要把.manifest扔lua里面，而且每一个都要重新放进去一次，清单有些没有.manifest文件，你的这个怎么下载呢

#### Comment 12 by `bilibili8888` at `2026-09-10T08:51:46Z`


这个作者应该是正版的授权加载到清单里，然后分发到下载，因为购买的正版游戏有限，所以冷门游戏大多没有


#### Comment 13 by `LIN949494` at `2026-09-10T08:57:51Z`

> 这个作者应该是正版的授权加载到清单里，然后分发到下载，因为购买的正版游戏有限，所以冷门游戏大多没有

现在要如何就解决这个麻烦？

#### Comment 14 by `bilibili8888` at `2026-09-10T09:01:03Z`

> > 这个作者应该是正版的授权加载到清单里，然后分发到下载，因为购买的正版游戏有限，所以冷门游戏大多没有
> 
> 现在要如何就解决这个麻烦？

目前就这个能代替玩，彻底解决的话就慢慢等，也许等不到！

#### Comment 15 by `LIN949494` at `2026-09-10T09:03:49Z`

> > > 这个作者应该是正版的授权加载到清单里，然后分发到下载，因为购买的正版游戏有限，所以冷门游戏大多没有
> > 
> > 
> > 现在要如何就解决这个麻烦？
> 
> 目前就这个能代替玩，彻底解决的话就慢慢等，也许等不到！

如何下载你这个入库

#### Comment 16 by `juliocoliveira` at `2026-09-10T12:45:35Z`

> > > 你们是从哪些可靠的渠道获取完整清单的？
> > 
> > 
> > https://hubcapmanifest.com/
> 
> "Doctor, I've created a depotcache folder in the STEAM root directory. By putting all the .LUA and .manifest files into it, I can download normally. But what if there's no manifest file? Also, the manifest website you provided requires permission and I can't access it."

You have to be in their discord server: https://discord.com/invite/hubcapsmanifest

#### Comment 17 by `juliocoliveira` at `2026-09-10T12:51:49Z`

> > Putting the manifests don't work for me still "No internet Connection".
> 
> Clear the download cache in steam settings, after that, put the manifest in the depotcache folder and try install the game, this solved my problem

I managed to clear the cache, I'm able to download some games. But still the update for the blood of dawnwalker I cannot, still gives "no internet connection"

#### Comment 18 by `nomi541` at `2026-09-10T16:04:10Z`

For those who still don’t know, the “No Internet Connection” error is caused by a failure to download the manifest from Steam’s CDN.
Until recently, this tool dynamically fetched game manifests from Steam’s official CDN servers. However, Steam changed this system a few days ago. The servers now verify account ownership before providing the manifests, meaning that only accounts that legitimately own the game can download them.

#### Comment 19 by `SubToy0nikos` at `2026-09-10T17:25:41Z`

> For those who still don’t know, the “No Internet Connection” error is caused by a failure to download the manifest from Steam’s CDN. Until recently, this tool dynamically fetched game manifests from Steam’s official CDN servers. However, Steam changed this system a few days ago. The servers now verify account ownership before providing the manifests, meaning that only accounts that legitimately own the game can download them.

but will there be something that does it automatically in the near future? cause that had happened again like a few months ago and it got fixed will we get a new update on opensteamtools or steamtools that fixes this issue or are we forced to download the manifests and stuff manually?

#### Comment 20 by `juliocoliveira` at `2026-09-10T17:28:25Z`

> For those who still don’t know, the “No Internet Connection” error is caused by a failure to download the manifest from Steam’s CDN. Until recently, this tool dynamically fetched game manifests from Steam’s official CDN servers. However, Steam changed this system a few days ago. The servers now verify account ownership before providing the manifests, meaning that only accounts that legitimately own the game can download them.

If you still have an updated manifest is possible to download the game even if you don't own it. I just tested it.
But stuff like updates that require updated manifest does not work.

#### Comment 21 by `DaKaRTheWind` at `2026-09-11T01:49:16Z`

Yo he estado usando esta pagina para buscar los .manifest
https://steamtools.site/
A mi me sirvio para los juegos, el problema es que al reiniciar el pc se borran, y debo descargarlos denuevo, me guardo los .zip para despues volver a añadirlos.
--------------
I've been using this site (https://steamtools.site/) to get the .manifest files. It works fine for games, but the issue is that they get deleted every time I restart my PC, so I have to download them all over again. I end up keeping the .zip files saved just to add them back later.

#### Comment 22 by `JYM34` at `2026-09-11T12:55:45Z`

Hello,
manifest.opensteamtool.com returns Cloudflare 403 from multiple networks

The official manifest service appears to be blocked by Cloudflare.

Command:
curl.exe -I https://manifest.opensteamtool.com

Result:
HTTP/1.1 403 Forbidden
Server: cloudflare
CF-RAY: a396c7405c4b1546-CDG

I reproduced the issue from both my home connection and a 4G/5G mobile connection, so it does not appear to be caused by a single ISP or public IP.

Date/time:
2026-09-11 12:46:58 UTC

Could you please check the Cloudflare WAF/bot-protection/rate-limit rules for the manifest endpoint?

#### Comment 23 by `GEEKMOD` at `2026-09-11T20:08:26Z`

> ## Yo he estado usando esta pagina para buscar los .manifest
> https://steamtools.site/
> A mi me sirvio para los juegos, el problema es que al reiniciar el pc se borran, y debo descargarlos denuevo, me guardo los .zip para despues volver a añadirlos.
> I've been using this site (https://steamtools.site/) to get the .manifest files. It works fine for games, but the issue is that they get deleted every time I restart my PC, so I have to download them all over again. I end up keeping the .zip files saved just to add them back later.

Can you drop here how to do the manifest thing? I'm kinda new to all of this, though I have experience in moderation since I studied Software development. Thank you very much

#### Comment 24 by `DaKaRTheWind` at `2026-09-12T02:58:48Z`

> > ## Yo he estado usando esta pagina para buscar los .manifest
> > https://steamtools.site/
> > A mi me sirvio para los juegos, el problema es que al reiniciar el pc se borran, y debo descargarlos denuevo, me guardo los .zip para despues volver a añadirlos.
> > I've been using this site (https://steamtools.site/) to get the .manifest files. It works fine for games, but the issue is that they get deleted every time I restart my PC, so I have to download them all over again. I end up keeping the .zip files saved just to add them back later.
> 
> Can you drop here how to do the manifest thing? I'm kinda new to all of this, though I have experience in moderation since I studied Software development. Thank you very much

Yeah, look, what you have to do is go to the site, type in the game you want, and then the name of the game will show up. You click on it so the game's Steam ID is entered, then below that you click "request link," and "click here to download" will appear. You click on that, get past the ads, and then you'll reach a blank page with a blue button at the top left that says "download." That's where you'll download a .zip file containing the game's manifests, which you have to drag into the depotcache folder.

The depotcache folder is located where Steam is installed. You can right-click Steam, click "Open file location," and you'll see a bunch of folders like steamapps and steamcommon, and depotcache will be right there. That's where you drag the .manifest files.

The only thing is, I don't know why the manifests get deleted when you restart the computer. What I'm not sure about is if I've already downloaded the game and play it normally, whether I can keep running it once the manifests are deleted. As far as I know, it hasn't given me any trouble.

#### Comment 25 by `bilibili8888` at `2026-09-12T05:46:35Z`

HubcapsManifest listings are updated today to support Creative Workshops. There's no need to place manifests in the Depot; you just need to register with DC and install it using the member API (completely free).

DC: Hubcap's Manifest

程序: HubcapDB - Hubcap Manifest Manager

清单下载:https://hubcapmanifest.com/

After joining the group, a bot will send you a message. Click Click me in the message to verify! Go to the verification page. After full verification, you can use all the group features

After downloading and installing the program, when entering the API key, click 'Get an API Key' at the bottom

A browser page will pop up, connect to the DC account that has already joined the group, select Generate API Key, click the copy icon, and paste it into the installer to install

The list file should be moved to steam/config/hubcap-lua

You need to manually delete the OST DLL

#### Comment 26 by `Berkecann` at `2026-09-13T10:00:11Z`

This is not an actual internet connectivity issue. Steam's September 9 update broke anonymous manifest request-code retrieval, and Steam reports the resulting failure as "No Internet Connection."

I found a workaround for the request-code change and made it available through https://manifest.manifestdex.com. PR #200 adds the service to OpenSteamTool as an optional provider:

```toml
[manifest]
url = "manifestdex"
 ```

Tested with Steam build 1788652215 the manifest code was resolved successfully and the download started normally.

#### Comment 27 by `bilibili8888` at `2026-09-13T11:55:26Z`

> 这并不是真正的网络连接问题。Steam 9 月 9 日的更新导致匿名清单请求码检索失效，和 Steam 报告此故障为“无互联网连接”。
> 
> 我找到了一个解决请求代码更改的方法，并通过 https://manifest.manifestdex.com 提供了。PR [#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200) 将该服务作为可选提供者添加到 OpenSteamTool：
> 
> [manifest]
> url = "manifestdex"
> 用Steam版本测试1788652215 manifest代码成功解决，下载也正常开始。

Will the game update automatically in the future? Just like before?

#### Comment 28 by `Berkecann` at `2026-09-13T11:57:44Z`

> > 这并不是真正的网络连接问题。Steam 9 月 9 日的更新导致匿名清单请求码检索失效，和 Steam 报告此故障为“无互联网连接”。
> > 我找到了一个解决请求代码更改的方法，并通过 https://manifest.manifestdex.com 提供了。PR [#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200) 将该服务作为可选提供者添加到 OpenSteamTool：
> > [manifest]
> > url = "manifestdex"
> > 用Steam版本测试1788652215 manifest代码成功解决，下载也正常开始。
> 
> Will the game update automatically in the future? Just like before?

Of Course

#### Comment 29 by `TotalRealityCheck` at `2026-09-13T12:27:06Z`

Downloads will be getting auth next. You guys are so smart. We learn from mistake. Yay...


#### Comment 30 by `gru2007` at `2026-09-13T14:52:20Z`

> This is not an actual internet connectivity issue. Steam's September 9 update broke anonymous manifest request-code retrieval, and Steam reports the resulting failure as "No Internet Connection."
> 
> I found a workaround for the request-code change and made it available through https://manifest.manifestdex.com. PR [#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200) adds the service to OpenSteamTool as an optional provider:
> 
> [manifest]
> url = "manifestdex"
> Tested with Steam build 1788652215 the manifest code was resolved successfully and the download started normally.

Great solution. Worked for me on SteamFlipper on Linux.

#### Comment 31 by `DaKaRTheWind` at `2026-09-18T06:28:19Z`

Hey guys, so I actually managed to get it working. Well, not totally "fix" it myself, but by going through everything you guys said in the thread (huge thanks to each and every one of you for that) I was able to sort this out.

I put everything together in a .zip with an `install.bat` file. All you have to do is double-click it (it says "instalar" in Spanish, but yeah, pretty much just that). Once you double-click the .bat, it’ll overwrite the files with the new ones, and the download should work fine with the whole "[url]manifestdex" change and everything.

[Steam_Fix_Manifests.zip](https://github.com/user-attachments/files/32368509/Steam_Fix_Manifests.zip)

#### Comment 32 by `ImmobilePlushie` at `2026-09-19T18:56:20Z`

What I'm getting from this is that steam changed their update format and busted how you update games on OST.

Sooo, is/are the developer(s) planning to update OST and make it work in 1.4.9?

---

## Issue #197: [Bug] Failed to get manifest request code, 'Access Denied' —— 4 个不同 manifest GID 均失败（Steam build 1788652215 / OST 1.4.8）

- **State:** `open`
- **Labels:** (none)
- **Author:** `chensichen417`
- **Created:** `2026-09-11T05:29:16Z` | **Updated:** `2026-09-18T17:31:21Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/197

### Body


## 环境

- Windows 10.0.26200 (x64)
- Steam 客户端 build `1788652215`
- OpenSteamTool **1.4.8**（Release 与 Debug 构建均复现）
- `D:\steam\opensteamtool.toml`：`[manifest] url = "wudrm"`，`[log] level = "debug"`
- 模式文件获取：GitHub raw 不可达（`ok=false HTTP=0`），**jsDelivr 回退成功**并缓存，正常加载

## 现象

安装未拥有游戏进入下载阶段后固定失败：

```
CDepotDownloadMgr::BYldRequestDepotManifest(App: 108600, Depot: 108604, Manifest: <GID>, branch: ): Failed to get manifest request code, 'Access Denied'
AppID 108600 update canceled : Failed downloading 1 manifests (No connection)
```

## 已排除的可能性（均附证据）

**1) 不是某个 manifest 的问题** —— 换了 4 个不同来源的 GID，失败信息一字不差：

| Manifest GID | 来源 | 结果 |
|---|---|---|
| `1857139135403679046` | 社区配置 | `Access Denied` |
| `4216043979586241678` | Steam 自认（即完全不 pin） | `Access Denied` |
| `7649580527091758034` | 社区配置另一版本 | `Access Denied` |
| `6286577881064486829` | **ManifestHub2 `108600` 分支**（含官方 `.lua` + `.manifest`） | `Access Denied` |

**2) 本地 `.manifest` 缓存不能绕过这一步** —— 已把 `108602_*.manifest` / `108603_*.manifest` / `108604_6286577881064486829.manifest` 放入 `D:\steam\config\lua\`，仍报同样的错。

**3) 不是客户端链路问题** —— Debug 构建全量日志显示全部正常、且**零 error**：

```
[Config.cpp:154]        Config loaded: manifest.url=wudrm log.level=debug
[PatternLoader.cpp:190] loaded 25 patterns for steamclient (remote) / 10 for steamui
[IPCLoader.cpp:192]     loaded 6 methods across 2 interfaces
[Hooks_IPC.cpp:145]     Hooks_IPC: 6 handlers registered
                        （含 IClientUser::GetAppOwnershipTicketExtendedData / RequestEncryptedAppTicket）
[Hooks_Package.cpp:61]  InitFakeLicense(PackageId=0): adding 25 apps, oldSize=196
[Hooks_Manifest.cpp:57] BuildDepotDependency: patching depot 108604 gid=4216043979586241678-><pinned>   ← 改写生效
[dllmain.cpp:84]        OpenSteamTool init complete
```

`D:\steam\opensteamtool\` 下 16 个日志文件（main/ipc/netpacket/manifest/misc/package/platform…）**无一条 error**。
`misc.log` 只有若干 `GetAppIDForCurrentPipeWrap called before capture — returning 0`（启动早期，之后已 capture）。

**4) 不是单一游戏** —— 另一个游戏（appid `2001120`，配置由 FluentInstall 生成，其 unlocker 同样是 opensteamtools）同样 `(No connection)` 后安装取消。

**5) 不是网络** —— 模式文件经 jsDelivr 拉取成功；`http://gmrc.wudrm.com/manifest/<gid>` 返回 HTTP 200 且能拿到请求码。

## 一个可能关键的点：注入**发生过**，但被 Valve 拒绝

用**原始社区配置**（`setManifestid` 全部 pin 住）时，CDN **确实收到过请求**，且 URL 里的请求码与当时 `wudrm` 的返回值**逐位一致**：

```
wudrm 当时返回 : 16440229464176400119
Steam 实际发出 : /depot/108604/manifest/1857139135403679046/5/16440229464176400119
```

但 CDN 返回 **401**（同一时刻 `st.dl.eccdnx.com`、`dl.steam.clngaa.com`、`xz.pphimalayanrt.com` 三个 CDN 全部 401）。
而**去掉 pin 之后**，连 CDN 请求都发不出去，直接在 `access denied` 处取消。

也就是说：
- 请求码**确实被从 wudrm 取得并注入**（值正确）；
- Valve 侧**拒绝**了它；
- 而某些配置组合下，注入环节**根本不触发**。

## 想请教作者

1. 这个 `'Access Denied'` 是 **Valve 对请求码的应答**（即码本身不被接受），还是**本地 hook 未生效**、Valve 原始应答透传的结果？如何区分？
2. 对当前 Steam build `1788652215`，`GetManifestRequestCode` 的拦截是否仍受支持？（模式文件按 SHA256 从 `steam-monitor` 拉取，`steamclient64.dll`/`steamui.dll` 均命中并加载。）
3. 是否有推荐的其它 manifest 源，或需要额外配置（如 `setAppTicket`）？目标游戏 Project Zomboid（108600）走的是 SteamStub 路径，按 README 应无需 AppTicket。

## 附

Debug 构建的全量日志（16 个文件）可随时提供，需要的话我贴上来或打包。


### Comments (11)

#### Comment 1 by `Keleven-11` at `2026-09-11T06:14:40Z`

As you said, Steam was updated previously, but Valve rejected it on their end.

#### Comment 2 by `mmxlyo` at `2026-09-11T07:06:42Z`

lua里把manifest指定版本，然后放入对应版本的manifest

#### Comment 3 by `Berkecann` at `2026-09-13T09:55:42Z`

I ran into the same issue after the September 9 Steam update. Anonymous manifest request codes stopped working, which resulted in `Access Denied` and `No connection` errors.

I maintain ManifestDeX, so I implemented a compatible request-code endpoint and added it to OpenSteamTool as an optional provider in #200.

I tested the complete flow with Steam build 1788652215: the endpoint returned a valid code, OpenSteamTool injected it, and the download started successfully.

To use it after applying the PR:

```toml
[manifest]
url = "manifestdex"
 ```

 The endpoint is available at https://manifest.manifestdex.com.

#### Comment 4 by `Keleven-11` at `2026-09-13T10:08:43Z`

> 在9月9日的Steam更新后，我遇到了同样的问题。匿名清单请求码停止工作，导致了`Access Denied`和`No connection`错误。
> 
> 我维护ManifestDeX，因此我实现了一个兼容的请求码端点，并在[#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200)中将其作为可选提供者添加到OpenSteamTool。
> 
> 我使用Steam构建版本1788652215测试了完整的流程：端点返回了有效的代码，OpenSteamTool注入了该代码，下载成功启动。
> 
> 应用此PR后使用：
> 
> [manifest]
> url = "manifestdex"
> 该端点可在https://manifest.manifestdex.com处获取。

Very Well. Does this PR of yours not require a manifest file? Will it run as long as there is a Lua file?

#### Comment 5 by `Berkecann` at `2026-09-13T10:10:59Z`

> > 在9月9日的Steam更新后，我遇到了同样的问题。匿名清单请求码停止工作，导致了`Access Denied`和`No connection`错误。
> > 我维护ManifestDeX，因此我实现了一个兼容的请求码端点，并在[#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200)中将其作为可选提供者添加到OpenSteamTool。
> > 我使用Steam构建版本1788652215测试了完整的流程：端点返回了有效的代码，OpenSteamTool注入了该代码，下载成功启动。
> > 应用此PR后使用：
> > [manifest]
> > url = "manifestdex"
> > 该端点可在[https://manifest.manifestdex.com处获取。](https://manifest.manifestdex.com%E5%A4%84%E8%8E%B7%E5%8F%96%E3%80%82)
> 
> Very Well. Does this PR of yours not require a manifest file? Will it run as long as there is a Lua file?

No it doesn't require you to manually put a .manifest file to your depotcache. So, yes it will run as long as there is a Lua file.

#### Comment 6 by `Temlpe` at `2026-09-13T14:55:07Z`

> I ran into the same issue after the September 9 Steam update. Anonymous manifest request codes stopped working, which resulted in and errors.`Access Denied``No connection`
> 
> I maintain ManifestDeX, so I implemented a compatible request-code endpoint and added it to OpenSteamTool as an optional provider in [#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200).
> 
> I tested the complete flow with Steam build 1788652215: the endpoint returned a valid code, OpenSteamTool injected it, and the download started successfully.
> 
> To use it after applying the PR:
> 
> [manifest]
> url = "manifestdex"
> The endpoint is available at https://manifest.manifestdex.com.

Very, very good.

#### Comment 7 by `Keleven-11` at `2026-09-13T15:00:36Z`

> > > 在9月9日的Steam更新后，我遇到了同样的问题。匿名清单请求码停止工作，导致了`Access Denied`和`No connection`错误。
> > > 我维护ManifestDeX，因此我实现了一个兼容的请求码端点，并在[#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200)中将其作为可选提供者添加到OpenSteamTool。
> > > 我使用Steam构建版本1788652215测试了完整的流程：端点返回了有效的代码，OpenSteamTool注入了该代码，下载成功启动。
> > > 应用此PR后使用：
> > > [manifest]
> > > url = "manifestdex"
> > > 该端点可在[https://manifest.manifestdex.com处获取。](https://manifest.manifestdex.com%E5%A4%84%E8%8E%B7%E5%8F%96%E3%80%82)
> > 
> > 
> > Very Well. Does this PR of yours not require a manifest file? Will it run as long as there is a Lua file?
> 
> No it doesn't require you to manually put a .manifest file to your depotcache. So, yes it will run as long as there is a Lua file.

appreciate， I’d like to know how it was done.

#### Comment 8 by `Berkecann` at `2026-09-13T15:34:00Z`

> > > > 在9月9日的Steam更新后，我遇到了同样的问题。匿名清单请求码停止工作，导致了`Access Denied`和`No connection`错误。
> > > > 我维护ManifestDeX，因此我实现了一个兼容的请求码端点，并在[#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200)中将其作为可选提供者添加到OpenSteamTool。
> > > > 我使用Steam构建版本1788652215测试了完整的流程：端点返回了有效的代码，OpenSteamTool注入了该代码，下载成功启动。
> > > > 应用此PR后使用：
> > > > [manifest]
> > > > url = "manifestdex"
> > > > 该端点可在[https://manifest.manifestdex.com处获取。](https://manifest.manifestdex.com%E5%A4%84%E8%8E%B7%E5%8F%96%E3%80%82)
> > > 
> > > 
> > > Very Well. Does this PR of yours not require a manifest file? Will it run as long as there is a Lua file?
> > 
> > 
> > No it doesn't require you to manually put a .manifest file to your depotcache. So, yes it will run as long as there is a Lua file.
> 
> appreciate， I’d like to know how it was done.

You can apply #200  and rebuild OpenSteamTool, then set this in `opensteamtool.toml` in your Steam folder:

```toml
[manifest]
url = "manifestdex"
```

Restart Steam afterward. It fetches a request code from ManifestDeX so Steam can download the manifest automatically.

Or you can use ManifestDeXCore directly: [setup guide](https://manifestdex.com/docs).

#### Comment 9 by `Keleven-11` at `2026-09-13T15:40:47Z`

> > > > > 在9月9日的Steam更新后，我遇到了同样的问题。匿名清单请求码停止工作，导致了`Access Denied`和`No connection`错误。
> > > > > 我维护ManifestDeX，因此我实现了一个兼容的请求码端点，并在[#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200)中将其作为可选提供者添加到OpenSteamTool。
> > > > > 我使用Steam构建版本1788652215测试了完整的流程：端点返回了有效的代码，OpenSteamTool注入了该代码，下载成功启动。
> > > > > 应用此PR后使用：
> > > > > [manifest]
> > > > > url = "manifestdex"
> > > > > 该端点可在[https://manifest.manifestdex.com处获取。](https://manifest.manifestdex.com%E5%A4%84%E8%8E%B7%E5%8F%96%E3%80%82)
> > > > 
> > > > 
> > > > 非常好。您的这个PR难道不需要清单文件吗？只要有一个Lua文件就能运行吗？
> > > 
> > > 
> > > 不需要您手动将 .manifest 文件放入 depotcache。因此，只要存在 Lua 文件，它就会运行。
> > 
> > 
> > 感谢，我想知道是如何做到的。
> 
> 您可以应用[#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200)并重新构建OpenSteamTool，然后在Steam文件夹中的`opensteamtool.toml`中设置此内容：
> 
> [manifest]
> url = "manifestdex"
> 之后重新启动Steam。它从ManifestDeX获取请求代码，以便Steam可以自动下载清单。
> 
> 或者您可以直接使用ManifestDeXCore：[设置指南](https://manifestdex.com/docs)。

Yes, I know this. What I want to know is: how is the ManifestDeX request code that you maintain generated, and how did you manage to obtain this request code?

#### Comment 10 by `Berkecann` at `2026-09-13T16:08:47Z`

> > > > > > 在9月9日的Steam更新后，我遇到了同样的问题。匿名清单请求码停止工作，导致了`Access Denied`和`No connection`错误。
> > > > > > 我维护ManifestDeX，因此我实现了一个兼容的请求码端点，并在[#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200)中将其作为可选提供者添加到OpenSteamTool。
> > > > > > 我使用Steam构建版本1788652215测试了完整的流程：端点返回了有效的代码，OpenSteamTool注入了该代码，下载成功启动。
> > > > > > 应用此PR后使用：
> > > > > > [manifest]
> > > > > > url = "manifestdex"
> > > > > > 该端点可在[https://manifest.manifestdex.com处获取。](https://manifest.manifestdex.com%E5%A4%84%E8%8E%B7%E5%8F%96%E3%80%82)
> > > > > 
> > > > > 
> > > > > 非常好。您的这个PR难道不需要清单文件吗？只要有一个Lua文件就能运行吗？
> > > > 
> > > > 
> > > > 不需要您手动将 .manifest 文件放入 depotcache。因此，只要存在 Lua 文件，它就会运行。
> > > 
> > > 
> > > 感谢，我想知道是如何做到的。
> > 
> > 
> > 您可以应用[#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200)并重新构建OpenSteamTool，然后在Steam文件夹中的`opensteamtool.toml`中设置此内容：
> > [manifest]
> > url = "manifestdex"
> > 之后重新启动Steam。它从ManifestDeX获取请求代码，以便Steam可以自动下载清单。
> > 或者您可以直接使用ManifestDeXCore：[设置指南](https://manifestdex.com/docs)。
> 
> Yes, I know this. What I want to know is: how is the ManifestDeX request code that you maintain generated, and how did you manage to obtain this request code?

I’m keeping the details of how ManifestDeX obtains those request codes private for now, and I don’t plan to share the implementation publicly anytime soon. Thanks for understanding.

#### Comment 11 by `Fluxerr` at `2026-09-18T17:31:21Z`

> > > > > > > 在9月9日的Steam更新后，我遇到了同样的问题。匿名清单请求码停止工作，导致了`Access Denied`和`No connection`错误。
> > > > > > > 我维护ManifestDeX，因此我实现了一个兼容的请求码端点，并在[#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200)中将其作为可选提供者添加到OpenSteamTool。
> > > > > > > 我使用Steam构建版本1788652215测试了完整的流程：端点返回了有效的代码，OpenSteamTool注入了该代码，下载成功启动。
> > > > > > > 应用此PR后使用：
> > > > > > > [manifest]
> > > > > > > url = "manifestdex"
> > > > > > > 该端点可在[https://manifest.manifestdex.com处获取。](https://manifest.manifestdex.com%E5%A4%84%E8%8E%B7%E5%8F%96%E3%80%82)
> > > > > > 
> > > > > > 
> > > > > > 非常好。您的这个PR难道不需要清单文件吗？只要有一个Lua文件就能运行吗？
> > > > > 
> > > > > 
> > > > > 不需要您手动将 .manifest 文件放入 depotcache。因此，只要存在 Lua 文件，它就会运行。
> > > > 
> > > > 
> > > > 感谢，我想知道是如何做到的。
> > > 
> > > 
> > > 您可以应用[#200](https://github.com/OpenSteam001/OpenSteamTool/pull/200)并重新构建OpenSteamTool，然后在Steam文件夹中的`opensteamtool.toml`中设置此内容：
> > > [manifest]
> > > url = "manifestdex"
> > > 之后重新启动Steam。它从ManifestDeX获取请求代码，以便Steam可以自动下载清单。
> > > 或者您可以直接使用ManifestDeXCore：[设置指南](https://manifestdex.com/docs)。
> > 
> > 
> > Yes, I know this. What I want to know is: how is the ManifestDeX request code that you maintain generated, and how did you manage to obtain this request code?
> 
> I’m keeping the details of how ManifestDeX obtains those request codes private for now, and I don’t plan to share the implementation publicly anytime soon. Thanks for understanding.

This doesnt seem to be working for me. The exact build of OpenSteamTool im using is: https://github.com/mmxlyo/OpenSteamTool/releases/tag/1.4.8.8

Downloading shows the "No Internet Conection" error
**Steam Version:** 1788652215

From what i remember this was working for me yesterday but seems to be giving errors now.

---

## Issue #198: [BUG] STEAM 10.98.63.35 failing to load steamui.dll

- **State:** `open`
- **Labels:** bug
- **Author:** `ajmi982`
- **Created:** `2026-09-11T13:57:00Z` | **Updated:** `2026-09-13T00:29:49Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/198

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

10.98.63.35

### Windows version

Windows 11 (10.0.26340)

### Describe the bug

Steam is updated to the latest build from steam.com - applied opensteamtools. try to launch steam. Get instant "failed to load steamui.dll" error. Tried clean install, tried system reboot. No idea how to fix.

### Steps to reproduce

1. do a fresh install of steam from steam website
2. apply latest opensteamtool
3. try to launch steam
4. see "fatal error"

### Expected behavior

Steam launches properly.

### Actual behavior

Steam does NOT load. Fatal error pop up "Failed to load steamui.dll"

### Log files

Stem did NOT create a opensteamtool folder. 

[logs.zip](https://github.com/user-attachments/files/32107510/logs.zip)

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `poemplayer` at `2026-09-13T00:29:49Z`

网络问题，或者直接去pattern项目下载和自己解压到steam根目录

---

## Issue #202: [BUG] MacOS game can't download with steam console on windows

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `dragonmoe`
- **Created:** `2026-09-14T00:53:57Z` | **Updated:** `2026-09-18T01:54:11Z` | **Closed:** `2026-09-18T01:54:11Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/202

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1788652215

### Windows version

Windows 11 25H2 (26200.8894)

### Describe the bug

MacOS game can't download with steam console on windows, but Linux work to download, I have MacOS manifest from game I want to download, the console say:
Depot download failed : Failed downloading 1 manifests (No connection)

### Steps to reproduce

1. Put the DLLS.
2. Run Steam.
3. Add games.
4. Download game MacOS from Console.

### Expected behavior

Download the game

### Actual behavior

No Internet Connection

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (0)

_No comments._

---

## Issue #205: [DOCS]  Missing pattern signatures for Build ID 1788652215

- **State:** `open`
- **Labels:** documentation
- **Author:** `hinmori-prog`
- **Created:** `2026-10-10T02:29:14Z` | **Updated:** `2026-11-04T15:45:32Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/205

### Body

### Location

pattern/steamui, pattern/steamclient

### Kind of issue

Other

### Description

### Description
After the recent Steam client update, OpenSteamTool (v1.4.8-fix117) threw "signature file not found" errors for both `steamui.dll` and `steamclient64.dll`, which subsequently caused the Steam client to crash during startup. 

I checked the upstream `pattern` branch but could not find the corresponding `.toml` files for this specific build.

### Diagnostics Info
- **OpenSteamTool Version:** 1.4.8-fix117
- **Steam Build ID:** 1788652215
- **steamclient64.dll SHA:** caba4826aa3501039d095aee1843a6bfb270fb43a3ab4455b2d6733223579fee
- **steamui.dll SHA:** cb387adefbbac64a3c1490d4275d00daf3a1e0219b4580726ef7681db7429278

### Missing Files Needed
1. `<Steam>\opensteamtool\pattern\steamui\cb387adefbbac64a3c1490d4275d00daf3a1e0219b4580726ef7681db7429278.toml`
2. `<Steam>\opensteamtool\pattern\steamclient\caba4826aa3501039d095aee1843a6bfb270fb43a3ab4455b2d6733223579fee.toml`

### Screenshots
*(Please drag and drop your error popup image here)*


### Suggested change

_No response_

### Comments (7)

#### Comment 1 by `ztkedou` at `2026-10-14T01:55:36Z`

我也遇到了这个问题，ai回复是“今天 8:54 Steam 自动更新后的新版本还没进上游签名库。”尝试用ai修了一下，没弄好。只能退回旧版本steam暂时先用了。

#### Comment 2 by `Mr-Fengyi` at `2026-10-14T03:20:49Z`

> 2\. 我也遇到了这个问题，ai回复是“今天8:54 Steam自动更新后的新版本还没进上游签名库。”尝试用ai修改了一下，没弄好。只能恢复旧版本steam暂时先用了。
请问如何恢复旧版本steam


#### Comment 3 by `HNuncle` at `2026-10-14T05:23:09Z`

我在今天打开电脑后，弹出的警告窗里看到了几乎同同样的提示。
**期待修复！**

#### Comment 4 by `aryakavin25-byte` at `2026-10-14T09:58:33Z`

same issue i used this instead 
https://github.com/madoiscool/BetterSteamTools 
create a folder named stplug-in inside steam/config folder and copy and paste ur lua into there and it should work 

#### Comment 5 by `GEEKMOD` at `2026-10-14T12:00:04Z`

> 5\. same issue i used this instead
>     https://github.com/madoiscool/BetterSteamTools
>     create a folder named stplug-in inside steam/config folder and copy and paste ur lua into there and it should work

it says "copy generated" but when i run build.bat it doesn't show any of the files need to be copied. Can you help?

#### Comment 6 by `aryakavin25-byte` at `2026-10-14T17:08:02Z`

> 6\. > 5. same issue i used this instead
>     > https://github.com/madoiscool/BetterSteamTools
>     > create a folder named stplug-in inside steam/config folder and copy and paste ur lua into there and it should work
>     
>     
>     it says "copy generated" but when i run build.bat it doesn't show any of the files need to be copied. Can you help?

https://github.com/madoiscool/BetterSteamTools/releases/download/v1.0.4/OpenSteamTool-v1.0.4-Release.zip

Extract it and copy the 3 dlls to steam directory 
dwmapi.dll, xinput1_4.dll and OpenSteamTool.dll

#### Comment 7 by `ailaoyuan` at `2026-11-04T15:45:32Z`

> 5\. same issue i used this instead
>     https://github.com/madoiscool/BetterSteamTools
>     create a folder named stplug-in inside steam/config folder and copy and paste ur lua into there and it should work

把这个库里的新文件替换后，按此方法可以正常使用了


---

## Issue #208: [BUG] Pattern files adapted for the new Steam update (2026-10-14)

- **State:** `open`
- **Labels:** bug
- **Author:** `Jia264519395`
- **Created:** `2026-10-14T11:17:57Z` | **Updated:** `2026-10-29T20:50:25Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/208

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

October 13th

### Windows version

_No response_

### Describe the bug

## Pattern files adapted for the new Steam update

After Steam's update early today, OpenSteamTool started showing "Missing Signatures" / "IPC spec missing" errors. I manually reverse-engineered and adapted the pattern files for the new DLLs. Sharing here for everyone to use.

### Steam Diagnostics

- **OpenSteamTool version**: 1.4.8
- **Build ID**: 1791918634
- **steamclient64.dll SHA256**: `e9045710ec7ee47d7b7488d1c5dda2d933dec7e251e965967a5c48f4df68eb4e`
- **steamui.dll SHA256**: `1b9457943205dc3af0bd53463ba331cbd2a381388699705c02271aac7a2b1252`

### Adaptation Result

- ✅ steamclient: 25/25 functions fully matched
- ✅ steamui: 9/9 functions fully matched
- ✅ Steam runs stably, no crashes
- ✅ Fake app ownership / family share bypass working normally

### steamclient pattern file

Filename: `e9045710ec7ee47d7b7488d1c5dda2d933dec7e251e965967a5c48f4df68eb4e.toml`

```toml
[0x06631030]
name = "OptedInMask"
rva = "0x6047F0"
sig = "89 54 24 10 55 53 56 57 41 55 41 56 48 8D AC 24 38 FF FF FF"

[0x0F926D0A]
name = "PchMsgNameFromEMsg"
rva = "0xD253E0"
sig = "48 89 5C 24 08 57 48 83 EC 20 8B D9 E8 ?? ?? ?? ??"

[0x103B52AA]
name = "ProcessPendingLicenseUpdates"
rva = "0x9D52E0"
sig = "41 56 41 57 48 83 EC 38 83 B9 C8 24 00 00 00 B8"

[0x836FF9F0]
name = "RecvPkt"
rva = "0x5BC610"
sig = "40 53 55 41 55 41 57 48 81 EC 08 01 00 00 48 8B"

[0x68211B4D]
name = "SendCallbackToPipe"
rva = "0x993EB0"
sig = "48 89 5C 24 08 57 48 83 EC 30 41 8B D9 41 8B F8"

[0x7D1EC415]
name = "SpawnProcess"
rva = "0x9F8B80"
sig = "48 89 5C 24 18 4C 89 4C 24 20 48 89 54 24 10 55"
```

### steamui pattern file

Filename: `1b9457943205dc3af0bd53463ba331cbd2a381388699705c02271aac7a2b1252.toml`

```toml
[0xD05E26A2]
name = "AddProtobufAsBinary"
rva = "0xA14DF0"
sig = "40 53 55 56 57 48 83 EC 28 48 8B 05 ?? ?? ?? ?? 48 8B F2"

[0xE22F74B4]
name = "BuildCompleteAppOverviewChange"
rva = "0x611BD0"
sig = "4C 89 44 24 18 48 89 54 24 10 48 89 4C 24 08 55 53 56 57 41 54 41 55 41 56 41 57 48 8D 6C 24 E1"

[0x221F0661]
name = "CSteamUIAppControllerRunFrame"
rva = "0x6288B0"
sig = "48 89 5C 24 10 48 89 6C 24 18 56 57 41 54 41 56 41 57 48 83 EC 40 0F 29 74 24 30"

[0xB030A061]
name = "FillInAppOverview"
rva = "0x6188C0"
sig = "48 89 54 24 10 48 89 4C 24 08 55 53 56 57 41 54 41 55 41 56 41 57 48 8D 6C 24 E1 48 81 EC B8 00 00 00"

[0x3FC68546]
name = "GetAppByID"
rva = "0x61B110"
sig = "89 54 24 10 53 48 83 EC 40 48 8B 05 ?? ?? ?? ??"

[0xBDE16BD6]
name = "LoadModuleWithPath"
rva = "0x8B3230"
sig = "48 89 5C 24 18 55 56 41 57 48 83 EC 40"

[0xC7D5CACF]
name = "MarkAppChange"
rva = "0x6A9A80"
sig = "48 83 EC 78 48 8B 05 ?? ?? ?? ?? 48 89 74 24 70"

[0x153479F0]
name = "RepeatedFieldUint32_Add"
rva = "0x705390"
sig = "48 89 74 24 10 48 89 7C 24 18 41 56 48 83 EC 20 8B 31 48 8B F9 8B 49 04"

[0xD055D6C0]
name = "ShouldShowAppInLibrary"
rva = "0x5E7350"
sig = "40 53 48 83 EC 20 48 8B 01 48 8B D9 FF 10 3D D6 0C 09 00"
```

### Adaptation Method

I used **anchor point interpolation** for manual reverse engineering:

1. Extract all function signatures and RVAs from the old pattern file
2. Search for exact byte matches in the new DLL's `.text` section — most functions matched automatically
3. For unmatched functions, build a mapping table of known exact-match functions (old RVA → new RVA)
4. Calculate offset differences by region, use linear interpolation to estimate unknown function positions
5. Search for function prologue patterns (e.g. `48 8B C4`, `40 53`) near estimated positions to confirm function starts
6. Test each one to ensure Steam doesn't crash

### Notes

- These pattern files were **generated with AI-assisted reverse engineering** (using AI tools)
- Tested locally — Steam runs stably
- Please report any issues


### Steps to reproduce

1

### Expected behavior

1

### Actual behavior

1

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (14)

#### Comment 1 by `ts486` at `2026-10-14T11:38:13Z`

didnt work same errors


#### Comment 2 by `jelinet` at `2026-10-14T11:54:50Z`

我拉到了最新的文件，但是steamUI闪退了。

#### Comment 3 by `Jia264519395` at `2026-10-14T15:16:21Z`

> 3\. 我拉到了最新的文件，但是steamUI闪退了。

i see

#### Comment 4 by `Jia264519395` at `2026-10-14T15:52:05Z`

> 3\. 我拉到了最新的文件，但是steamUI闪退了。

等官方吧

#### Comment 5 by `as65159211` at `2026-10-14T21:07:06Z`

we need an update!


<img width="1250" height="524" alt="Image" src="https://github.com/user-attachments/assets/f5f16bea-2fe2-4f25-a1f3-bbe81473ad10" />

#### Comment 6 by `alfaifyyousef-bit` at `2026-10-15T05:05:25Z`

I'm still getting the same error after restarting Steam.

**Error:** `signature file not found for steamui.dll`

**OpenSteamTool version:** 1.4.8  
**Build ID:** 1791918634  
**steamui.dll SHA256:** `1b9457943205dc3af0bd53463ba331cbd2a381388699705c02271aac7a2b1252`  
**steamclient64.dll SHA256:** `e9045710ec7e47d7b7488d1c5dda2d933dec7e251e965967a5c48f4df68eb4e`

Could you please provide an official compatible pattern update? I'm trying to get Family Sharing working again. Thank you.

#### Comment 7 by `matheeshapathirana` at `2026-10-15T05:22:31Z`

## Pattern + IPC files for Steam build 1791918634 (verified on one machine)

Hashes these are for:
- steamclient64.dll `e9045710ec7ee47d7b7488d1c5dda2d933dec7e251e965967a5c48f4df68eb4e`
- steamui.dll `1b9457943205dc3af0bd53463ba331cbd2a381388699705c02271aac7a2b1252`

What I tested (one machine, Windows 11):
- The 24-entry steamclient file + steamui file + IPC file below, on the unmodified 1.4.8 DLL: Steam starts, with a "Missing Signatures" popup listing only `RecvPkt` (see the last section).
- The same files **plus the `RecvPkt` line**, on a DLL built from `main` + the fix in #212: Steam starts cleanly, a manifest can be added, and downloads work.

Please treat this as a data point for the maintainers / the steam-monitor bot, not as an official release. I have not tested cloud saves or rich presence.

### How these were made (so they can be checked)
- **steamclient / steamui:** I scanned the previous build's known-good signatures (`caba4826...` / `cb387ade...`) in the new DLLs and kept only signatures that match **exactly once**. That gave 19/25 and 8/10 functions. The rest I resolved separately:
  - `ProcessPendingLicenseUpdates`, `SpawnProcess`: a fuzzy scan gave a single best candidate each (1 byte differing in the old signature), and both agree with the values in the issue description.
  - `RecvPkt`, `BuildDepotDependency`: the strings `CCMInterface::RecvPkt` / `CUserAppManager::BuildDepotDependency` are referenced from inside those functions (found via xrefs + `.pdata`).
  - `GetAppIDForCurrentPipe`: the old function sat 0x5110 bytes before `SendCallbackToPipe`; the new candidate is exactly 0x5110 before it too (field offset changed 0xD30 -> 0x10D0).
  - `CUtlMemoryGrow`, `RepeatedFieldUint32_Add`: several byte-identical copies exist; I took the one nearest the old position. They are only called, not hooked, so any identical copy behaves the same.
  - `GetTopManager` is not referenced by the current source, so it is omitted.
- **ipc:** `funcHash` / `fencepost` / `argc` / `method_index` are identical in the five historical builds I compared, and all 12 hash constants appear in the new `steamclient64.dll`. I located both vtables and wrappers; every method agrees on one vtable base per interface.
- Each entry's `rva` points at bytes that match its own `sig`, and each `sig` is unique in the DLL (except the two "identical copies" above).

### Files
Drop them in `<Steam>\opensteamtool\...\<sha256>.toml` (the 404 falls back to the local cache).

**`pattern/steamclient/e9045710ec7ee47d7b7488d1c5dda2d933dec7e251e965967a5c48f4df68eb4e.toml`** (24 entries, **without `RecvPkt`**)
```toml
[0x82428E37]
name = "BBuildAndAsyncSendFrame"
rva = "0xD44D10"
sig = "48 8B C4 55 48 8D 68 A1 48 81 EC C0 00 00 00 48 89 70 18"

[0xDB78B4AE]
name = "BuildSpawnEnvBlock"
rva = "0x9F7390"
sig = "4C 89 4C 24 20 4C 89 44 24 18 48 89 54 24 10 48 89 4C 24 08 55 53 56 57 41 54 41 55 41 56 41 57 48 8D AC 24 B8 FE FF FF"

[0x64BF7C45]
name = "CUtlBufferEnsureCapacity"
rva = "0xCF4500"
sig = "48 89 5C 24 08 57 48 83 EC 30 48 8B D9 8D 7A 01"

[0x4B1B1D77]
name = "CheckAppOwnership"
rva = "0x9DE520"
sig = "48 8B C4 89 50 10 48 89 48 08 55 53"

[0x04691B23]
name = "CloseAppCloud"
rva = "0xA414F0"
sig = "48 89 5C 24 10 57 48 83 EC 30 8B FA 48 8B D9 85 D2"

[0x6179E8F9]
name = "ConfigStoreGetBinary"
rva = "0x5D9520"
sig = "40 53 55 56 57 48 83 EC 38 48 63 FA 49 8B E9"

[0xAC76B47D]
name = "GetAppDataFromAppInfo"
rva = "0x4C8E40"
sig = "40 53 55 56 57 41 56 41 57 48 81 EC 78 01 00 00"

[0xCC79542C]
name = "GetOrAddAppData"
rva = "0x4CA180"
sig = "48 83 EC 58 48 8B 05 ?? ?? ?? ?? 48 89 5C 24 68 48 89 6C 24 70"

[0x3B3A0F9D]
name = "GetPackageInfo"
rva = "0x4CA420"
sig = "48 89 5C 24 18 89 54 24 10 55 56 57 48 83 EC 20 44 8B 49 20"

[0x02DF23BC]
name = "GetPipeClient"
rva = "0x8A0FE0"
sig = "85 D2 74 ?? 44 0F B7 CA 44 3B 49 60"

[0xC3E20E29]
name = "IPCProcessMessage"
rva = "0x8A05F0"
sig = "48 89 5C 24 18 48 89 6C 24 20 57 41 54 41 55 41 56 41 57 48 83 EC 30"

[0xED5ED0C8]
name = "KeyValues_FindOrCreateKey"
rva = "0xD27910"
sig = "48 8B C4 4C 89 48 20 57 48 81 EC 60 04 00 00"

[0x2434A8BA]
name = "KeyValues_ReadAsBinary"
rva = "0xD2A600"
sig = "48 8B C4 44 88 48 20 55 48 8D 68 A9"

[0xB13C0C3F]
name = "LoadDepotDecryptionKey"
rva = "0x5D9520"
sig = "40 53 55 56 57 48 83 EC 38 48 63 FA 49 8B E9"

[0x31E49927]
name = "LoadPackage"
rva = "0x4C5660"
sig = "44 89 44 24 18 53 55 56 57 41 55"

[0xC451039D]
name = "MarkLicenseAsChanged"
rva = "0x9EB070"
sig = "48 89 5C 24 20 89 54 24 10 55 56 57 48 83 EC 20"

[0x06631030]
name = "OptedInMask"
rva = "0x6047F0"
sig = "89 54 24 10 55 53 56 57 41 55 41 56 48 8D AC 24 38 FF FF FF"

[0x0F926D0A]
name = "PchMsgNameFromEMsg"
rva = "0xD253E0"
sig = "48 89 5C 24 08 57 48 83 EC 20 8B D9 E8 ?? ?? ?? ??"

[0x68211B4D]
name = "SendCallbackToPipe"
rva = "0x993EB0"
sig = "48 89 5C 24 08 57 48 83 EC 30 41 8B D9 41 8B F8"

[0x103B52AA]
name = "ProcessPendingLicenseUpdates"
rva = "0x9D52E0"
sig = "41 56 41 57 48 83 EC 38 83 B9 C8 24"

[0x7D1EC415]
name = "SpawnProcess"
rva = "0x9F8B80"
sig = "48 89 5C 24 18 4C 89 4C 24 20 48 89 54 24 10 55 56 57 41 54 41 55 41 56 41 57 48 8D"

[0xC37F2D8E]
name = "BuildDepotDependency"
rva = "0x4D75C0"
sig = "48 8B C4 4C 89 48 20 89 50 10 48 89 48 08 55 48 8D A8"

[0x2D945919]
name = "CUtlMemoryGrow"
rva = "0xE93A0"
sig = "48 89 5C 24 10 57 48 83 EC 30 8B FA 48 8B D9 8B 51 08 8B 49 10 8D 04 39 3B C2 0F 8E EE 00 00 00 2B CA 48 89 74 24 40 8D 34 39 85 F6 7F 28 4C 8D 05 03"

[0xA185DB47]
name = "GetAppIDForCurrentPipe"
rva = "0x98EDA0"
sig = "8B 81 D0 10 00 00 83 F8 FF 74 49 44 8B 89 D8 00"
```

**`pattern/steamui/1b9457943205dc3af0bd53463ba331cbd2a381388699705c02271aac7a2b1252.toml`**
```toml
[0xD05E26A2]
name = "AddProtobufAsBinary"
rva = "0xA14DF0"
sig = "40 53 55 56 57 48 83 EC 28 48 8B 05 ?? ?? ?? ?? 48 8B F2"

[0xE22F74B4]
name = "BuildCompleteAppOverviewChange"
rva = "0x611BD0"
sig = "4C 89 44 24 18 48 89 54 24 10 48 89 4C 24 08 55 53 56 57 41 54 41 55 41 56 41 57 48 8D 6C 24 E1"

[0x221F0661]
name = "CSteamUIAppControllerRunFrame"
rva = "0x6288B0"
sig = "48 89 5C 24 10 48 89 6C 24 18 56 57 41 54 41 56 41 57 48 83 EC 40 0F 29 74 24 30"

[0xB030A061]
name = "FillInAppOverview"
rva = "0x6188C0"
sig = "48 89 54 24 10 48 89 4C 24 08 55 53 56 57 41 54 41 55 41 56 41 57 48 8D 6C 24 E1 48 81 EC B8 00 00 00"

[0x3FC68546]
name = "GetAppByID"
rva = "0x61B110"
sig = "89 54 24 10 53 48 83 EC 40 48 8B 05 ?? ?? ?? ??"

[0xBDE16BD6]
name = "LoadModuleWithPath"
rva = "0x8B3230"
sig = "48 89 5C 24 18 55 56 41 57 48 83 EC 40"

[0xC7D5CACF]
name = "MarkAppChange"
rva = "0x6A9A80"
sig = "48 83 EC 78 48 8B 05 ?? ?? ?? ?? 48 89 74 24 70"

[0xD055D6C0]
name = "ShouldShowAppInLibrary"
rva = "0x5E7350"
sig = "40 53 48 83 EC 20 48 8B 01 48 8B D9 FF 10 3D D6 0C 09 00"

[0x153479F0]
name = "RepeatedFieldUint32_Add"
rva = "0x705390"
sig = "48 89 74 24 10 48 89 7C 24 18 41 56 48 83 EC 20 8B 31 48 8B F9 8B 49 04 4C 8D 34 B5"
```

**`ipc/steamclient/e9045710ec7ee47d7b7488d1c5dda2d933dec7e251e965967a5c48f4df68eb4e.toml`**
```toml
[IClientUser]
interface_id = 1
vtable_rva = "0x1329288"

[IClientUser.GetSteamID]
method_index = 10
funcHash = "0xD6FC3200"
wrapper_rva = "0x7A2300"
fencepost = "0xD7058CA5"
argc = 0

[IClientUser.GetAppOwnershipTicketExtendedData]
method_index = 105
funcHash = "0xC7E71245"
wrapper_rva = "0x76AA10"
fencepost = "0xC8449840"
argc = 2

[IClientUser.RequestEncryptedAppTicket]
method_index = 120
funcHash = "0x25D6BB1D"
wrapper_rva = "0x861220"
fencepost = "0x2646B663"
argc = 2

[IClientUser.GetEncryptedAppTicket]
method_index = 121
funcHash = "0xE0468CB4"
wrapper_rva = "0x77D5A0"
fencepost = "0xE0B80200"
argc = 1

[IClientUtils]
interface_id = 4
vtable_rva = "0x132ECC0"

[IClientUtils.GetAppID]
method_index = 19
funcHash = "0x09607EC4"
wrapper_rva = "0x769770"
fencepost = "0x0AFE7552"
argc = 0

[IClientUtils.GetAPICallResult]
method_index = 24
funcHash = "0x2D3D3947"
wrapper_rva = "0x7655B0"
fencepost = "0x2EDF5EE6"
argc = 3
```

### `RecvPkt` -- read this before adding it
The address that works in my testing is `0x5BC990`. The `RecvPkt` value in the issue description (`0x5BC610`) is a different function (different prologue, not in the same vtable slot) -- I did not test it, so I can't say what happens if it is used. **Adding it to the released 1.4.8 DLL crashes Steam on startup**, because this build changed the packet layout; that is fixed in #212. Only add this entry if you are running a DLL that includes #212:
```toml
[0x836FF9F0]
name = "RecvPkt"
rva = "0x5BC990"
sig = "48 8B C4 55 48 8D A8 E8 FB FF FF 48 81 EC 10 05"
```
Without it the other hooks load fine; you will just get a "Missing Signatures" popup listing `RecvPkt`, and the features that depend on it stay off.

*Not generated by the bot -- unsigned data loaded into the Steam process, so please check the entries against your own DLLs rather than trusting them.*

🤖 Generated with [Claude Code](https://claude.com/claude-code)


#### Comment 8 by `Llorx` at `2026-10-15T09:37:16Z`

Compiled, installed and works.

For the remaining people: Just say to your AI agent "read this issue and apply it" and wait a couple minutes.

Thank you :-)

#### Comment 9 by `SilverIyan` at `2026-10-15T15:30:23Z`

[OpenSteamTool-Binaries.zip](https://github.com/user-attachments/files/33501337/OpenSteamTool-Binaries.zip)
I solved the problem! Just extract the files from the archive into the Steam root directory.


#### Comment 10 by `ygazawi13-ai` at `2026-10-15T15:41:17Z`

@SilverIyan works with online? Games in family share

#### Comment 11 by `RLlufee` at `2026-10-16T12:04:41Z`

> 13\. [OpenSteamTool-Binaries.zip](https://github.com/user-attachments/files/33501337/OpenSteamTool-Binaries.zip)
>      我解决了这个问题！只需将压缩包中的文件解压到 Steam 根目录即可。

<img width="254" height="81" alt="Image" src="https://github.com/user-attachments/assets/7c5f1e39-97e0-4748-b92e-87a9f4d766ab" />

IT IS TRUE？

#### Comment 12 by `SilverIyan` at `2026-10-16T18:10:40Z`

> 14\. [@SilverIyan](https://github.com/SilverIyan) works with online? Games in family share可以配合在线游戏进行互动吗？家庭成员可以一起玩游戏。

I don't know bro , you can try it.

#### Comment 13 by `hg94692208` at `2026-10-29T12:45:12Z`

> 13\. [OpenSteamTool-Binaries.zip](https://github.com/user-attachments/files/33501337/OpenSteamTool-Binaries.zip)
>      I solved the problem! Just extract the files from the archive into the Steam root directory.

its true, it solved this problem

#### Comment 14 by `FizarFR` at `2026-10-29T20:50:25Z`

> 13\. [OpenSteamTool-Binaries.zip](https://github.com/user-attachments/files/33501337/OpenSteamTool-Binaries.zip)
>      I solved the problem! Just extract the files from the archive into the Steam root directory.

Thanks bro, it work and solved the problem.
i use on Steam Beta Branch:  Stable Client
Steam Version:  1792618285
Steam Client Build Date:  Thu, Oct 22, 2026 5:11 AM UTC +07:00
Steam Web Build Date:  Tue, Oct 20, 2026 5:05 AM UTC +07:00
Steam API Version:  SteamClient023

why Dev/Contributors don't update to fix issue?
is IMPORTANT for OpenSteamTool to keep up to date for working not like other predecessor before...
but i supports for Dev/Contributors who developed this project. Thankfully for you all.

---

## Issue #209: [BUG] we need an update bc steam update missed up the pattern files or smth like that ;)

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `bn0ky0`
- **Created:** `2026-10-14T13:06:28Z` | **Updated:** `2026-10-18T07:55:20Z` | **Closed:** `2026-10-18T07:55:20Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/209

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1791918634

### Windows version

win 11

### Describe the bug

some already reported it and he made a fix for it but i didnt understand how to apply the fix + this is a img of the errors i get when i open steam and the games ive added to my library with opensteamtools i cant play it now 

<img width="1689" height="645" alt="Image" src="https://github.com/user-attachments/assets/83a6df85-f0a8-495b-92a6-4ee57c861667" />

<img width="568" height="441" alt="Image" src="https://github.com/user-attachments/assets/8063e918-abeb-4639-9825-8eafba3e2c4c" />

and sorry for my bad english


### Steps to reproduce

1 - to be safe wait for offical update from the devs 

### Expected behavior

.

### Actual behavior

.

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (15)

#### Comment 1 by `Mohamedallouha` at `2026-10-14T13:14:41Z`

same here. cant i stop steam auto update ?
1791918634

#### Comment 2 by `happysong526-code` at `2026-10-14T13:52:39Z`

new URL
https://github.com/madoiscool/steam-monitor
https://cdn.jsdelivr.net/gh/madoiscool/steam-monitor@pattern/
https://git.lua.tools/luatools/steam-monitor
IPC+pattern you can find from here


#### Comment 3 by `ts486` at `2026-10-14T14:41:23Z`

@happysong526-code i replaced the ipc and pattern but i left with one error how to solve it completely


#### Comment 4 by `bn0ky0` at `2026-10-14T15:05:10Z`

> 5\. [@happysong526-code](https://github.com/happysong526-code) i replaced the ipc and pattern but i left with one error how to solve it completely

is these files safe 😭

#### Comment 5 by `happysong526-code` at `2026-10-14T15:06:08Z`

this one is new,.. if still popup alarm! just dont care ..  if youu want fix popuup .. use popup_fix_v1 for build

[popup_fix_v1.zip](https://github.com/user-attachments/files/33442493/popup_fix_v1.zip)

[official_sig_e904_1b94.zip](https://github.com/user-attachments/files/33442447/official_sig_e904_1b94.zip)

#### Comment 6 by `happysong526-code` at `2026-10-14T15:10:42Z`

> 6\. d the ipc and patter

YES!! 

#### Comment 7 by `panqianxi520` at `2026-10-14T16:45:25Z`

> 7\. this one is new,.. if still popup alarm! just dont care ..  if youu want fix popuup .. use popup_fix_v1 for build
>     [popup_fix_v1.zip](https://github.com/user-attachments/files/33442493/popup_fix_v1.zip)
>     [official_sig_e904_1b94.zip](https://github.com/user-attachments/files/33442447/official_sig_e904_1b94.zip)

How to use this popup_fix_v1.zip? Where should it be placed?

#### Comment 8 by `happysong526-code` at `2026-10-14T17:51:06Z`

[Source code (zip)](https://github.com/OpenSteam001/OpenSteamTool/archive/refs/tags/1.4.8.zip)  DOWNLOAD SOURCE AND unzip  [popup_fix_v1.zip](https://github.com/user-attachments/files/33442493/popup_fix_v1.zip)  and overwrite the existing files 
THEN buiid.bat!!  

#### Comment 9 by `omarmouallhi-arch` at `2026-10-14T17:58:32Z`

what can i do now please?


#### Comment 10 by `jelinet` at `2026-10-14T18:01:40Z`

@happysong526-code 

`[0x836FF9F0]
name = "RecvPkt"
rva = "0x5BC990"
sig = "48 8B C4 55 48 8D A8 E8 FB FF FF"`

Steam crashes as soon as it loads the home page; there is a problem here.

#### Comment 11 by `Yarientkt` at `2026-10-14T19:55:16Z`

Yo i'm missing the Hooks_Branches that is included by the dllmain.cpp, where can i find it ? And when building with the build.bat i'm not getting the OpenSteamTool.dll and the build is throwing an error, build failed

#### Comment 12 by `CerbieAstarte` at `2026-10-15T01:17:06Z`

@happysong526-code 

> 3\. new URL
>     https://github.com/madoiscool/steam-monitor
>     https://cdn.jsdelivr.net/gh/madoiscool/steam-monitor@pattern/
>     https://git.lua.tools/luatools/steam-monitor
>     IPC+pattern you can find from here

have you looked into your tomls crashing steam on boot?

#### Comment 13 by `ts486` at `2026-10-15T09:34:12Z`

@happysong526-code there is no error now but steam wont start


#### Comment 14 by `SilverIyan` at `2026-10-15T15:29:37Z`

[OpenSteamTool-Binaries.zip](https://github.com/user-attachments/files/33501289/OpenSteamTool-Binaries.zip)
I solved the problem! Just extract the files from the archive into the Steam root directory.


#### Comment 15 by `fg-time` at `2026-10-18T03:25:03Z`

> 22\. 试试这把叉子。希望能解决你所有的问题！
>      https://github.com/Contrary7/SteamDaddy-Dll

good thank you

---

## Issue #210: [BUG] Not working anymore

- **State:** `open`
- **Labels:** bug
- **Author:** `Akamsi46`
- **Created:** `2026-10-14T19:22:42Z` | **Updated:** `2026-10-17T21:01:33Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/210

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1788652215

### Windows version

_No response_

### Describe the bug

Not working

### Steps to reproduce

Simple don't work anymore

### Expected behavior

don't work anymore

### Actual behavior

don't work anymore

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `SilverIyan` at `2026-10-15T15:28:52Z`

[OpenSteamTool-Binaries.zip](https://github.com/user-attachments/files/33501252/OpenSteamTool-Binaries.zip)
I solved the problem! Just extract the files from the archive into the Steam root directory.



---

## Issue #213: [BUG] This morning the Steam client was updated and OpenSteam Tools stopped working, indicating that the files are not compatible with this version of Steam.

- **State:** `open`
- **Labels:** bug
- **Author:** `dagredes001-spec`
- **Created:** `2026-10-15T11:08:24Z` | **Updated:** `2026-10-17T11:10:58Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/213

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1791918634

### Windows version

_No response_

### Describe the bug

Add imagen for more knowledge

<img width="4096" height="1848" alt="Image" src="https://github.com/user-attachments/assets/32d418a5-8fd9-445a-a5dc-258a66b8261e" />

### Steps to reproduce

1 starts Steam
2 appear file not found


### Expected behavior

Open Steam tools doesnt work

### Actual behavior

...

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (16)

#### Comment 1 by `SilverIyan` at `2026-10-15T11:27:29Z`

I also encountered the same problem.

#### Comment 2 by `dagredes001-spec` at `2026-10-15T11:30:49Z`

> 2\. I also encountered the same problem.

Then? Wee need to wait for opensteam tools update

#### Comment 3 by `gcsazruib-cloud` at `2026-10-15T13:08:10Z`

how long do we have to wait for an update

#### Comment 4 by `dagredes001-spec` at `2026-10-15T13:15:16Z`

> 4\. how long do we have to wait for an update

I resolve this situation!! Thanks to all

#### Comment 5 by `SilverIyan` at `2026-10-15T13:17:25Z`

> 5\. > 4. how long do we have to wait for an update
>     
>     
>     I resolve this situation!! Thanks to all

how to solve this problem？

#### Comment 6 by `SilverIyan` at `2026-10-15T15:28:15Z`

[OpenSteamTool-Binaries.zip](https://github.com/user-attachments/files/33501139/OpenSteamTool-Binaries.zip)
I solved the problem! Just extract the files from the archive into the Steam root directory.



#### Comment 7 by `dagredes001-spec` at `2026-10-15T15:39:19Z`

> 7\. [OpenSteamTool-Binaries.zip](https://github.com/user-attachments/files/33501139/OpenSteamTool-Binaries.zip)
>     I solved the problem! Just extract the files from the archive into the Steam root directory.

Exactly! That's the method: extract the files to the Steam directory and run OpenSteam Tools again. I run it inside LuaTools, so I restart it and it works.

#### Comment 8 by `matinshiri` at `2026-10-15T19:20:48Z`


> 8\. > 7. [OpenSteamTool-Binaries.zip](https://github.com/user-attachments/files/33501139/OpenSteamTool-Binaries.zip)
>     > I solved the problem! Just extract the files from the archive into the Steam root directory.
>     
>     
>     Exactly! That's the method: extract the files to the Steam directory and run OpenSteam Tools again. I run it inside LuaTools, so I restart it and it works.

by the steam directory he mean the steam files 
and for you to get there you need to right click the steam shortcut button and click on open file location and than pour in the files in the opensteantools/release in the directory 

#### Comment 9 by `gcsazruib-cloud` at `2026-10-15T19:22:31Z`

> 7\. [OpenSteamTool-Binaries.zip](https://github.com/user-attachments/files/33501139/OpenSteamTool-Binaries.zip)
>     I solved the problem! Just extract the files from the archive into the Steam root directory.

I’ve also resolved it; thanks！

#### Comment 10 by `gcsazruib-cloud` at `2026-10-15T19:24:08Z`

> 8\. > 7. [OpenSteamTool-Binaries.zip](https://github.com/user-attachments/files/33501139/OpenSteamTool-Binaries.zip)
>     > I solved the problem! Just extract the files from the archive into the Steam root directory.
>     
>     
>     Exactly! That's the method: extract the files to the Steam directory and run OpenSteam Tools again. I run it inside LuaTools, so I restart it and it works.

Good news！

#### Comment 11 by `Yametehy` at `2026-10-15T22:45:19Z`

> 7\. [OpenSteamTool-Binaries.zip](https://github.com/user-attachments/files/33501139/OpenSteamTool-Binaries.zip)
>     我解决了这个问题！只需将压缩包中的文件解压到 Steam 根目录即可。

First, thanks for sharing! And where did you find this? It might come in handy if I run into similar issues later on. Also, has the author of OPST stopped providing updates?

#### Comment 12 by `lhqlqy` at `2026-10-16T18:00:13Z`

> 7\. [OpenSteamTool-Binaries.zip](https://github.com/user-attachments/files/33501139/OpenSteamTool-Binaries.zip)
>     我解决了这个问题！只需将压缩包中的文件解压到 Steam 根目录即可。

First, thanks for sharing! And where did you find this?

#### Comment 13 by `SilverIyan` at `2026-10-16T18:06:50Z`

> 12\. > 7. [OpenSteamTool-Binaries.zip](https://github.com/user-attachments/files/33501139/OpenSteamTool-Binaries.zip)7. OpenSteamTool-二进制文件.zip
>      > 我解决了这个问题！只需将压缩包中的文件解压到 Steam 根目录即可。
>      
>      
>      First, thanks for sharing! And where did you find this? It might come in handy if I run into similar issues later on. Also, has the author of OPST stopped providing updates?首先，感谢分享这个内容！你是在哪里找到这个的？如果以后遇到类似的问题，这个信息可能会很有用。另外，OPST 的作者是否已经停止了后续更新了呢？

I don't know whether the author will continue to update it. I forked it from this repository, https://github.com/AllRange1337/OpenSteamTool, and then used CMake to compile the entire source code to produce these artifacts.

#### Comment 14 by `SilverIyan` at `2026-10-16T18:07:26Z`

> 14\. > 7. [OpenSteamTool-Binaries.zip](https://github.com/user-attachments/files/33501139/OpenSteamTool-Binaries.zip)7. OpenSteamTool-二进制文件.zip
>      > 我解决了这个问题！只需将压缩包中的文件解压到 Steam 根目录即可。
>      
>      
>      First, thanks for sharing! And where did you find this?首先，感谢分享这份内容！这是你在哪里找到的？

I forked it from this repository, https://github.com/AllRange1337/OpenSteamTool, and then used CMake to compile the entire source code to produce these artifacts.

#### Comment 15 by `Yametehy` at `2026-10-16T23:50:47Z`

> 15\. > 12. > 7. [OpenSteamTool-Binaries.zip](https://github.com/user-attachments/files/33501139/OpenSteamTool-Binaries.zip) 7. OpenSteamTool-二进制文件.zip 
>      > > 我解决了这个问题！只需将压缩包中的文件解压到Steam根目录即可。
>      > ```
>      >  First, thanks for sharing! And where did you find this? It might come in handy if I run into similar issues later on. Also, has the author of OPST stopped providing updates?首先，感谢分享这个内容！你是在哪里找到这个的？如果以后遇到类似的问题，这个信息可能会很有用。另外，OPST 的作者是否已经停止了后续更新了呢？
>      > ```
>      
>      
>      我不知道作者是否会继续更新。我从这个仓库（[https://github.com/AllRange1337/OpenSteamTool）fork](https://github.com/AllRange1337/OpenSteamTool)了它，然后使用 CMake 编译了整个源代码，生成了这些文件。

thanks, bro.

#### Comment 16 by `cociubamarco3-blip` at `2026-10-17T11:10:58Z`

> 9\. > 8. > 7. [OpenSteamTool-Binaries.zip](https://github.com/user-attachments/files/33501139/OpenSteamTool-Binaries.zip)
>     > > I solved the problem! Just extract the files from the archive into the Steam root directory.
>     > ```
>     > Exactly! That's the method: extract the files to the Steam directory and run OpenSteam Tools again. I run it inside LuaTools, so I restart it and it works.
>     > ```
>     
>     
>     by the steam directory he mean the steam files
>     and for you to get there you need to right click the steam shortcut button and click on open file location and than pour in the files in the opensteantools/release in the directory

There's two steamtools files: OpenSteamTools.dll and opensteamtool.toml in which one should I put the files and does it matter in which app I open the system file, like browser or notepad?


---

## Issue #214: [BUG] Unsupported Steam Version — signature file not found for steamui.dll

- **State:** `open`
- **Labels:** bug
- **Author:** `ZeckJSP`
- **Created:** `2026-10-15T22:19:59Z` | **Updated:** `2026-10-30T15:03:25Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/214

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1791918634

### Windows version

Windows 11 Home 25H2 (Build 26200.9711)

### Describe the bug

OpenSteamTool 1.0.0 displays two warnings when Steam starts:

1. Unsupported Steam Version:
Signature file not found for steamui.dll.

2. IPC spec missing:
IPC spec file not found for steamclient64.dll.

The warnings persist after restarting Steam. The corresponding hooks and IPC interception are disabled.

Steam Build ID: 1791918634

steamclient64.dll SHA:
e9045710ec7ee47d7b7488d1c5dda2d933dec7e251e965967a5c48f4df68eb4e

steamui.dll SHA:
1b9457943205dc3af0bd53463ba331cbd2a381388699705c02271aac7a2b1252

Expected behavior:
Steam starts without missing signature or IPC specification warnings.

### Steps to reproduce

1. Start Steam with OpenSteamTool 1.0.0 installed.
2. The "Unsupported Steam Version" warning appears.
3. The "IPC spec missing" warning also appears.
4. Restart Steam. The same warnings appear again.

### Expected behavior

Steam starts without missing signature or IPC specification warnings.

### Actual behavior

Hooks depending on steamui.dll are disabled. IPC interception is also disabled because the matching specification file cannot be found. The warnings appear every time Steam starts.

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

Windows: Windows 11 Home 25H2 (Build 26200.9711)
OpenSteamTool: 1.0.0
Steam Build ID: 1791918634

steamclient64.dll SHA:
e9045710ec7ee47d7b7488d1c5dda2d933dec7e251e965967a5c48f4df68eb4e

steamui.dll SHA:
1b9457943205dc3af0bd53463ba331cbd2a381388699705c02271aac7a2b1252

<img width="402" height="436" alt="Image" src="https://github.com/user-attachments/assets/70a60dd5-1de4-481e-be9a-8d1de5ded9f5" />

<img width="393" height="464" alt="Image" src="https://github.com/user-attachments/assets/850e221b-b93f-4680-b338-36006aed8df3" />

### Comments (4)

#### Comment 1 by `lpoomoneky-gif` at `2026-10-16T10:49:49Z`

i am having the same problems


#### Comment 2 by `Guiwow-am` at `2026-10-16T14:42:18Z`

> 2\. 我也有同样的问题

这个问题估计只能等开发者更新

#### Comment 3 by `PandaQuQ` at `2026-10-16T20:17:12Z`

https://github.com/PandaQuQ/OpenSteamTool
Try this, I also added the cloud redirect compatible fix

#### Comment 4 by `yuvan-1807` at `2026-10-30T15:03:25Z`

> 4\. https://github.com/PandaQuQ/OpenSteamTool
>     Try this, I also added the cloud redirect compatible fix

how to install this, I am a beginner. I saw the files what to do, where to install it 

---

## Issue #215: [BUG] steam fatal error.  steam ui dll error

- **State:** `open`
- **Labels:** bug
- **Author:** `N1MoB`
- **Created:** `2026-10-16T00:46:57Z` | **Updated:** `2026-10-16T16:45:21Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/215

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1791918634

### Windows version

_No response_

### Describe the bug

If a steam fatal error occurs, just delete the 'package' folder in the root directory of the steam files, and that'll fix the problem.

### Steps to reproduce

If a steam fatal error occurs, just delete the 'package' folder in the root directory of the steam files, and that'll fix the problem.

### Expected behavior

If a steam fatal error occurs, just delete the 'package' folder in the root directory of the steam files, and that'll fix the problem.

### Actual behavior

If a steam fatal error occurs, just delete the 'package' folder in the root directory of the steam files, and that'll fix the problem.

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `N1MoB` at `2026-10-16T00:55:34Z`

I'm using this software called Fluent Steam Lua, and I can normally enter and unlock the game.

---

## Issue #216: [BUG]OpenSteamTool: signature file not found for steamclient64.dll.

- **State:** `open`
- **Labels:** bug
- **Author:** `zanporarys`
- **Created:** `2026-10-16T02:18:59Z` | **Updated:** `2026-10-25T11:29:49Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/216

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1791918634

### Windows version

Windows 11 专业版 26H2 26300.9550

### Describe the bug

<img width="438" height="511" alt="Image" src="https://github.com/user-attachments/assets/470ba969-08f7-4717-9d45-f48f578974a8" />

### Steps to reproduce

1.搜索入库，输入编号选择入库。
2.入库完毕，切换steam查看，无效。
3.重启steam，无效。
4.检查清单源监听是否开启，已开启，无效。
5.尝试多款游戏，均无效。

### Expected behavior

正常游玩

### Actual behavior

正常添加入库，后steam库显示表明未拥有。

### Log files

[fluentinstall.zip](https://github.com/user-attachments/files/33521428/fluentinstall.zip)

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (3)

#### Comment 1 by `DigelHost` at `2026-10-16T03:13:42Z`

你可以尝试使用 https://github.com/OpenSteam001/OpenSteamTool/issues/209 中另一位开发者修改过的[OpenSteamTool](https://github.com/AllRange1337/OpenSteamTool) ，目前在我本机上使用正常，请自行查看是否存在恶意代码

#### Comment 2 by `RedOorange` at `2026-10-22T00:59:55Z`

> 4\. Try this fork. Hopefully, it resolves all your issues!
>     https://github.com/Contrary7/SteamDaddy-Dll

it work, thank you

#### Comment 3 by `kotoricon` at `2026-10-25T11:29:49Z`

> 4\. > 4. Try this fork. Hopefully, it resolves all your issues!
>     > https://github.com/Contrary7/SteamDaddy-Dll
>     
>     
>     it work, thank you

DMCAed? 404 not found

---

## Issue #219: [BUG]

- **State:** `open`
- **Labels:** bug
- **Author:** `gytis054-code`
- **Created:** `2026-10-23T12:37:20Z` | **Updated:** `2026-10-25T13:20:35Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/219

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1792618285

### Windows version

25H2

### Describe the bug

js came out of nowhere all i did was js play cs

### Steps to reproduce

<img width="378" height="386" alt="Image" src="https://github.com/user-attachments/assets/081ea341-0638-4784-bfdc-1a909b16b3ed" />

### Expected behavior

idk

### Actual behavior

idk everyrtinh seems fine

### Log files

[appinfo_log.txt](https://github.com/user-attachments/files/33871858/appinfo_log.txt)

### Lua configuration (if relevant)

```lua
idk
```

### Additional context

<img width="378" height="386" alt="Image" src="https://github.com/user-attachments/assets/490a169b-01f7-4d93-a1dc-30974a16f3ba" /> a

### Comments (1)

#### Comment 1 by `cris74dg` at `2026-10-25T10:07:28Z`

Me too i don't know how to fix this because that .toml file doesn't exist
I have also these 2 other error

<img width="3072" height="4096" alt="Image" src="https://github.com/user-attachments/assets/3e82eda6-88d7-4178-8499-065489f59ac5" />

<img width="3072" height="4096" alt="Image" src="https://github.com/user-attachments/assets/e23bd8c6-bf7c-476a-9aa5-ceac5e807466" />


---

## Issue #220: [BUG]

- **State:** `open`
- **Labels:** bug
- **Author:** `muhittinspr`
- **Created:** `2026-10-23T22:48:31Z` | **Updated:** `2026-10-23T22:48:31Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/220

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1791918634

### Windows version

Windows 10 Pro 19045

### Describe the bug

OpenSteamTool cannot find pattern/IPC files for the current Steam build. 
The following 3 files are missing from the steam-monitor repository and 
have been missing for over a week:

steamui.dll SHA-256:
1b9457943205dc3af0bd53463ba331cbd2a381388699705c02271aac7a2b1252

steamclient64.dll SHA-256:
e9045710ec7ee47d7b7488d1c5dda2d933dec7e251e965967a5c48f4df68eb4e

Missing files:
- pattern/steamui/1b9457943205...1252.toml
- pattern/steamclient/e9045710...eb4e.toml
- ipc/steamclient/e9045710...eb4e.toml

### Steps to reproduce

1. Place DLLs in Steam root directory
2. Launch Steam
3. Observe 3 popup errors: "signature file not found for steamui.dll", 
   "signature file not found for steamclient64.dll", "IPC spec file not found"

### Expected behavior

Steam launches without errors and OpenSteamTool loads correctly.

### Actual behavior

Three error popups appear on every Steam launch. 
Hooks that depend on steamui.dll and steamclient64.dll are disabled.
IPC interception is also disabled.

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

OpenSteamTool version: 1.4.8
Steam has been on this build for over 1 week.
Please add pattern files for this build. Thank you.

### Comments (0)

_No comments._

---

## Issue #222: [BUG] Download flagged by windows defender

- **State:** `open`
- **Labels:** bug
- **Author:** `Sa3doZa`
- **Created:** `2026-10-25T17:21:53Z` | **Updated:** `2026-10-25T17:21:53Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/222

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

Before Installation

### Windows version

_No response_

### Describe the bug

Windows defender shows Trojan:Win32/Suschil!rfn detected the second the release ZIP file is pressed to be downloaded from the repo

### Steps to reproduce

1. open repo
2. click on release ZIP to download


### Expected behavior

No malware/trojans

### Actual behavior

Malware/trojans detected by windows defender and the download is instantly deleted

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (0)

_No comments._

---

## Issue #223: [BUG] OpensteamTool: IPC spec file notfound.

- **State:** `open`
- **Labels:** bug
- **Author:** `7wak`
- **Created:** `2026-10-26T12:06:44Z` | **Updated:** `2026-11-09T17:42:11Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/223

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1792618285

### Windows version

_No response_

### Describe the bug

Hello

When launching Steam with OpenSteamTool v1.4.8, I get the following popup error:

"OpenSteamTool: IPC spec file not found.
IPC interception is disabled for this session; pattern-based hooks are unaffected."

Build ID: 1792618285
steamclient64.dll SHA:
253e0a11a4415b38c78a42f7bdd6ecc426455f06c1ba6453a48090df3142dbbc

steamui.dll SHA:
cd9226db4e6c28942df70c22c0475d91fdd62cba5f100baae2d65af57cabb610

Please add the updated TOML file for this Steam client version. Thank you!


### Steps to reproduce

1. Open Steam with OpenSteamTool version 1.4.8 attached.
2. The IPC spec missing error popup appears immediately.


### Expected behavior

Steam should launch normally with OpenSteamTool without any IPC spec missing errors.


### Actual behavior

An error pop-up appears stating that the IPC spec file is not found for the current steamclient64.dll version.


### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

<!-- Failed to upload "IMG_20261026_125345.jpg" -->![IMG_20261026_125345.jpg](https://github.com/user-attachments/assets/f14eb903-2992-4906-a724-f13b21e66a99)



### Comments (5)

#### Comment 1 by `BIMBERs` at `2026-10-27T10:50:29Z`

i have this to please help


#### Comment 2 by `Contrary-v2` at `2026-11-05T14:16:09Z`

This repository is updated with the latest forks and PRs from the developers and is actively maintained:

https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6

Hopefully, this release fixes all your pattern-related and achievement issues!

#### Comment 3 by `Contrary-v2` at `2026-11-05T14:16:25Z`

This repository is updated with the latest forks and PRs from the developers and is actively maintained:

https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6

Hopefully, this release fixes all your pattern-related and achievement issues!

#### Comment 4 by `eymendada28-rgb` at `2026-11-07T23:32:08Z`

> Bu depo, geliştiricilerden gelen en son çatallanmalar ve çekme istekleriyle güncellenmekte ve aktif olarak bakımı yapılmaktadır:
> 
> https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6
> 
> Umarım bu sürüm, desenlerle ve başarımlarla ilgili tüm sorunlarınızı çözer!

Thank you so much, my problem is solved, thank you very much!

#### Comment 5 by `7wak` at `2026-11-09T17:42:11Z`

> This repository is updated with the latest forks and PRs from the developers and is actively maintained:
> 
> https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6
> 
> Hopefully, this release fixes all your pattern-related and achievement issues!

tysm u are the best ♥

---

## Issue #224: Missing signature for Steam build 1793235415 (OpenSteamTool 1.4.8)

- **State:** `open`
- **Labels:** bug
- **Author:** `ilyamaximkin`
- **Created:** `2026-10-30T12:05:15Z` | **Updated:** `2026-11-15T12:38:20Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/224

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1793235415

### Windows version

Windows 11 IoT Enterprise LTSC 24h2 (26100.9457)

### Describe the bug

After updating Steam to build 1793235415, OpenSteamTool 1.4.8 shows three popups on startup:

1. "signature file not found for steamclient64.dll"
2. "signature file not found for steamui.dll"
3. "IPC spec missing" for steamclient

As a result, all hooks that depend on steamclient64.dll / steamui.dll are disabled for the session, IPC interception is disabled, and addappid() unlocking does not work at all.

I checked the steam-monitor repository in the `pattern` and `ipc` branches: the required TOML files for my DLL hashes are NOT present, so the parser apparently has not processed this build yet (or has stopped working).

Diagnostics from the popups:
- OpenSteamTool version: 1.4.8
- Steam Build ID: 1793235415
- steamclient64.dll SHA-256: 5aa9bcc2eceff9188cbb1a09aef34188201f18cda0381f0aefed5502367f8752
- steamui.dll SHA-256: 844f7afeb1543ba008940513931e65b5c6944cf597e0418f0509fbb0b56cc2
- Missing IPC spec path: <Steam>/opensteamtool/ipc/steamclient/5aa9bcc2eceff9188cbb1a09aef34188201f18cda0381f0aefed5502367f8752.toml

### Steps to reproduce

1. Place the OpenSteamTool 1.4.8 DLLs (OpenSteamTool.dll, dwmapi.dll, xinput1_4.dll) into the Steam root directory.
2. Update Steam to build 1793235415.
3. Launch Steam.
4. Observe the three warning popups ("signature file not found for steamclient64.dll", "signature file not found for steamui.dll", "IPC spec missing").
5. Try to use addappid() in a Lua script — unlocking has no effect because hooks are disabled.

### Expected behavior

OpenSteamTool should fetch the matching signature TOML files for build 1793235415 from steam-monitor (pattern / ipc branches), or fall back to a valid local cache, enable the steamclient64.dll / steamui.dll hooks and IPC interception, and allow addappid() unlocking to work — without showing any popups.

### Actual behavior

OpenSteamTool cannot find signatures for the current Steam build, disables the steamclient64.dll and steamui.dll hooks and IPC interception for the session, and shows three warning popups. Game unlocking is completely non-functional until signatures for build 1793235415 are published to steam-monitor.

### Log files

[opensteamtool.zip](https://github.com/user-attachments/files/34181173/opensteamtool.zip)

### Lua configuration (if relevant)

```lua
Full Lua config in use (no tokens / no depot keys / no AppTicket-ETicket — nothing sensitive to redact). addappid() calls are syntactically correct and simply never reach the hooks because signatures for build 1793235415 are missing, which is exactly what this report is about.


-- TMNT: Shredder's Revenge
addappid(1361510)
addappid(2348930)
addappid(2925190)

-- Humans are not that against Lizardwomen — DLC only (base game already owned)
addappid(2881420)

-- Humans are not that against Lizardwomen 2 + DLC
addappid(2642840)
addappid(4116160)
addappid(4116200)
```

### Additional context

<img width="1455" height="624" alt="Image" src="https://github.com/user-attachments/assets/453f26ba-8ea1-4aeb-b0d4-4a873b5570be" />

Environment:
- OS: Windows 11 IoT Enterprise LTSC 24H2 (26100.9457)
- Region: Russia
- Antivirus: completely disabled
- VPN: not used during these tests
- Steam is fully closed via Task Manager / taskkill before each relaunch (no leftover steam.exe / steamwebhelper.exe).

Network note: from Russia raw.githubusercontent.com is often blocked/unstable, so the jsDelivr fallback matters. However, the primary cause here is that the required TOML files are absent from the steam-monitor repository itself — even perfect network access would not help until the parser publishes signatures for build 1793235415.

Attached: screenshots of the three popups (steamclient64.dll, steamui.dll, IPC spec missing) showing the exact SHA-256 values and Build ID.

Please add signatures for Steam build 1793235415 to steam-monitor (pattern + ipc), or advise if the parser is currently broken/stale.

### Comments (1)

#### Comment 1 by `ilyamaximkin` at `2026-11-15T12:38:19Z`

Steam updated again; previous signatures no longer match. Current build:

- OpenSteamTool version: 1.4.8
- Steam Build ID: 1794424036
- steamclient64.dll SHA-256: ebf46f84606e4dc49ebd551f6621f7ca5c19927d572a49f0aa4925ce9414096c
- steamui.dll SHA-256: 5fdf0f7972ed7f6acb3949ec6dcd8a424e607a044a3e992bd3ffe8ebcf4d96f7

Debug log shows HTTP 404 for all three:
pattern/steamui, pattern/steamclient, ipc/steamclient (no local cache either).
Hooks are therefore disabled and addappid() has no effect.

Note: I was enrolled in the Steam beta; I am switching back to the stable branch.
Please publish signatures for build 1794424036 (stable), or confirm the parser is stale.

Environment
OS: Windows 10 Pro 22H2 (19045.5247)

---

## Issue #225: [BUG]

- **State:** `open`
- **Labels:** bug
- **Author:** `leiwenhe77-pixel`
- **Created:** `2026-10-31T04:14:16Z` | **Updated:** `2026-11-05T14:16:04Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/225

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1792618285

### Windows version

_No response_

### Describe the bug

cannot open game Aion2 from steam, and it show pitch notes to report here. please look at attached.

### Steps to reproduce

<img width="324" height="332" alt="Image" src="https://github.com/user-attachments/assets/9b87c1a7-6d04-4c05-ad99-dd8edf8cfdda" />

### Expected behavior

<img width="324" height="332" alt="Image" src="https://github.com/user-attachments/assets/6f3f7d27-195c-4c27-86e2-d3d221d940b0" />

### Actual behavior

<img width="324" height="332" alt="Image" src="https://github.com/user-attachments/assets/db323cda-7687-4066-8b7a-dd7ea3816153" />

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

<img width="324" height="332" alt="Image" src="https://github.com/user-attachments/assets/41fd8cde-e3f2-4c09-a9e4-336e96dfc5e7" />

### Comments (2)

#### Comment 1 by `isxlan0` at `2026-11-04T13:11:34Z`

I replaced it with a library from another source and submitted the changes: https://github.com/OpenSteam001/OpenSteamTool/pull/218. You can also use the version where I’ve replaced the cloud library: https://github.com/isxlan0/OpenSteamTool/releases/tag/v1.4.8

#### Comment 2 by `Contrary-v2` at `2026-11-05T14:16:04Z`

This repository is updated with the latest forks and PRs from the developers and is actively maintained:

https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6

Hopefully, this release fixes all your pattern-related and achievement issues!

---

## Issue #226: [BUG] 1.• Unsupported Steam Version / IPC spec missing.

- **State:** `open`
- **Labels:** bug
- **Author:** `iqbal01234`
- **Created:** `2026-10-31T14:45:26Z` | **Updated:** `2026-12-12T12:46:17Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/226

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

e.g. 1792618285

### Windows version

e.g. Windows 11 Home Single Language 26H2 (26300.9818)

### Describe the bug

<img width="3000" height="4000" alt="Image" src="https://github.com/user-attachments/assets/3a29b64a-6315-4fa7-9ef3-ce08bd499aee" />

<img width="3000" height="4000" alt="Image" src="https://github.com/user-attachments/assets/722da8e7-c4c6-4949-9567-0ac333e1a2b6" />

<img width="3000" height="4000" alt="Image" src="https://github.com/user-attachments/assets/ea2a3894-ae9e-4139-8aec-3507f902190d" />



### Steps to reproduce

1. Update Steam client to the latest version (Build ID: 1792618285).
2. Place the OpenSteamTool v1.4.8 DLL files into the Steam root folder.
3. Launch Steam.
4. Observe the pop-up errors: "Unsupported Steam Version: signature file not found for steamui.dll" and "IPC spec missing".


### Expected behavior

OpenSteamTool should launch normally with the latest Steam update without showing DLL signature errors.

<img width="4000" height="3000" alt="Image" src="https://github.com/user-attachments/assets/592a47ca-aeae-4fdf-9eba-75d2022e88be" />

### Actual behavior

The tool fails to hook into Steam after the update. It shows pop-up errors stating that the signature file is not found for steamui.dll and steamclient64.dll, and that the IPC spec is missing.


### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (5)

#### Comment 1 by `node4js` at `2026-11-01T17:10:13Z`

"I have searched existing issues and confirmed this has not been reported." 🥹

#### Comment 2 by `sergeyrenamed-coder` at `2026-11-02T08:06:32Z`

# Workaround: signature/IPC files missing for build 1792618285 (stable, 2026-10-21)

Affected hashes:

- `steamclient64.dll` SHA-256: `253e0a11a4415b38c78a42f7bdd6ecc426455f06c1ba6453a48090df3142dbbc`
- `steamui.dll` SHA-256: `cd9226db4e6c28942df70c22c0475d91fdd62cba5f100baae2d65af57cabb610`

## Why this happens

On every launch OpenSteamTool computes the SHA-256 of `steamclient64.dll` and `steamui.dll` and fetches the matching TOMLs from `generator.ryuu.lol` / `OpenSteam001/steam-monitor`. For this build no TOMLs are published yet (the auto-resolve run is blocked — see issues #41–#45 in `hazre/steam-monitor`, "Pattern resolve blocked"), so the local cache stays empty and the three popups appear on every start.

Additionally, in my case `generator.ryuu.lol` is unreachable from my network (connection reset during the TLS handshake, verified with curl), so the built-in fetch fails regardless.

## Workaround (verified working)

Manually drop the three TOMLs into the local cache from the `JYM34/steam-monitor` mirror (same machine-generated format, generated by `resolve_patterns.py` / `resolve_ipc.py`):

1. Close Steam completely (Steam → Exit).
2. Download the three files:

   - `https://raw.githubusercontent.com/JYM34/steam-monitor/pattern/steamclient/253e0a11a4415b38c78a42f7bdd6ecc426455f06c1ba6453a48090df3142dbbc.toml`
   - `https://raw.githubusercontent.com/JYM34/steam-monitor/pattern/steamui/cd9226db4e6c28942df70c22c0475d91fdd62cba5f100baae2d65af57cabb610.toml`
   - `https://raw.githubusercontent.com/JYM34/steam-monitor/ipc/steamclient/253e0a11a4415b38c78a42f7bdd6ecc426455f06c1ba6453a48090df3142dbbc.toml`

3. Save them (keep the full `<sha256>.toml` filenames) into:

   - `<Steam>\opensteamtool\pattern\steamclient\`
   - `<Steam>\opensteamtool\pattern\steamui\`
   - `<Steam>\opensteamtool\ipc\steamclient\`

4. Start Steam. All three dialogs should be gone.

Verified on OpenSteamTool 1.0.0 / Windows: the SHA-256 on disk matches the TOML filenames byte-for-byte, and the downloaded files parse as valid pattern/IPC TOMLs (named functions, RVAs, byte signatures).

## Optional: make future builds resolve automatically

Create `opensteamtool.toml` next to `steam.exe` and point the remote at the mirror, which lives on GitHub raw (reachable where `generator.ryuu.lol` is blocked) and publishes new builds automatically:

```toml
[remote]
url_template = "https://raw.githubusercontent.com/JYM34/steam-monitor/{channel}/{component}/{sha256}.toml"
```

This maps directly to the mirror's branch layout (`pattern/steamclient`, `pattern/steamui`, `ipc/steamclient`), so new Steam updates should be picked up without manual files.

#### Comment 3 by `isxlan0` at `2026-11-04T13:04:07Z`

I replaced it with a library from another source and submitted the changes: https://github.com/OpenSteam001/OpenSteamTool/pull/218. You can also use the version where I’ve replaced the cloud library: https://github.com/isxlan0/OpenSteamTool/releases/tag/v1.4.8

#### Comment 4 by `Contrary-v2` at `2026-11-05T14:15:50Z`

This repository is updated with the latest forks and PRs from the developers and is actively maintained:

https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6

Hopefully, this release fixes all your pattern-related and achievement issues!

#### Comment 5 by `shawnchen2023` at `2026-12-12T12:46:17Z`

> This repository is updated with the latest forks and PRs from the developers and is actively maintained:
> 
> https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6
> 
> Hopefully, this release fixes all your pattern-related and achievement issues!

<img width="1842" height="472" alt="image" src="https://github.com/user-attachments/assets/768936dc-c9e3-46d2-9722-97387f6ac393" />
can this be fixed?


---

## Issue #227: [DOCS] Steam BuildID 1792618285 New IPC spec Upload (上传缺失的IPC Spec)

- **State:** `open`
- **Labels:** documentation
- **Author:** `LotusHirasawaSusumu`
- **Created:** `2026-11-02T01:44:57Z` | **Updated:** `2026-11-02T01:47:35Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/227

### Body

### Location

https://github.com/OpenSteam001/steam-monitor

### Kind of issue

Incorrect / outdated

### Description

### Summary
The IPC spec is missing for Steam BuildID 1792618285. Since the relevant project—steam-monitor (https://github.com)
has not seen any updates on any branch for the past two months, I performed reverse engineering on `steamclient64.dll` using Ghidra to extract the configuration.

### Help Wanted
This issue is intended to reduce the workload for others interested in reverse-engineering these TOML files. I have already extracted the IPC spec TOML, but the following items are still missing. Since extracting them is more complex, I would greatly appreciate any assistance:

- `<Steam>\opensteamtool\pattern\steamclient\<sha>.toml`
- `<Steam>\opensteamtool\pattern\steamui\<sha>.toml`

*(Please see the attached screenshot for the 2 missing patterns)*

---

<img width="1280" height="764" alt="Image" src="https://github.com/user-attachments/assets/5b3f948b-7fb3-4b61-ac40-84756e0ddb14" />

### Suggested change


### Extracted IPC Spec TOML
Below is the data for Steam BuildID 1792618285.

**File Path:** `<Steam>\opensteamtool\ipc\steamclient\253e0a11a4415b38c78a42f7bdd6ecc426455f06c1ba6453a48090df3142dbbc.toml`

```toml
[IClientUser]
interface_id = 1
vtable_rva = "0x13296E0"

[IClientUser.GetSteamID]
method_index = 10
funcHash = "0xD6FC3200"
wrapper_rva = "0x7A23C0"
fencepost = "0xD7058CA5"
argc = 0

[IClientUser.GetAppOwnershipTicketExtendedData]
method_index = 105
funcHash = "0xC7E71245"
wrapper_rva = "0x76AAD0"
fencepost = "0xC8449840"
argc = 2

[IClientUser.RequestEncryptedAppTicket]
method_index = 120
funcHash = "0x25D6BB1D"
wrapper_rva = "0x8612E0"
fencepost = "0x2646B663"
argc = 2

[IClientUser.GetEncryptedAppTicket]
method_index = 121
funcHash = "0xE0468CB4"
wrapper_rva = "0x77D660"
fencepost = "0xE0B80200"
argc = 1

[IClientUtils]
interface_id=4
vtable_rva = "0x132F118"

[IClientUtils.GetAppID]
method_index = 19
funcHash = "0x09607EC4"
wrapper_rva = "0x769830"
fencepost = "0x0AFE7552"
argc = 0

[IClientUtils.GetAPICallResult]
method_index = 24
funcHash = "0x2D3D3947"
wrapper_rva = "0x765670"
fencepost = "0x2EDF5EE6"
argc = 3
```


### Comments (0)

_No comments._

---

## Issue #228: [BUG] Missing signatures for Build 1794013917

- **State:** `open`
- **Labels:** (none)
- **Author:** `dutchdevil-83`
- **Created:** `2026-11-07T02:21:25Z` | **Updated:** `2026-11-07T04:19:33Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/228

### Body

### Prerequisites
- [x] I have searched existing issues
- [x] Using latest OpenSteamTool / BetterSteamTools

### Steam client version
1794013917

### Diagnostics from OpenSteamTool popup

**steamclient64.dll SHA-256**  
`2f378d2c49e1770b5a1de0e2c461dd5a987558cd22d1d95ac3d9ed026d10cb36`

**steamui.dll SHA-256**  
`29678ea5ad1749ceedf66a76e55ee07fb0fdfd15e4c9be72af79f75b8c011db9`

### Request
Please publish the missing pattern + IPC TOML files for this build.

### Comments (1)

#### Comment 1 by `huanyuejue` at `2026-11-07T04:17:56Z`

You can check the TOML releases on my repo here: [huanyuejue/steam-monitor](https://github.com/huanyuejue/steam-monitor)
It includes the latest files you need for build 1794013917. 
You can manually download them and place them into the corresponding directories.

---

## Issue #229: [BUG] IPC spec missing for Steam Build 1792618285

- **State:** `open`
- **Labels:** bug
- **Author:** `MHSY66`
- **Created:** `2026-11-07T04:35:36Z` | **Updated:** `2026-11-07T20:28:57Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/229

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1792618285

### Windows version

_No response_

### Describe the bug

### Describe the bug
When launching Steam, the OpenSteamTool throws an error: "IPC spec file not found. IPC interception is disabled for this session; pattern-based hooks are unaffected."

I checked the upstream repository, and it seems there is no `.toml` file published yet for my current Steam version. Accessing the matching direct URL returns a 404 error.

### Steam diagnostics
- OpenSteamTool version: 1.4.8
- Build ID: 1792618285
- steamclient64.dll SHA: `253e0a11a4415b38c78a42f7bdd6ecc426455f06c1ba6453a48090df3142dbbc`
- steamui.dll SHA: `cd9226db4e6c28942df70c22c0475d91fdd62cba5f100baae2d65af57cabb610`

### Steps to reproduce
1. Launch Steam.
2. The OpenSteamTool error popup appears immediately.

### Steps to reproduce

1. Install OpenSteamTool to the Steam root directory.
2. Launch Steam.
3. The "IPC spec file not found" popup appears immediately.

<img width="720" height="810" alt="Image" src="https://github.com/user-attachments/assets/09c18793-f6ea-4c4b-bc1d-9b88c0115a05" />

### Expected behavior

Steam should launch normally without any error popups, and OpenSteamTool should load its configuration successfully.

### Actual behavior

Steam launches, but an error popup appears immediately stating "IPC spec file not found. IPC interception is disabled for this session". Accessing the matching TOML URL returns a 404 error.

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `Contrary-v2` at `2026-11-07T20:28:57Z`

This repository is updated with the latest forks and PRs from the developers and is actively maintained:

https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6

Hopefully, this release fixes all your pattern-related and achievement issues!

---

## Issue #232: [BUG] Missing signature for steamui.dll cd9226db4e6c28942df70c22c0475d91fdd62cba5f100baae2d65af57cabb610.toml

- **State:** `open`
- **Labels:** bug
- **Author:** `giftedvessel179-dev`
- **Created:** `2026-11-11T05:22:41Z` | **Updated:** `2026-11-12T10:39:30Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/232

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

 1792618285

### Windows version

_No response_

### Describe the bug

cd9226db4e6c28942df70c22c0475d91fdd62cba5f100baae2d65af57cabb610.toml

### Steps to reproduce

1. Launch Steam with OpenSteamTool active.
2. The "signature file not found for steamui.dll" error pops up immediately.

### Expected behavior

Steam should launch normally with OpenSteamTool injected, without any missing signature errors.

### Actual behavior

An error window appears immediately stating "signature file not found for steamui.dll" and hooks are disabled.

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `Contrary-v2` at `2026-11-12T10:39:30Z`

This repository is updated with the latest forks and PRs from the developers and is actively maintained:

https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.7

Hopefully, this release fixes all your pattern-related and achievement issues!

---

## Issue #237: [BUG] Critical error. This prevents the use of manifests.

- **State:** `open`
- **Labels:** bug
- **Author:** `LeoBanned`
- **Created:** `2026-11-13T09:32:45Z` | **Updated:** `2026-11-16T10:43:20Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/237

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1794424036

### Windows version

_No response_

### Describe the bug

Following a recent Steam update, all games added via manifests show a size of 0 bytes during installation. Games that were purchased or are free-to-play, however, install correctly.
A temporary workaround is to add a free game to your account; this causes the games added via manifests to display their correct file size during installation. However, after a restart, they once again show as 0 bytes.
They use up-to-date forks of OST.

<img width="528" height="77" alt="image" src="https://github.com/user-attachments/assets/5c300f16-bdc5-4d87-9bcc-829f87f42820" />

### Steps to reproduce

1. Placed the DLL as instructed
2. Launched Steam
3. Added the game via the manifest
4. Restarted Steam
5. Upon attempting to install, the game shows 0 bytes

### Expected behavior

After adding the game, it should display the correct game size.

### Actual behavior

Right now, games added via a manifest show 0 bytes.
And this is a very common issue.

### Log files

[opensteamtool.zip](https://github.com/user-attachments/files/34795640/opensteamtool.zip)

[opensteamtool (2).zip](https://github.com/user-attachments/files/34795804/opensteamtool.2.zip)

These are two different people, two different computers, and one problem—the one described above.

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `AlooKaParatha7` at `2026-11-16T10:43:20Z`

any fix yet?

---

## Issue #238: [BUG] OPEN STEAM TOOL - IPC SPEC MISSING [OPENSTEAMTOOLS UNSUPPORTED STEAM VERSION

- **State:** `open`
- **Labels:** bug
- **Author:** `hdbhd4873-sketch`
- **Created:** `2026-11-13T14:44:51Z` | **Updated:** `2026-11-24T08:49:15Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/238

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

12312312312

### Windows version

_No response_

### Describe the bug

ASD

### Steps to reproduce

ASD

### Expected behavior

AS

### Actual behavior

<img width="1119" height="504" alt="image" src="https://github.com/user-attachments/assets/adb30208-0da5-4ed3-8fdd-2d0c97727456" />

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (3)

#### Comment 1 by `AlekseyShvartsGD` at `2026-11-14T12:11:49Z`

i have the same errors, even downloading the steam twice, copying the dlls to the original steam and restart it didn't fix

#### Comment 2 by `AlekseyShvartsGD` at `2026-11-14T13:19:38Z`

but if you REALLY want to fix that, check https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6

#### Comment 3 by `2004picatjerome-droid` at `2026-11-24T08:49:14Z`

bug

---

## Issue #239: [BUG] IPC specs not found and some signatures not found

- **State:** `open`
- **Labels:** bug
- **Author:** `AlekseyShvartsGD`
- **Created:** `2026-11-14T12:21:22Z` | **Updated:** `2026-11-15T04:08:47Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/239

### Body

### Prerequisites

- [ ] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1794536281

### Windows version

Windows 11 26H2 (26300.9974)

### Describe the bug

<img width="1228" height="448" alt="image" src="https://github.com/user-attachments/assets/86c85e80-708d-4d17-a1af-b492dccefef8" />

### Steps to reproduce

1. installed LuaTools
2. installed some lua files
3. launched steam (1 day after the LuaTools has been installed)
4. 3 errors has been occurred

### Expected behavior

doesn't throw any errors, no "purchase" button

### Actual behavior

throws errors, purchase button

### Log files

[opensteamtool.zip](https://github.com/user-attachments/files/34849637/opensteamtool.zip)

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `mcl123451` at `2026-11-15T04:08:16Z`

同问

<img width="1787" height="706" alt="屏幕截图 2026-11-15 120731" src="https://github.com/user-attachments/assets/9a3e745c-64f9-4c8c-8c15-7eb02c9e2ed1" />

---

## Issue #240: [BUG] After updating the Steam client to the latest version, game achievements fail to display. Also, the installation size is shown as 0B.

- **State:** `closed` (`completed`)
- **Labels:** bug
- **Author:** `Iwf10310`
- **Created:** `2026-11-17T04:33:47Z` | **Updated:** `2026-11-21T16:32:16Z` | **Closed:** `2026-11-21T07:24:39Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/240

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1794536281

### Windows version

win11 23H2

### Describe the bug

After updating the Steam client to the latest version, game achievements fail to display. Also, the installation size is shown as 0B.

### Steps to reproduce

After updating the Steam client to the latest version, game achievements fail to display. Also, the installation size is shown as 0B.

### Expected behavior

Achievements are not displayed, and it shows 0b when downloading the game

### Actual behavior

Achievements are not displayed, and it shows 0b when downloading the game

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (8)

#### Comment 1 by `spacest` at `2026-11-18T04:50:50Z`

Same problem here...

#### Comment 2 by `Contrary-v2` at `2026-11-19T15:07:53Z`

This repository is updated with the latest forks and PRs from the developers and is actively maintained:

https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6

Hopefully, this release fixes all your pattern-related and achievement issues!

#### Comment 3 by `Iwf10310` at `2026-11-20T19:24:11Z`

> This repository is updated with the latest forks and PRs from the developers and is actively maintained:此代码仓库已同步开发者的最新复刻版本与拉取请求，并得到积极维护：
> 
> [https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6](https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6)
> 
> Hopefully, this release fixes all your pattern-related and achievement issues!希望这个版本能修复你所有与模式相关的问题以及成就问题！

This version still has the 0B issue. Note that this problem only occurs on clients running the latest stable build 1794536281.

#### Comment 4 by `spacest` at `2026-11-20T20:03:07Z`

> > This repository is updated with the latest forks and PRs from the developers and is actively maintained:此代码仓库已同步开发者的最新复刻版本与拉取请求，并得到积极维护：
> > [https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6](https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6)
> > Hopefully, this release fixes all your pattern-related and achievement issues!希望这个版本能修复你所有与模式相关的问题以及成就问题！
> 
> This version still has the 0B issue. Note that this problem only occurs on clients running the latest stable build 1794536281.

Does it solve the achievement problem? How exactly you test it? Just unzip and dump all the file to the stream root folder? 

#### Comment 5 by `spacest` at `2026-11-21T16:22:38Z`

@Iwf10310 how did you solve the achievement problem?

#### Comment 6 by `Iwf10310` at `2026-11-21T16:24:36Z`

The issue wasn’t fixed, so I reverted to the old Steam client.

#### Comment 7 by `spacest` at `2026-11-21T16:25:36Z`

> This repository is updated with the latest forks and PRs from the developers and is actively maintained:
> 
> https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6
> 
> Hopefully, this release fixes all your pattern-related and achievement issues!

@Contrary-v2 the installation doesn't work. 404

#### Comment 8 by `spacest` at `2026-11-21T16:32:16Z`

> The issue wasn’t fixed, so I reverted to the old Steam client.

Thanks. If there's a link I can learn about how to roll back steam client version, and prevent force update, I'll be much appreciated. Quick search doesn't give a great answer. 

---

## Issue #241: [BUG] opensteamTools - Missing Signatures

- **State:** `open`
- **Labels:** bug
- **Author:** `nawafxo`
- **Created:** `2026-11-17T11:02:56Z` | **Updated:** `2026-11-19T15:07:49Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/241

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1794536281

### Windows version

11

### Describe the bug

i don't know what is the problem and how fix it .

<img width="388" height="322" alt="لقطة الشاشة 1448-06-07 140128" src="https://github.com/user-attachments/assets/5a782d06-d602-4c5e-a76c-bd5197c80777" />

### Steps to reproduce

when open steam show this page 

### Expected behavior

-

### Actual behavior

-

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (1)

#### Comment 1 by `Contrary-v2` at `2026-11-19T15:07:49Z`

This repository is updated with the latest forks and PRs from the developers and is actively maintained:

https://github.com/Contrary-v2/SteamDaddy-Dll/releases/tag/v4.0.6

Hopefully, this release fixes all your pattern-related and achievement issues!

---

## Issue #242: [BUG] `-onlinefix` causes games to miss/overwrite saves

- **State:** `open`
- **Labels:** bug
- **Author:** `funnotbun`
- **Created:** `2026-11-20T02:34:25Z` | **Updated:** `2026-11-20T02:34:25Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/242

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1794536281

### Windows version

Windows 10 x64

### Describe the bug

See below

### Steps to reproduce

1. Launch a Steam Cloud-enabled game (I was trying Slay the Spire 2, AppID `2868840`) that already has saves in `userdata\<uid>\2868840\remote\` beforehand with `-onlinefix`.
2. The game fails to load existing saves and creates fresh save files under `userdata\<uid>\480\remote\`.
3. For games that mirror Steam Cloud to local AppData (such as Slay the Spire 2), this also overwrites local saves with the empty `480` cloud state.

### Expected behavior

Game loads the savefile from the correct remote folder like when not using `-onlinefix`.

### Actual behavior

See steps to reproduce.

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

`diff --git a/src/Hook/Hooks_IPC.cpp b/src/Hook/Hooks_IPC.cpp`
```diff
index 6ccc8a2..456d001 100644
--- a/src/Hook/Hooks_IPC.cpp
+++ b/src/Hook/Hooks_IPC.cpp
@@ -105,12 +105,41 @@ namespace {
         PipeManager::OnHandshake(pipe);
     }
 
+    // Redirect IClientRemoteStorage calls from Spacewar (480) back to the real
+    // AppId when -onlinefix is active so Steam Cloud reads/writes the game's
+    // actual userdata/<uid>/<realAppId>/remote/ directory.
+    static void RedirectOnlineFixRemoteStorage(CUtlBuffer* pRead)
+    {
+        const AppId_t realAppId = Hooks_Misc::GetOnlineFixRealAppId();
+        if (!realAppId) return;
+
+        IPCMessages::IPCRequest request{pRead};
+        if (!request.ok() || request.command() != EIPCCommand::InterfaceCall) return;
+
+        IPCMessages::IPCInterfaceCall call{request.body()};
+        if (!call.ok() || call.interfaceID() != EIPCInterface::IClientRemoteStorage) return;
+
+        auto body = call.body();
+        if (body.size() < sizeof(AppId_t)) return;
+
+        AppId_t argAppId = 0;
+        std::memcpy(&argAppId, body.data(), sizeof(AppId_t));
+        if (argAppId != kOnlineFixAppId) return;
+
+        std::memcpy(const_cast<uint8_t*>(body.data()), &realAppId, sizeof(AppId_t));
+        LOG_IPC_DEBUG("IClientRemoteStorage: redirect appId {} -> {} (funcHash=0x{:08X})",
+                      argAppId, realAppId, call.funcHash());
+    }
+
     HOOK_FUNC(IPCProcessMessage, bool,void* pServer, HSteamPipe hSteamPipe,
               CUtlBuffer* pRead, CUtlBuffer* pWrite)
     {
         // handle handshake messages
         HandleHandshake(pServer, hSteamPipe, pRead);
 
+        // Redirect IClientRemoteStorage appId 480 -> real AppId for -onlinefix games
+        RedirectOnlineFixRemoteStorage(pRead);
+
         IPCDispatch dispatch = ResolveDispatch(pServer, hSteamPipe, pRead);
         // If we didn't find a handler for this message, just pass through to the original function.
         if(!dispatch.enabled()) return oIPCProcessMessage(pServer, hSteamPipe, pRead, pWrite);
```
`diff --git a/src/Hook/Hooks_Misc.cpp b/src/Hook/Hooks_Misc.cpp`
```diff
index 367d851..950d9c8 100644
--- a/src/Hook/Hooks_Misc.cpp
+++ b/src/Hook/Hooks_Misc.cpp
@@ -140,6 +140,10 @@ namespace Hooks_Misc {
         if (g_OnlineFixRealAppId) return g_OnlineFixRealAppId;
         return GetAppIDForCurrentPipeWrap();
     }
+
+    AppId_t GetOnlineFixRealAppId() {
+        return g_OnlineFixRealAppId;
+    }
     
     bool EnsureBufferCapacity(CUtlBuffer* pWrite, uint32 newCapacity,bool updatePut)
     {
```
`diff --git a/src/Hook/Hooks_Misc.h b/src/Hook/Hooks_Misc.h`
```diff
index 044bf21..044bf21 100644
--- a/src/Hook/Hooks_Misc.h
+++ b/src/Hook/Hooks_Misc.h
@@ -24,6 +24,9 @@ namespace Hooks_Misc {
     // otherwise fall back to GetAppIDForCurrentPipe().
     AppId_t ResolveAppId();
 
+    // Returns the real AppId when -onlinefix is active, or 0 otherwise.
+    AppId_t GetOnlineFixRealAppId();
+
     // Get localized game name via GetAppDataFromAppInfo (cached).
     std::string GetGameNameByAppID(AppId_t appId);
 ```

### Comments (0)

_No comments._

---

## Issue #243: [BUG] Unsupported Steam Version - Build ID 1794536281

- **State:** `open`
- **Labels:** bug
- **Author:** `minhtriubt-cmd`
- **Created:** `2026-11-24T09:51:21Z` | **Updated:** `2026-11-30T06:07:18Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/243

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1794536281

### Windows version

Windown 10

### Describe the bug

OpenSteamTool: signature file not found for steamui.dll.

Steam diagnostics:
OpenSteamTool version: 1.4.8
Build ID: 1794536281
steamclient64.dll SHA: 669fa08e259277fbf5a1dfe15ce88afe734e89151194304b44d92f418dcc985b
steamui.dll SHA: 2dfb0a5d50dd90667549cc7d413c7bfb0794c9af4ebaf08bf1cf7d938a11ea93


### Steps to reproduce

1. Place OpenSteamTool DLLs in the Steam root directory
2. Launch Steam client (Build ID: 1794536281)
3. Observe the "Unsupported Steam Version - signature file not found for steamui.dll" popup


### Expected behavior

OpenSteamTool should load the matching signature file for steamui.dll without showing an unsupported version error.


### Actual behavior

A popup appears saying "OpenSteamTool: signature file not found for steamui.dll" and hooks depending on steamui.dll are disabled.


### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (7)

#### Comment 1 by `sheepdean` at `2026-11-26T13:58:07Z`

Steam BuildID: 1794536281
steamclient64.dll sha256: 669fa08e259277fbf5a1dfe15ce88afe734e89151194304b44d92f418dcc985b
steamui.dll sha256: 2dfb0a5d50dd90667549cc7d413c7bfb0794c9af4ebaf08bf1cf7d938a11ea93
Missing pattern and IPC toml files, popups on startup.


#### Comment 2 by `neuroincite` at `2026-11-28T05:37:01Z`

Diagnostic data: current signatures for build 1792618285 (Steam Oct 24) hard-crash Steam and 1794013917 looks unreachable via Wayback
I tested the published ones and they're bad:

    Build 1794536281 (current, Nov 27): no TOMLs on official pattern/ipc branches or community mirrors (huanyuejue, Keleven-11, JYM34). OST loads, hooks disabled, popups as expected.

    Build 1792618285 (after Wayback downgrade, web/20261108id_ or 20261115id_ — both resolve to the same 20261024151449 manifest capture):
        Signatures exist on Keleven-11/steam-monitor (main branch) → Steam crashes on launch with all three TOMLs cached.
        Signatures also exist on huanyuejue/steam-monitor (main branch) → Steam also crashes on launch.
        Crash confirmed OST-caused: moving dwmapi.dll / xinput1_4.dll / OpenSteamTool.dll out of the Steam root makes the same Steam build boot and shut down cleanly; restoring them + any of these TOMLs = crash. Dumps land in <Steam>\dumps\ (e.g. crash_steam.exe_20261128000839_1.dmp).
        So the published patterns in both mirrors appear invalid (crash on hook apply, not just disabled hooks).
        JYM34/steam-monitor has no files for this build at all.

Build 1794013917: appears in huanyuejue's version table, but I couldn't reach it. The Wayback client-package archive only has one manifest capture in this window (20261024151449, version 1792618285), so any 2026110X/2026111X snapshot URL rounds down to Oct 24. If anyone has a working downgrade path to 1794013917, its signatures might be the valid ones.


#### Comment 3 by `futurelesswindchan` at `2026-11-29T14:21:52Z`

Note: English is not my first language. I translated this from Chinese with AI. Please ask if anything is unclear.

Hi, sharing a downstream test result for **Steam build `1794536281` on Windows x64**. The DLL hashes in this issue exactly match our test environment:

```text
steamclient64.dll:
669fa08e259277fbf5a1dfe15ce88afe734e89151194304b44d92f418dcc985b

steamui.dll:
2dfb0a5d50dd90667549cc7d413c7bfb0794c9af4ebaf08bf1cf7d938a11ea93
```

I maintain a small OST fork for users of my DLC configuration manager, KAZEUSA. We produced metadata from the matching local DLLs and tested it with the corresponding code changes:

- 19 steamclient patterns, 6 steamui patterns, and 6 IPC methods.
- The CNetPacket compatibility fix from #212.
- An adaptation of `BuildSpawnEnvBlock` to the six-argument prototype found in this build, named `BuildSpawnEnvBlockV2` to distinguish it from the old signature.
- Cache-first metadata loading, with background refresh for the next launch.

**These TOMLs are not a standalone fix for an unpatched upstream binary.** The code changes and metadata need to be considered together.

Sources and test references:

- [Metadata repository — `pattern` and `ipc` branches](https://github.com/futurelesswindchan/OpenSteamTool-KazeFork-metadata)
- [Published source tag and release notes](https://github.com/futurelesswindchan/OpenSteamTool-KazeFork/releases/tag/kaze.1)
- [Release and Debug CI builds](https://github.com/futurelesswindchan/OpenSteamTool-KazeFork/actions/runs/46264652479)
- [Release build workflow](https://github.com/futurelesswindchan/OpenSteamTool-KazeFork/actions/runs/46265343582)

Local Debug testing passed startup without missing-signature/IPC popups, DLC configuration deployment/removal, a download/update, and more than 10 minutes of normal client operation. We also tested downloading all three metadata files without a cache; the downloaded files matched the previously tested local files byte-for-byte.

Limitations: this does not establish compatibility with other Steam builds. The `-onlinefix` AppID rewrite path and detection of a real Denuvo-protected executable were not verified. Runtime tests used local Debug builds; the GitHub-produced release archives have not yet been separately runtime-tested.

Regarding the earlier crash report: a crash after adding TOMLs does not by itself establish that the metadata is invalid. The binary's packet-layout compatibility also matters; without examining that exact binary and its dump, I cannot determine the cause.

Thanks to the upstream authors and community contributors, especially the work shared in #208, #212 and #227. Posting this as a reproducible downstream reference for this specific build.


#### Comment 4 by `zimorok` at `2026-11-30T05:25:01Z`

@futurelesswindchan your fork of OST just crashed on my end. it cannot get past the login screen, after login, Steam just dissapear even on fresh install

#### Comment 5 by `futurelesswindchan` at `2026-11-30T05:45:16Z`

Note: English is not my first language. I translated this from Chinese with AI. Please ask if anything is unclear.

@zimorok Thanks for reporting this. I retested KazeFork on my PC today (November 30), and it still works here. That does not rule out a compatibility issue on your setup, though; I cannot identify the cause from the symptom alone.

Could you first check your **Steam build and update channel (stable or beta)**? The build verified for `kaze.1` is **Windows x64, Steam build `1794536281`**, with these DLL hashes:

```text
steamclient64.dll SHA-256:
669fa08e259277fbf5a1dfe15ce88afe734e89151194304b44d92f418dcc985b

steamui.dll SHA-256:
2dfb0a5d50dd90667549cc7d413c7bfb0794c9af4ebaf08bf1cf7d938a11ea93
```

A fresh installation can download a different Steam build, so reinstalling does not necessarily reproduce the tested environment. Compatibility with other builds has not been established; I am not suggesting a downgrade.

A few things to check:

- Completely exit Steam before replacing files. Use **all three DLLs from the same KazeFork `kaze.1` archive** (`dwmapi.dll`, `xinput1_4.dll`, and `OpenSteamTool.dll`) in the Steam root directory. Please check for leftover loaders or DLLs from a previous OST/fork installation, and avoid mixing versions.
- If you previously set `[remote] url_template` in `opensteamtool.toml` for another metadata mirror, please mention that. It overrides KazeFork's default sources, and an existing cache is loaded before remote refresh. Please keep the current configuration/cache for diagnosis rather than deleting everything.
- As a comparison, with Steam fully exited, temporarily move the three KazeFork DLLs out of the Steam directory, then try starting Steam again. Does it also disappear after login without them? Please do not remove Steam's own files.

If it still fails with a matching setup, please try **all three DLLs from the `kaze.1` Debug archive**, reproduce once, and share `main.log`, `ipc.log`, and `platform.log` from `<Steam>/opensteamtool/`. Please also include your Windows version, the archive you originally used, and any other Steam plugins/injectors installed. Check the logs for personal information before posting.

The Debug `main.log` should include a `SteamDiagnostics:` line with the KazeFork version, Steam BuildID, and both DLL hashes. Even an incomplete log from the failed startup would help us determine how far initialization got.

For further troubleshooting, please open an issue in [the KazeFork repository](https://github.com/futurelesswindchan/OpenSteamTool-KazeFork/issues) and link it here, so we can keep fork-specific logs and follow-up in one place. Thanks!


#### Comment 6 by `zimorok` at `2026-11-30T05:56:58Z`

@futurelesswindchan I found the issue, its a conflicting dll file. i remove everything and start new install. now all seems good. my previous install didnt remove all files completely

the 'issue' tab is missing on your page?
<img width="885" height="120" alt="image" src="https://github.com/user-attachments/assets/d37a7932-2072-4859-9c8c-98ef05fe283f" />

#### Comment 7 by `futurelesswindchan` at `2026-11-30T06:07:18Z`

@zimorok Thanks for checking and reporting back! Glad it’s working now.

You’re right about the missing Issues tab — I had overlooked enabling it on the fork. It’s enabled now:  
https://github.com/futurelesswindchan/OpenSteamTool-KazeFork/issues

Thanks for pointing that out!

---

## Issue #244: [BUG] Not saving Game Launch options

- **State:** `open`
- **Labels:** bug
- **Author:** `GamerFoxy12`
- **Created:** `2026-12-03T23:22:38Z` | **Updated:** `2026-12-03T23:22:38Z`
- **URL:** https://github.com/OpenSteam001/OpenSteamTool/issues/244

### Body

### Prerequisites

- [x] I have searched existing issues and confirmed this has not been reported.
- [x] I am using the latest build version from the releases page.

### Steam client version

1788652215

### Windows version

_No response_

### Describe the bug

 if u restart while u choosed exprimental build it will switch to Default build

### Steps to reproduce

1. Game Properties
2. Game Versions
3. Pick experimental (if supported)
4. Restart Steam

### Expected behavior

Should save the Game Launch options

### Actual behavior

Not saves Game Launch options

### Log files

_No response_

### Lua configuration (if relevant)

```lua

```

### Additional context

_No response_

### Comments (0)

_No comments._

---
