# AccelFix
Disables Windows mouse acceleration by patching win32kbase.sys in memory: the mouse acceleration gates, the sensitivity factor and the WM_INPUT delta writeback

<img width="1920" height="1032" alt="image" src="https://github.com/user-attachments/assets/650fda5f-0dc3-46d2-8015-bb88becafdfc" />

![GitHub Release Downloads](https://img.shields.io/github/downloads/southtowne/AccelFix/total)

# Usage
Simply follow the quick and easy steps below ↓

1. Download [AccelFix.exe](https://github.com/southtowne/AccelFix/releases/download/v1/AccelFix.exe).
2. Right-click AccelFix.exe -> Run as administrator.

# Optional startup
Run `AccelFix.exe -startup` once to run it at logon (copies AccelFix.exe to `C:\Windows\AccelFix` and creates the Run entry `AccelFix`). Run `AccelFix.exe -remove-startup` to remove it.

# Optional Build instructions:

1. Prerequisites: Windows 10/11 x64, Visual Studio 2019 or 2022 with the "Desktop development with C++" workload (MSVC toolset, Windows 10/11 SDK).
2. Build: open a Command Prompt in this folder and run build.cmd
3. Output: the exe lands at AccelFix.exe in this folder.
4. Right-click AccelFix.exe -> Run as administrator.
