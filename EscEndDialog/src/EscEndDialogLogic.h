// SPDX-License-Identifier: GPL-3.0-or-later
// What ESC does in a dialogue menu. No engine here, so tests can cover it.
#pragma once

#include <string>
#include <vector>

namespace escenddialog {

enum class Action {
    PassKey,    // the game handles ESC as usual
    Highlight,  // select the row and swallow ESC
    Choose      // select the row and confirm it
};

enum class Why { GameExit, End, Back, NoExit, RowMismatch };

struct Menu {
    std::vector<std::string> texts;  // entries in screen order
    int rows = 0;                    // rows the menu view really has
    bool infoMode = false;           // main list of topics, not a script submenu
    int indexBye = -1;               // row of the engine's own exit entry
    std::string endText;             // the game's DIALOG_ENDE string
    std::string backText;            // the game's DIALOG_BACK string
    bool escInSubmenu = true;        // false: "Back" is only highlighted
};

struct Decision {
    Action action;
    int row;
    Why why;
};

// "End" wins over "Back" wherever it stands.
inline Decision Decide(const Menu& menu) {
    const int count = static_cast<int>(menu.texts.size());
    // with nothing to talk about, the game adds an entry that is not in texts
    if (count == 0 && menu.infoMode && menu.rows == 1 && menu.indexBye == 0)
        return {Action::Choose, 0, Why::GameExit};
    if (count != menu.rows)
        return {Action::PassKey, -1, Why::RowMismatch};

    int back = -1;
    for (int i = 0; i < count; ++i) {
        if (!menu.endText.empty() && menu.texts[i] == menu.endText)
            return {Action::Choose, i, Why::End};
        if (back < 0 && !menu.backText.empty() && menu.texts[i] == menu.backText)
            back = i;
    }
    if (back < 0)
        return {Action::PassKey, -1, Why::NoExit};
    return {menu.escInSubmenu ? Action::Choose : Action::Highlight, back, Why::Back};
}

}
