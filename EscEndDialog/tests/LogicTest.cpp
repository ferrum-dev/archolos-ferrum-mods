// SPDX-License-Identifier: GPL-3.0-or-later
#include <cstdio>

#include "../src/EscEndDialogLogic.h"

using namespace escenddialog;

static int checks = 0, fails = 0;

static void Check(const char* name, const Menu& menu, Action action, int row, Why why) {
    ++checks;
    const Decision got = Decide(menu);
    if (got.action != action || got.row != row || got.why != why) {
        ++fails;
        std::printf("FAIL %s: action %d row %d why %d, expected action %d row %d why %d\n", name,
                    static_cast<int>(got.action), got.row, static_cast<int>(got.why),
                    static_cast<int>(action), row, static_cast<int>(why));
    }
}

static Menu List(std::vector<std::string> texts) {
    Menu menu;
    menu.rows = static_cast<int>(texts.size());
    menu.texts = std::move(texts);
    menu.infoMode = true;
    menu.endText = "END";
    menu.backText = "BACK";
    return menu;
}

int main() {
    Check("main menu", List({"Hello", "Trade", "END"}), Action::Choose, 2, Why::End);
    Check("exit first", List({"END", "Hello"}), Action::Choose, 0, Why::End);
    Check("submenu", List({"BACK", "Teach me"}), Action::Choose, 0, Why::Back);
    Check("end wins over back", List({"BACK", "END"}), Action::Choose, 1, Why::End);
    Check("first back", List({"a", "BACK", "BACK"}), Action::Choose, 1, Why::Back);
    Check("no exit entry", List({"Yes", "No"}), Action::PassKey, -1, Why::NoExit);
    Check("exact match only", List({"Farewell. (END)", "END "}), Action::PassKey, -1, Why::NoExit);

    Menu menu = List({"BACK", "Teach me"});
    menu.escInSubmenu = false;
    Check("submenu off: highlight, ESC swallowed", menu, Action::Highlight, 0, Why::Back);

    menu = List({"Teach me", "END"});
    menu.escInSubmenu = false;
    Check("submenu off does not touch End", menu, Action::Choose, 1, Why::End);

    menu = List({"", "a"});
    menu.endText = menu.backText = "";
    Check("missing script strings", menu, Action::PassKey, -1, Why::NoExit);

    menu = List({});
    menu.rows = 1;
    menu.indexBye = 0;
    Check("game's own exit entry", menu, Action::Choose, 0, Why::GameExit);
    menu.infoMode = false;
    Check("empty submenu is not the game's exit", menu, Action::PassKey, -1, Why::RowMismatch);

    menu = List({"END"});
    menu.rows = 2;
    Check("view has another row count", menu, Action::PassKey, -1, Why::RowMismatch);

    std::printf("%d checks, %d FAIL\n", checks, fails);
    return fails ? 1 : 0;
}
