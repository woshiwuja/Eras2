//
// Created by federico on 30/11/25.
//

#ifndef ERAS2_INPUT_H
#define ERAS2_INPUT_H


#include "flecs.h"
#include <raylib.h>

inline void InputSystem(flecs::iter &it) {
    if (IsKeyPressed(KEY_ESCAPE) && IsCursorHidden()) {
        EnableCursor();
    } else if (IsKeyPressed(KEY_ESCAPE) && !IsCursorHidden()) {
        DisableCursor();
    }
}

struct input {
    input(flecs::world &ecs) {
        ecs.system("InputSystem").kind(flecs::OnUpdate).run(InputSystem);
    }
};


#endif //ERAS2_INPUT_H
