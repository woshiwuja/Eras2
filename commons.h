//
// Created by federico on 28/11/25.
//

#ifndef ERAS2_COMMONS_H
#define ERAS2_COMMONS_H

struct Drawable {
};

struct LocalPosition {
    float x, y, z;
};

struct WorldPosition {
    float x, y, z;
};

struct Scale {
    float x, y, z;
};

struct Velocity {
    float x, y, z;
};

struct RotationAxis {
    float x, y, z;
};

typedef float Rotation;

struct commons {
    commons(const flecs::world &ecs) {
        ecs.component<Drawable>();
        ecs.component<WorldPosition>();
        ecs.component<Scale>();
        ecs.component<Rotation>();
        ecs.component<RotationAxis>();
        ecs.component<Color>();
    }
};
#endif //ERAS2_COMMONS_H
