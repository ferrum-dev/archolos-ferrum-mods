// SPDX-License-Identifier: GPL-3.0-or-later
#include <cstdio>

#include "../src/EscEndDialogLogic.h"

using escenddialog::FindExit;
using escenddialog::Kind;

static int checks = 0, fails = 0;

static void Check(const char* name, const std::vector<std::string>& texts, int row, Kind kind,
                  const std::string& end = "END", const std::string& back = "BACK") {
    ++checks;
    const auto got = FindExit(texts, end, back);
    if (got.row != row || got.kind != kind) {
        ++fails;
        std::printf("FAIL %s: row %d, expected %d\n", name, got.row, row);
    }
}

int main() {
    Check("main menu", {"Hello", "Trade", "END"}, 2, Kind::End);
    Check("exit first", {"END", "Hello"}, 0, Kind::End);
    Check("submenu", {"BACK", "Teach me"}, 0, Kind::Back);
    Check("end wins over back", {"BACK", "END"}, 1, Kind::End);
    Check("first back", {"a", "BACK", "BACK"}, 1, Kind::Back);
    Check("no exit entry", {"Yes", "No"}, -1, Kind::None);
    Check("empty menu", {}, -1, Kind::None);
    Check("exact match only", {"Farewell. (END)", "END "}, -1, Kind::None);
    Check("missing script strings", {"", "a"}, -1, Kind::None, "", "");
    std::printf("%d checks, %d FAIL\n", checks, fails);
    return fails ? 1 : 0;
}
