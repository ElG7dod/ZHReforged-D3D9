#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string>

int WINAPI wWinMain(HINSTANCE, HINSTANCE, LPWSTR lpCmdLine, int) {
    // Get directory of this wrapper executable
    wchar_t exeDir[MAX_PATH] = {};
    DWORD len = GetModuleFileNameW(nullptr, exeDir, MAX_PATH);
    if (len == 0 || len >= MAX_PATH) return 1;

    std::wstring dir(exeDir);
    size_t slash = dir.find_last_of(L"\\/");
    if (slash != std::wstring::npos) dir.resize(slash + 1);

    std::wstring gameExe = dir + L"generals.exe";
    std::wstring args = lpCmdLine ? lpCmdLine : L"";

    // Build command line: always include -d3d9, forward all other args (e.g. -mod)
    std::wstring cmdLine = L"\"" + gameExe + L"\"";
    if (args.find(L"-d3d9") == std::wstring::npos) {
        cmdLine += L" -d3d9";
    }
    if (!args.empty()) {
        cmdLine += L" " + args;
    }

    STARTUPINFOW si = {};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi = {};

    // CreateProcessW requires a mutable buffer for lpCommandLine
    std::wstring mutableCmd = cmdLine;
    if (!CreateProcessW(
            gameExe.c_str(),
            &mutableCmd[0],
            nullptr, nullptr, FALSE, 0, nullptr,
            dir.c_str(),
            &si, &pi)) {
        MessageBoxW(nullptr, L"Could not launch generals.exe.\nPlace ZHReforged-D3D9.exe in the same folder as generals.exe.",
                    L"ZHReforged-D3D9", MB_ICONERROR);
        return 1;
    }

    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return 0;
}
