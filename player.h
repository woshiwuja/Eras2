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

inline Vector3 RotateAroundAxis(const Vector3 &v, const RotationAxis &axis, float angle) {
    float cosA = cos(angle);
    float sinA = sin(angle);
    // Rodrigues' rotation formula
    Vector3 term1 = Vector3Scale(v, cosA);
    Vector3 term2 = Vector3Scale(Vector3CrossProduct(Vector3{axis.x, axis.y, axis.z}, v), sinA);
    Vector3 term3 = Vector3Scale(Vector3{axis.x, axis.y, axis.z},
                                 Vector3DotProduct(Vector3{axis.x, axis.y, axis.z}, v) * (1.0f - cosA));

    return Vector3Add(Vector3Add(term1, term2), term3);
}

struct player {
    player(flecs::world &ecs) {
        ecs.component<Player>();
        ecs.component<Weapon>();

        PlayerPrefab = ecs.prefab("PlayerPrefab")
                .set<WorldPosition>({5.0, 1.0, 5.0})
                .set<Scale>({1.0f, 1.0f, 1.0f})
                .set<RotationAxis>({0.0f, 0.0f, 0.0f})
                .set<Rotation>({
                    90.0f
                })
                .set<Color>(GREEN)
                .add<Drawable>()
                .add<Movable>()
                .add<Player>()
                .set<ModelPath>({"resources/models/bat_black/bat_black.obj"})
                .set<Velocity>({0.0, 0.0, 0.0})
                .set<Direction>({0.0, 0.0, 0.0})
                .set<Input>({})
                .add<Grounded>();


        WeaponPrefab = ecs.prefab("WeaponPrefab")
                .add<Drawable>()
                .add<Movable>()
                .set<Color>(WHITE)
                .set<LocalPosition>({0.7, 1.0, 0.5})
                .set<WorldPosition>({0.0, 1.0, 0.0})
                .set<Scale>({0.3f, 0.3f, 0.3f})
                .set<RotationAxis>({0.0f, -1.0f, 0.0f})
                .set<Rotation>({
                    -90.0f
                })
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
                    if (IsKeyDown(KEY_SPACE)) input.jumpPressed = true;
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
                    if (input.jumpPressed) {
                        vel.y = jumpForce.value;
                        e.remove<Grounded>();
                    }

                    float rotRad = rot.value * DEG2RAD;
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
        ecs.system<WorldPosition, Rotation, RotationAxis>("Position Gui")
                .kind(GuiPhase)
                .each(
                    [](WorldPosition &pos, Rotation &r, RotationAxis &rot) {
                        ImGui::Text("x: %f, y: %f, z: %f", pos.x, pos.y, pos.z);
                        ImGui::Text("rotation %f", r.value);
                        ImGui::Text("axis x: %f, axis y: %f, axis z: %f", rot.x, rot.y, rot.z);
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
        ecs.system<WorldPosition, Rotation, RotationAxis, LocalPosition, LocalRotation>("UpdateWeaponPosition")
                .with<Player>().up(flecs::ChildOf)
                .kind(flecs::OnUpdate)
                .each([](flecs::entity e, WorldPosition &worldPosition, Rotation &rot, RotationAxis &axis,
                         const LocalPosition &localPosition, const LocalRotation &localRotation) {
                    auto parent = e.parent();
                    const WorldPosition *parentWorldPosition = &parent.get<WorldPosition>();
                    const Rotation *parentRot = &parent.get<Rotation>();
                    const RotationAxis *parentAxis = &parent.get<RotationAxis>();
                    if (parentWorldPosition && parentRot && parentAxis) {
                        // Rotate the local offset by parent's rotation
                        Vector3 rotatedOffset = RotateAroundAxis(
                            Vector3{localPosition.x, localPosition.y, localPosition.z},
                            *parentAxis,
                            parentRot->value);
                        Vector3 parentPos = Vector3{
                            parentWorldPosition->x, parentWorldPosition->y, parentWorldPosition->z
                        };
                        Vector3 newWorldPos = Vector3Add(parentPos, rotatedOffset);
                        worldPosition = {newWorldPos.x, newWorldPos.y, newWorldPos.z};
                        rot.value = parentRot->value + localRotation.value;
                        axis = *parentAxis;
                    }
                });
    }
};

#endif //ERAS2_CHARACTER_H
