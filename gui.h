//
// Created by federico on 25/11/25.
//

#ifndef ERAS2_GUI_H
#define ERAS2_GUI_H

#include <flecs.h>
#include "rlImGui/rlImGui.h"
#include <imgui.h>
#include "commons.h"
#include "model.h"
#include "player.h"

struct gui {
    explicit gui(const flecs::world &ecs) {
        ecs.system("GuiBegin")
                .kind(GuiBegin)
                .run([](const flecs::iter &it) {
                    rlImGuiBegin();
                });
        ecs.system("GuiLoop")
                .kind(GuiPhase)
                .run([](const flecs::iter &it) {
                    const auto world = it.world();
                    ImGui::ShowDemoWindow();
                });
        ecs.system("GuiEnd")
                .kind(GuiEnd)
                .run([](const flecs::iter &it) {
                    rlImGuiEnd();
                });
        ecs.system("GuiShutdown").kind(flecs::OnStore).run([](const flecs::iter &it) {
            //rlImGuiShutdown();
        });
    }
};

#endif //ERAS2_GUI_H#endif //ERAS2_GUI_H
