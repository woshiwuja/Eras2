//
// Created by federico on 01/12/25.
//

#ifndef ERAS2_SERVER_H
#define ERAS2_SERVER_H
#include <netinet/in.h>

#include "steam/steam_api.h"
#include "steam/steam_gameserver.h"
#include "flecs.h"
#include "gui.h"
#include "pipelines.h"

struct ServerRunning {
};

struct GameServer {
    uint32 address = INADDR_ANY;
    uint16 port;
    uint16 query_port;
    EServerMode server_mode;
    std::string version;
};

struct server {
    server(flecs::world &ecs) {
        ecs.component<GameServer>("GameServer");
        ecs.system<GameServer>("StartServer").kind(flecs::OnStart).each([](flecs::entity e, GameServer &g) {
            SteamGameServer_Init(g.address, g.port, g.query_port, g.server_mode, g.version.c_str());
            e.add<ServerRunning>();
        });

        ecs.system<GameServer>("ServerGui").with<ServerRunning>()
                .kind(GuiPhase)
                .each([ecs](flecs::entity e, GameServer &g) {
                    ImGui::Text("%d:%d, %d, %d", g.address, g.port, g.query_port, g.server_mode);
                    ImGui::Text("Secure? %d", SteamGameServer()->BSecure());
                    ImGui::Text("Player name %s", SteamFriends()->GetPersonaName());
                    ImGui::Text("Current App ID: %d", SteamUtils()->GetAppID());
                    ImGui::Text("Public IP %lld", SteamGameServer()->GetPublicIP());
                    ImGui::Text("Steam ID: %lld", SteamGameServer()->GetSteamID());
                    if (ImGui::Button("Spawn Bot")) {
                        ecs.entity("weapon").is_a(WeaponPrefab).set<ModelPath>({"resources/models/player.glb"});
                        //SteamGameServer()->CreateUnauthenticatedUserConnection();
                    }
                });
    }
};

#endif //ERAS2_SERVER_H
