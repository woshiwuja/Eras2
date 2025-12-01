//
// Created by federico on 29/11/25.
//

#ifndef ERAS2_PIPELINES_H
#define ERAS2_PIPELINES_H
#include "flecs.h"
inline flecs::entity BeginDraw;
inline flecs::entity Draw;
inline flecs::entity BeginCameraMode3D;
inline flecs::entity CameraMode3D;
inline flecs::entity EndCameraMode3D;
inline flecs::entity GuiBegin;
inline flecs::entity GuiPhase;
inline flecs::entity GuiEnd;
inline flecs::entity EndDraw;

struct pipelines {
        explicit pipelines(const flecs::world &ecs) {
                BeginDraw = ecs.entity()
                                .add(flecs::Phase)
                                .depends_on(flecs::OnUpdate);

                Draw = ecs.entity()
                                .add(flecs::Phase)
                                .depends_on(BeginDraw);

                BeginCameraMode3D = ecs.entity()
                                .add(flecs::Phase)
                                .depends_on(Draw);

                CameraMode3D = ecs.entity()
                                .add(flecs::Phase)
                                .depends_on(BeginCameraMode3D);

                EndCameraMode3D = ecs.entity()
                                .add(flecs::Phase)
                                .depends_on(CameraMode3D);

                GuiBegin = ecs.entity()
                                .add(flecs::Phase)
                                .depends_on(EndCameraMode3D);

                GuiPhase = ecs.entity()
                                .add(flecs::Phase)
                                .depends_on(GuiBegin);
                GuiEnd = ecs.entity()
                                .add(flecs::Phase)
                                .depends_on(GuiPhase);

                EndDraw = ecs.entity()
                                .add(flecs::Phase)
                                .depends_on(GuiEnd);
        }
};

#endif //ERAS2_PIPELINES_H
