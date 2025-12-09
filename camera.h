//
// Created by federico on 28/11/25.
//
#ifndef ERAS2_CAMERA_H
#define ERAS2_CAMERA_H
#include <raylib.h>
#include <raymath.h>
#include "flecs.h"
#include "commons.h"
#include "player.h"
#include "pipelines.h"

inline flecs::entity FPSCamera;

struct MainCamera {
};

void BeginDrawSystem(flecs::iter &it) {
    BeginDrawing();
}

void EndDrawSystem(flecs::iter &it) {
    EndDrawing();
}

void EndCameraMode3DSystem(flecs::iter &it) {
    EndMode3D();
}

void DrawSystem(flecs::iter &it) {
    DrawFPS(0, 0);
    ClearBackground(LIGHTGRAY);
}

struct TargetOffset {
    float x, y, z;
};

struct FirstPersonShooterSettings {
    Vector2 lookRotation;
    Vector2 mouseSensitivity = {0.01, 0.01};
    float headTimer = 0.0;
    Vector2 lean;
    float walkLerp = 0.0f;
    float headLerp = 0.0f;
    bool crouching = false;

    const float CROUCH_HEIGHT = 0.5f;
    const float STAND_HEIGHT = 1.5f;
    const float BOTTOM_HEIGHT = 0.5f;
};

inline void UpdateCameraFPSSystem(Camera3D *camera, FirstPersonShooterSettings *fps) {
    if (IsCursorHidden()) {
        auto [x,y] = GetMouseDelta();
        fps->lookRotation.x -= x * fps->mouseSensitivity.x;
        fps->lookRotation.y += y * fps->mouseSensitivity.y;

        constexpr Vector3 up = {0.0f, 1.0f, 0.0f};
        constexpr Vector3 targetOffset = {0.0f, 0.0f, -1.0f};

        // Left and right (yaw)
        const Vector3 yaw = Vector3RotateByAxisAngle(targetOffset, up, fps->lookRotation.x);

        // Clamp view up
        float maxAngleUp = Vector3Angle(up, yaw);
        maxAngleUp -= 0.001f;
        if (-(fps->lookRotation.y) > maxAngleUp) {
            fps->lookRotation.y = -maxAngleUp;
        }

        // Clamp view down
        float maxAngleDown = Vector3Angle(Vector3Negate(up), yaw);
        maxAngleDown *= -1.0f;
        maxAngleDown += 0.001f;
        if (-(fps->lookRotation.y) < maxAngleDown) {
            fps->lookRotation.y = -maxAngleDown;
        }

        // Up and down (pitch)
        const Vector3 right = Vector3Normalize(Vector3CrossProduct(yaw, up));
        float pitchAngle = -fps->lookRotation.y - fps->lean.y;
        pitchAngle = Clamp(pitchAngle, -PI / 2 + 0.0001f, PI / 2 - 0.0001f);
        const Vector3 pitch = Vector3RotateByAxisAngle(yaw, right, pitchAngle);

        // Head animation
        const float headSin = sinf(fps->headTimer * PI);
        const float headCos = cosf(fps->headTimer * PI);
        constexpr float stepRotation = 0.01f;
        camera->up = Vector3RotateByAxisAngle(up, pitch, headSin * stepRotation + fps->lean.x);

        // Camera BOB
        constexpr float bobSide = 0.1f;
        constexpr float bobUp = 0.15f;
        Vector3 bobbing = Vector3Scale(right, headSin * bobSide);
        bobbing.y = fabsf(headCos * bobUp);

        camera->position = Vector3Add(camera->position, Vector3Scale(bobbing, fps->walkLerp));
        camera->target = Vector3Add(camera->position, pitch);
        UpdateCamera(camera, CAMERA_FIRST_PERSON);
    }
}

struct camera {
    explicit camera(const flecs::world &ecs) {
        ecs.component<Camera3D>();
        ecs.component<FirstPersonShooterSettings>();

        FPSCamera = ecs.prefab("FPSCamera").set<Camera3D>({
                    Vector3{0.0, 10.0, 50.0},
                    Vector3{0.0, 0.0, 0.0},
                    Vector3{0.0, 1.0, 0.0},
                    45.0f,
                    CAMERA_PERSPECTIVE
                })
                .add<FirstPersonShooterSettings>()
                .add<MainCamera>();

        ecs.system<Camera3D, FirstPersonShooterSettings>("UpdateCameraFPS")
                .with<Player>().up(flecs::ChildOf)
                .kind(flecs::OnUpdate)
                .each([](const flecs::entity e, Camera3D &c, FirstPersonShooterSettings &fps) {
                    auto p = e.parent();
                    if (!p) return;
                    const WorldPosition *pos = &p.get<WorldPosition>();
                    if (pos) {
                        const float cameraHeight = fps.crouching ? fps.CROUCH_HEIGHT : fps.STAND_HEIGHT;
                        const float cameraDistance = 5.0;
                        c.position.x = pos->x + cameraDistance;
                        c.position.y = pos->y + cameraHeight;
                        c.position.z = pos->z;
                    }
                    Rotation *pRotation = &p.get_mut<Rotation>();
                    pRotation->value = fps.lookRotation.x * RAD2DEG;
                    UpdateCameraFPSSystem(&c, &fps);
                });

        ecs.system("BeginDraw").kind(BeginDraw).run(BeginDrawSystem);
        ecs.system("Draw").kind(Draw).run(DrawSystem);

        ecs.system<const Camera3D>("BeginMode3D")
                .kind(BeginCameraMode3D)
                .each([](const Camera3D &c) {
                    BeginMode3D(c);
                });

        ecs.system<const Camera3D>("CameraLoop")
                .with<FirstPersonShooterSettings>()
                .with<MainCamera>()
                .kind(CameraMode3D)
                .each([](const Camera3D &camera) {
                    DrawGrid(10, 10);
                });

        ecs.system("EndMode3D").kind(EndCameraMode3D).run(EndCameraMode3DSystem);
        ecs.system("EndDraw").kind(EndDraw).run(EndDrawSystem);
    }
};

#endif //ERAS2_CAMERA_H
