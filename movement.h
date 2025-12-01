//
// Created by federico on 28/11/25.
//
#ifndef ERAS2_MOVEMENT_H
#define ERAS2_MOVEMENT_H
#include "flecs.h"

struct Gravity {
    float value;
};

struct MaxSpeed {
    float value;
};

struct Grounded {
};

struct CrouchSpeed {
    float value;
};

struct JumpForce {
    float value;
};

struct MaxAccel {
    float value;
};

struct Friction {
    float value;
};

struct AirDrag {
    float value;
};

struct Control {
    float value;
};

struct CrouchHeight {
    float value;
};

struct StandHeight {
    float value;
};

struct BottomHeight {
    float value;
};

struct NormalizeInput {
    float value;
};

struct Direction {
    Vector3 value;
};

struct Movable {
};

struct Input {
    char side = 0;
    char forward = 0;
    bool jumpPressed = false;
    bool crouchHold = false;
};

struct movement {
    movement(flecs::world &ecs) {
        ecs.component<Gravity>().add(flecs::Singleton);
        ecs.component<MaxSpeed>().add(flecs::Singleton);
        ecs.component<CrouchSpeed>().add(flecs::Singleton);
        ecs.component<JumpForce>().add(flecs::Singleton);
        ecs.component<MaxAccel>().add(flecs::Singleton);
        ecs.component<Friction>().add(flecs::Singleton);
        ecs.component<AirDrag>().add(flecs::Singleton);
        ecs.component<Control>().add(flecs::Singleton);
        ecs.component<CrouchHeight>().add(flecs::Singleton);
        ecs.component<StandHeight>().add(flecs::Singleton);
        ecs.component<BottomHeight>().add(flecs::Singleton);
        ecs.component<NormalizeInput>().add(flecs::Singleton);
        ecs.component<Direction>();
        ecs.component<Input>();
        ecs.component<Movable>();
        ecs.component<Grounded>();
        ecs.set<Gravity>({32.0});
        ecs.set<MaxSpeed>({20.0});
        ecs.set<CrouchSpeed>({5.0});
        ecs.set<JumpForce>({12.0});
        ecs.set<MaxAccel>({150.0});
        ecs.set<Friction>({0.8});
        ecs.set<AirDrag>({0.9});
        ecs.set<Control>({15.0});
        ecs.set<CrouchHeight>({0.0});
        ecs.set<StandHeight>({1.0});
        ecs.set<BottomHeight>({0.5});
        ecs.set<NormalizeInput>({0.0});
    }
};


#endif //ERAS2_MOVEMENT_H
