//
// Created by federico on 28/11/25.
//

#ifndef ERAS2_CHARACTER_H
#define ERAS2_CHARACTER_H
#include "movement.h"
#include "commons.h"
#include <raymath.h>

struct Player {
};

struct Weapon {
};

inline flecs::entity PlayerPrefab;
inline flecs::entity WeaponPrefab;

struct player {
    player(flecs::world &ecs) {
        ecs.component<Player>();
        ecs.component<Weapon>();

        PlayerPrefab = ecs.prefab("PlayerPrefab")
                .set<WorldPosition>({5.0, 1.0, 5.0})
                .set<Scale>({1.0f, 1.0f, 1.0f})
                .set<RotationAxis>({0.0f, -1.0f, 0.0f})
                .set<Rotation>(0.0f)
                .set<Color>(WHITE)
                .add<Drawable>()
                .add<Movable>()
                .add<Player>()
                //.set<ModelPath>({"resources/models/player.glb"})
                .set<Velocity>({0.0, 0.0, 0.0})
                .set<Direction>({0.0, 0.0, 0.0})
                .set<Input>({})
                .add<Grounded>();


        WeaponPrefab = ecs.prefab("WeaponPrefab")
                .add<Drawable>()
                .add<Movable>()
                .set<Color>(WHITE)
                .set<LocalPosition>({0.5, 1.0, 0.3})
                .set<WorldPosition>({0.0, 0.0, 0.0})
                .set<Scale>({0.3f, 0.3f, 0.3f})
                .set<Rotation>({90.0})
                .set<RotationAxis>({0.0f, -1.0f, 0.0f})
                .set<ModelPath>({
                    "resources/models/sniper.glb"
                });

        // Sistema di input
        ecs.system<Input>("InputSystem")
                .with<Player>()
                .kind(flecs::OnUpdate)
                .each([](Input &input) {
                    input.side = 0;
                    input.forward = 0;
                    input.jumpPressed = false;
                    input.crouchHold = false;

                    if (IsKeyDown(KEY_W)) input.forward = 1;
                    if (IsKeyDown(KEY_S)) input.forward = -1;
                    if (IsKeyDown(KEY_A)) input.side = -1;
                    if (IsKeyDown(KEY_D)) input.side = 1;
                    if (IsKeyPressed(KEY_SPACE)) input.jumpPressed = true;
                    if (IsKeyDown(KEY_LEFT_CONTROL)) input.crouchHold = true;
                });

        // Sistema Controller
        ecs.system<WorldPosition, Velocity, Direction, const Input, const Rotation>("Controller")
                .with<Player>()
                .with<Movable>()
                .kind(flecs::OnUpdate)
                .each([](flecs::entity e, WorldPosition &pos, Velocity &vel, Direction &dir,
                         const Input &input, const Rotation &rot) {
                    auto world = e.world();

                    auto gravity = world.get<Gravity>();
                    auto maxSpeed = world.get<MaxSpeed>();
                    auto crouchSpeed = world.get<CrouchSpeed>();
                    auto jumpForce = world.get<JumpForce>();
                    auto maxAccel = world.get<MaxAccel>();
                    auto friction = world.get<Friction>();
                    auto airDrag = world.get<AirDrag>();
                    auto control = world.get<Control>();
                    auto normalizeInput = world.get<NormalizeInput>();

                    // Converti input in Vector2
                    Vector2 inputVec = {(float) input.side, (float) -input.forward};

                    // Normalizza input diagonale se richiesto
                    if (normalizeInput.value != 0.0f) {
                        if ((input.side != 0) && (input.forward != 0)) {
                            inputVec = Vector2Normalize(inputVec);
                        }
                    }

                    float delta = GetFrameTime();

                    // Gravità
                    bool isGrounded = e.has<Grounded>();
                    if (!isGrounded) {
                        vel.y -= gravity.value * delta;
                    }

                    // Jump
                    if (isGrounded && input.jumpPressed) {
                        vel.y = jumpForce.value;
                        e.remove<Grounded>();
                    }

                    float rotRad = rot * DEG2RAD;
                    Vector3 front = {sinf(rotRad), 0.0f, cosf(rotRad)};
                    Vector3 right = {cosf(-rotRad), 0.0f, sinf(-rotRad)};

                    Vector3 desiredDir = {
                        inputVec.x * right.x + inputVec.y * front.x,
                        0.0f,
                        inputVec.x * right.z + inputVec.y * front.z
                    };

                    // Interpola direzione
                    dir.value = Vector3Lerp(dir.value, desiredDir, control.value * delta);

                    // Decellerazione
                    float decel = (isGrounded ? friction.value : airDrag.value);
                    Vector3 hvel = {vel.x * decel, 0.0f, vel.z * decel};
                    float hvelLength = Vector3Length(hvel);

                    if (hvelLength < (maxSpeed.value * 0.01f)) {
                        hvel = {0.0f, 0.0f, 0.0f};
                    }

                    // Strafing
                    float speed = Vector3DotProduct(hvel, dir.value);
                    float targetSpeed = (input.crouchHold ? crouchSpeed.value : maxSpeed.value);
                    float accel = Clamp(targetSpeed - speed, 0.0f, maxAccel.value * delta);

                    hvel.x += dir.value.x * accel;
                    hvel.z += dir.value.z * accel;
                    vel.x = hvel.x;
                    vel.z = hvel.z;

                    // Aggiorna posizione
                    pos.x += vel.x * delta;
                    pos.y += vel.y * delta;
                    pos.z += vel.z * delta;

                    // Collisione col pavimento
                    if (pos.y <= 0.0f) {
                        pos.y = 0.0f;
                        vel.y = 0.0f;
                        e.add<Grounded>();
                    }
                });
        ecs.system<WorldPosition>("Position Gui")
                .kind(GuiPhase)
                .each(
                    [](WorldPosition &pos) {
                        ImGui::Text("x: %f, y: %f, z: %f", pos.x, pos.y, pos.z);
                    });

        ecs.system<LocalPosition, WorldPosition, const WorldPosition>()
                .kind(flecs::OnUpdate)
                .term_at(2).parent().cascade() // Parent's WorldPosition
                .each([](flecs::entity e, LocalPosition &local, WorldPosition &world,
                         const WorldPosition &parent_world) {
                    // Compute world position from parent + local offset
                    world.x = parent_world.x + local.x;
                    world.y = parent_world.y + local.y;
                    world.z = parent_world.z + local.z;
                });
    }
};

#endif //ERAS2_CHARACTER_H
