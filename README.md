# AccelFix
Disables Windows mouse acceleration by patching win32kbase.sys in memory: the mouse acceleration gates, the sensitivity factor and the WM_INPUT delta writeback.

You won't really see, feel, or measure any difference. If Enhanced Pointer Precision is off and pointer speed is set to 6/11, there's no tangible difference. It's basically just enforcing what Windows already does under normal settings, on a per-boot basis. In other words, this project is pretty much useless for 99% of people

<img width="1920" height="1032" alt="image" src="https://github.com/user-attachments/assets/650fda5f-0dc3-46d2-8015-bb88becafdfc" />

![GitHub Release Downloads](https://img.shields.io/github/downloads/southtowne/AccelFix/total)

# Usage
Simply follow the quick and easy steps below ↓

1. Download [AccelFix.exe](https://github.com/southtowne/AccelFix/releases/download/v1.1/AccelFix.exe).
2. Right-click AccelFix.exe -> Run as administrator.

# Supported builds
The tool only patches the win32kbase.sys versions it has definitions for: Windows 11 22H2 (22621.457), 23H2 (22631.5624 and 22631.6199), 24H2 (26100.6725), 26H2 (26300.9807) and 26H1 (28000.3501). On any other build the byte check fails and it prints `No patch set matches the loaded win32kbase.sys` without writing anything. The ASUS driver (AsusBiosIoDrv64) must be installed on the machine; the tool starts its service but does not install the driver.

# Optional startup
Run `AccelFix.exe -startup` once to run it at logon (copies AccelFix.exe to `C:\Windows\AccelFix` and creates the Run entry `AccelFix`). Run `AccelFix.exe -remove-startup` to remove it.

# Optional Build instructions:

1. Prerequisites: Windows 10/11 x64, Visual Studio 2019 or 2022 with the "Desktop development with C++" workload (MSVC toolset, Windows 10/11 SDK).
2. Build: open a Command Prompt in this folder and run build.cmd
3. Output: the exe lands at AccelFix.exe in this folder.
4. Right-click AccelFix.exe -> Run as administrator.
