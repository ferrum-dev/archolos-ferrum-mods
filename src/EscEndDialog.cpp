// SPDX-License-Identifier: GPL-3.0-or-later
// EscEndDialog for Gothic II NotR 2.6 (The Chronicles of Myrtana: Archolos), Union plugin.
//
// ESC in the dialogue choice menu selects the exit entry and then hands the game an Enter key,
// so the entry runs through the game's own path (its script, AI_StopProcessInfos and all).
#include <cstdarg>
#include <cstdio>
#include <string>
#include <vector>

#include <Union/Hook.h>
#include <ZenGin/zGothicAPI.h>

#include "EscEndDialogLogic.h"

namespace {
using namespace Gothic_II_Addon;

// zCViewDialogChoice::HandleEvent is a method of its second base class (zCInputCallback),
// so "this" points 0xEC bytes into the view. Read from the code at 0x0068EBA0.
constexpr unsigned HandleEventAddress = 0x0068EBA0;
constexpr unsigned InputBaseOffset = 0xEC;

void Log(const char* format, ...) {
    static std::FILE* file = [] {
        char path[MAX_PATH]{};
        GetModuleFileNameA(nullptr, path, MAX_PATH);  // ...\System\Gothic2.exe
        std::string log(path);
        log.erase(log.find_last_of('\\') + 1);
        return std::fopen((log + "EscEndDialog.log").c_str(), "w");
    }();
    if (!file)
        return;
    va_list args;
    va_start(args, format);
    std::vfprintf(file, format, args);
    va_end(args);
    std::fputc('\n', file);
    std::fflush(file);
}

struct Settings {
    bool enabled;
    bool escInSubmenu;
};

const Settings& GetSettings() {
    static const Settings settings = [] {
        Settings s{zoptions->ReadBool("ESCENDDIALOG", "Enabled", 1) != 0,
                   zoptions->ReadBool("ESCENDDIALOG", "EscInSubmenu", 1) != 0};
        Log("settings: Enabled=%d EscInSubmenu=%d", s.enabled, s.escInSubmenu);
        return s;
    }();
    return settings;
}

std::string ScriptString(const char* name) {
    zCPar_Symbol* symbol = parser->GetSymbol(zSTRING(name));
    if (!symbol || symbol->type != zPAR_TYPE_STRING || !symbol->stringdata)
        return {};
    return symbol->stringdata->ToChar();
}

// The entries of the current menu in the order the game added them to the view.
bool CollectTexts(oCInformationManager& manager, std::vector<std::string>& texts) {
    if (manager.Mode == oCInformationManager::INFO_MGR_MODE_INFO) {
        oCInfoManager* infos = ogame->GetInfoManager();
        if (!infos)
            return false;
        // same calls and argument order as oCInformationManager::CollectInfos
        const int count = infos->GetInfoCountUnimportant(manager.Player, manager.Npc);
        for (int i = 0; i < count; ++i)
            if (oCInfo* info = infos->GetInfoUnimportant(manager.Player, manager.Npc, i))
                texts.emplace_back(info->GetText().ToChar());
        return true;
    }
    if (manager.Mode == oCInformationManager::INFO_MGR_MODE_CHOICE && manager.Info) {
        for (auto* node = manager.Info->listChoices.next; node; node = node->next)
            texts.emplace_back(node->data ? node->data->Text.ToChar() : "");
        return true;
    }
    return false;
}

// Row to confirm for this ESC press, or -1 to leave the key to the game.
int ExitRow(zCViewDialogChoice* view) {
    if (!ogame || !parser || !zoptions || !GetSettings().enabled)
        return -1;
    oCInformationManager& manager = oCInformationManager::GetInformationManager();
    if (view != manager.DlgChoice || !manager.IsWaitingForSelection)
        return -1;

    std::vector<std::string> texts;
    if (!CollectTexts(manager, texts))
        return -1;

    // With nothing to talk about, the game adds its own "End" entry at IndexBye.
    if (texts.empty() && manager.Mode == oCInformationManager::INFO_MGR_MODE_INFO &&
        view->Choices == 1 && manager.IndexBye == 0) {
        Log("ESC: executing the game's own exit entry");
        return 0;
    }
    if (static_cast<int>(texts.size()) != view->Choices) {
        Log("ESC: menu has %d rows, expected %d - nothing done", view->Choices,
            static_cast<int>(texts.size()));
        return -1;
    }

    const escenddialog::Choice exit =
        escenddialog::FindExit(texts, ScriptString("DIALOG_ENDE"), ScriptString("DIALOG_BACK"));
    if (exit.row < 0) {
        Log("ESC: no exit entry among %d rows (mode %d)", view->Choices, static_cast<int>(manager.Mode));
        return -1;
    }
    if (exit.kind == escenddialog::Kind::Back && !GetSettings().escInSubmenu) {
        view->ChoiceSelected = exit.row;
        view->HighlightSelected();
        Log("ESC: row %d is Back, EscInSubmenu=0 - only highlighted", exit.row);
        return -1;
    }
    Log("ESC: executing row %d (%s, mode %d)", exit.row,
        exit.kind == escenddialog::Kind::End ? "End" : "Back", static_cast<int>(manager.Mode));
    return exit.row;
}

int __fastcall HandleEvent(void* input, void* edx, int key);

// Union may load us into another engine: then there is nothing to hook.
auto handleEvent = Union::CreateHook(
    GetGameVersion() == Engine_G2A ? reinterpret_cast<void*>(HandleEventAddress) : nullptr,
    &HandleEvent, Union::HookType::Hook_Detours);

int __fastcall HandleEvent(void* input, void* edx, int key) {
    if (key != KEY_ESCAPE || !input)
        return handleEvent(input, edx, key);

    auto* view = reinterpret_cast<zCViewDialogChoice*>(static_cast<char*>(input) - InputBaseOffset);
    const int row = ExitRow(view);
    if (row < 0)
        return handleEvent(input, edx, key);

    view->ChoiceSelected = row;
    view->HighlightSelected();
    const int handled = handleEvent(input, edx, KEY_RETURN);
    if (zinput)
        zinput->ClearKeyBuffer();
    return handled;
}
}
