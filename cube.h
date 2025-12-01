//
// Created by federico on 26/11/25.
//

#ifndef ERAS2_CUBE_H
#define ERAS2_CUBE_H
#include <raylib.h>
#include <flecs.h>
#include <iostream>
#include "commons.h"
struct Cube {};
struct cube {
    cube(const flecs::world &ecs) {
        ecs.component<Cube>();
    }
};

#endif //ERAS2_CUBE_H
