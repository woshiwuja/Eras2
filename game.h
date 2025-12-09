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
#include "txtedit.h"
#include "steam/steam_api.h"
#include "steam/steam_gameserver.h"
#include "server.h"

class World {
public:
    flecs::world ecs;

    World() {
        ecs.import<flecs::stats>();
        ecs.set<flecs::Rest>({});
        ecs.import<pipelines>();
        ecs.import<server>();
        ecs.import<commons>();
        ecs.import<cube>();
        ecs.import<player>();
        ecs.import<mesh>();
        ecs.import<model>();
        ecs.import<movement>();
        ecs.import<cube>();
        ecs.import<camera>();
        ecs.import<gui>();
        ecs.import<txtedit>();
        ecs.import<input>();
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
        SteamAPI_Init();
        flecs::entity p = world.ecs.entity("Player").is_a(PlayerPrefab);
        world.ecs.entity("FPSCamera").is_a(FPSCamera).child_of(p);
        world.ecs.entity("Weapon").is_a(WeaponPrefab).child_of(p);
        //world.ecs.entity("Server").set<GameServer>(
        //    {
        //        INADDR_ANY,
        //        6900,
        //        6901,
        //        eServerModeAuthentication,
        //        "1.0.0.0"
        //    });
        world.ecs.entity().add<TextEditor>().set<TextEditor::LanguageDefinition>(TextEditor::LanguageDefinition::Lua());
        world.ecs.entity().add<Cube>()
                .set<Scale>({1.0, 10.0, 1.0})
                .add<Drawable>()
                .set<Color>(RED)
                .set<WorldPosition>({0.0, 0.0, 1.0});
    }

    void GameLoop() const {
        while (!WindowShouldClose()) {
            world.ecs.progress();
        }
        rlImGuiShutdown();
    };

    ~Game() {
        CloseWindow();
        SteamAPI_Shutdown();
    };
};

#endif //ERAS2_GAME_H
