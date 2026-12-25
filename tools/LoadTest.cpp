// SPDX-License-Identifier: GPL-3.0-or-later
// Loads a mod DLL outside the game. Catches missing imports and crashes in its start-up code.
#include <windows.h>

#include <cstdio>

int main(int argc, char** argv) {
    if (argc != 2)
        return 2;
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    if (!LoadLibraryA(argv[1])) {
        std::printf("FAIL: cannot load %s, error %lu\n", argv[1], GetLastError());
        return 1;
    }
    std::printf("loaded %s\n", argv[1]);
    return 0;
}
