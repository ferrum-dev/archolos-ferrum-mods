// SPDX-License-Identifier: GPL-3.0-or-later
// Which menu entry does ESC choose? No engine here, so tests can cover it.
#pragma once

#include <string>
#include <vector>

namespace escenddialog {

enum class Kind { None, End, Back };

struct Choice {
    int row;  // -1: the menu has no exit entry
    Kind kind;
};

// texts: menu entries in screen order. endText / backText: the game's DIALOG_ENDE and
// DIALOG_BACK strings. "End" wins over "Back" wherever it stands.
inline Choice FindExit(const std::vector<std::string>& texts, const std::string& endText,
                       const std::string& backText) {
    Choice back{-1, Kind::None};
    for (int i = 0; i < static_cast<int>(texts.size()); ++i) {
        if (!endText.empty() && texts[i] == endText)
            return {i, Kind::End};
        if (back.row < 0 && !backText.empty() && texts[i] == backText)
            back = {i, Kind::Back};
    }
    return back;
}

}
