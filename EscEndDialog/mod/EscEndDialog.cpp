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
#include "Version.h"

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

// What to do with this ESC press.
escenddialog::Decision Inspect(zCViewDialogChoice* view) {
    using escenddialog::Why;
    const escenddialog::Decision pass{escenddialog::Action::PassKey, -1, Why::NoExit};
    if (!ogame || !parser || !zoptions || !GetSettings().enabled)
        return pass;
    oCInformationManager& manager = oCInformationManager::GetInformationManager();
    if (view != manager.DlgChoice || !manager.IsWaitingForSelection)
        return pass;

    escenddialog::Menu menu;
    if (!CollectTexts(manager, menu.texts))
        return pass;
    menu.rows = view->Choices;
    menu.infoMode = manager.Mode == oCInformationManager::INFO_MGR_MODE_INFO;
    menu.indexBye = manager.IndexBye;
    menu.endText = ScriptString("DIALOG_ENDE");
    menu.backText = ScriptString("DIALOG_BACK");
    menu.escInSubmenu = GetSettings().escInSubmenu;

    const escenddialog::Decision decision = escenddialog::Decide(menu);
    static const char* const why[] = {"the game's own exit", "End", "Back", "no exit entry",
                                      "row count differs"};
    Log("ESC: mode %d, %d rows: %s, row %d, action %d", static_cast<int>(manager.Mode), menu.rows,
        why[static_cast<int>(decision.why)], decision.row, static_cast<int>(decision.action));
    return decision;
}

int __fastcall HandleEvent(void* input, void* edx, int key);

// Union may load us into another engine: then there is nothing to hook.
auto handleEvent = Union::CreateHook(
    GetGameVersion() == Engine_G2A ? reinterpret_cast<void*>(HandleEventAddress) : nullptr,
    &HandleEvent, Union::HookType::Hook_Detours);

// Start a fresh log on every run, so it shows whether this DLL was loaded.
const bool announced = [] {
    Log(GetGameVersion() == Engine_G2A ? "EscEndDialog " MOD_VERSION ": Gothic II NotR 2.6, hooking the dialogue menu"
                                       : "EscEndDialog " MOD_VERSION ": another engine, nothing hooked");
    return true;
}();

int __fastcall HandleEvent(void* input, void* edx, int key) {
    if (key != KEY_ESCAPE || !input)
        return handleEvent(input, edx, key);

    auto* view = reinterpret_cast<zCViewDialogChoice*>(static_cast<char*>(input) - InputBaseOffset);
    const escenddialog::Decision decision = Inspect(view);
    if (decision.action == escenddialog::Action::PassKey)
        return handleEvent(input, edx, key);

    view->ChoiceSelected = decision.row;
    view->HighlightSelected();
    if (decision.action == escenddialog::Action::Highlight)
        return 1;
    const int handled = handleEvent(input, edx, KEY_RETURN);
    Log(view->IsDone ? "ESC: accepted" : "ESC: the menu ignored Enter, press ESC again");
    if (zinput)
        zinput->ClearKeyBuffer();
    return handled;
}
}
