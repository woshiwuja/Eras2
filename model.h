//
// Created by federico on 28/11/25.
//

#ifndef ERAS2_MODEL_H
#define ERAS2_MODEL_H

#include <flecs.h>
#include "commons.h"
#include <raylib.h>
#include "pipelines.h"
#include <string>

struct ModelPath {
    std::string value;
};

struct mesh {
    mesh(const flecs::world &ecs) {
        ecs.component<Mesh>();
        ecs
                .system<const Scale>("GenCubeMesh")
                .with<Cube>()
                .without<Mesh>()
                .kind(flecs::OnLoad)
                .each([](flecs::entity e, const Scale &s) {
                    const Mesh m = GenMeshCube(s.x, s.y, s.z);
                    std::cout << "generating" << std::endl;
                    e.set<Mesh>(m); // Passa per copia esplicita
                });
    }
};

struct model {
    model(const flecs::world &ecs) {
        ecs.component<Model>();

        ecs
                .system<const Mesh>("GenCubeModel")
                .without<Model>()
                .kind(flecs::OnLoad)
                .each([](flecs::entity e, const Mesh &mesh) {
                    Model m = LoadModelFromMesh(mesh);
                    e.set<Model>(m);
                });

        ecs.system<const ModelPath>("LoadModel")
                .without<Model>()
                .kind(flecs::OnLoad)
                .each([](const flecs::entity e, const ModelPath &model_path) {
                    Model m = LoadModel(model_path.value.c_str());
                    e.set<Model>(m);
                });

        ecs
                .system<const WorldPosition, const Scale, const Color, const Model, const RotationAxis, const Rotation>(
                    "DrawModelEx")
                .with<Drawable>()
                .kind(CameraMode3D)
                .each([](
                const WorldPosition &pos,
                const Scale &scale,
                const Color &tint,
                const Model &model,
                const RotationAxis &axis,
                const Rotation &angle) {
                        DrawModelEx(model,
                                    Vector3{pos.x, pos.y, pos.z},
                                    Vector3{axis.x, axis.y, axis.z},
                                    angle.value,
                                    Vector3{scale.x, scale.y, scale.z},
                                    tint);
                    });
        ecs
                .system<const WorldPosition, const Scale, const Color, const Model>(
                    "DrawModel")
                .with<Drawable>()
                .with<Cube>()
                .kind(CameraMode3D)
                .each([](
                const WorldPosition &pos,
                const Scale &scale,
                const Color &tint,
                const Model &model
            ) {
                        DrawModel(model, Vector3{pos.x, pos.y, pos.z}, scale.x, tint);
                    });
    }
};


#endif //ERAS2_MODEL_H
