// C++17, Dear ImGui 1.91.9b. Restored layout for Magic libPUBGM.so, ca3bdd0d.
#pragma once
#include "imgui.h"
#include <array>
struct MagicMenu {
    ImFont *font=nullptr;
    int tab=0, language=2;
    std::array<float,55> data{}, anim{};
    ImVec2 pos{};
    bool positioned=false;
    double savedUntil=0;
    bool requestSave=false,requestFps=false;
    MagicMenu();
    void draw();
};
