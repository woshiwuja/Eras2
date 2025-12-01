//
// Created by federico on 25/11/25.
//

#ifndef ERAS2_GAME_H
#define ERAS2_GAME_H
#include <raylib.h>
#include "rlImGui/rlImGui.h"
#include  "flecs/distr/flecs.h"
#include "gui.h"
#include "cube.h"
#include "model.h"
#include "movement.h"
#include "player.h"
#include "camera.h"
#include "input.h"
#include "pipelines.h"

class World {
public:
    flecs::world ecs;

    World() {
        ecs.import<flecs::stats>();
        ecs.set<flecs::Rest>({});
        ecs.import<pipelines>();
        ecs.import<commons>();
        ecs.import<player>();
        ecs.import<model>();
        ecs.import<movement>();
        ecs.import<cube>();
        ecs.import<camera>();
        ecs.import<gui>();
        //ecs.import<input>();
    }
};

class Game {
private:
    int width = 1920;
    int height = 1080;
    std::string title = "Eras";

public:
    World world;

    Game(
    ) {
        InitWindow(width, height, title.c_str());
        SetTargetFPS(144);
        SetExitKey(KEY_END);
        rlImGuiSetup(true);
        ToggleFullscreen();
        SetMouseCursor(MOUSE_CURSOR_CROSSHAIR);
        const flecs::entity p = world.ecs.entity("Player").is_a(PlayerPrefab);
        world.ecs.entity("FPSCamera").is_a(FPSCamera).child_of(p);
        world.ecs.entity("Weapon").is_a(WeaponPrefab).child_of(p);
    }

    void GameLoop() const {
        while (!WindowShouldClose()) {
            world.ecs.progress();
        }
        rlImGuiShutdown();
    };

    ~Game() {
        CloseWindow();
    };
};

#endif //ERAS2_GAME_H
