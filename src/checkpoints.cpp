#include "checkpoints.h"
#include "car.h"

#include <iostream>
#include <vector>


float inner_radius = 0.3f;
float outer_radius = 0.5f;
float spin_speed = 100.0f;
float spin_angle = 1.0f;
std::vector<Vector3> checkpoints;

Model loadCheckpoint() {
    return LoadModelFromMesh(GenMeshTorus(inner_radius, outer_radius, 16, 32));
}

void drawCheckpoint(Model checkpoint, Vector3 position) {
    spin_angle = spin_speed * GetTime();

    DrawModelEx(
        checkpoint,
        position,
        {0.0f, 1.0f, 0.0f},
        spin_angle,
        {1.0f, 1.0f, 1.0f},
        GREEN
    );
}

bool checkCollision(Vector3 car, Vector3 car_size, Vector3 gem, float yaw) {
    // Find the arrow from the car to checkpoint
    Vector3 rel = {0.0f, 0.0f, 0.0f};
    rel.x = gem.x - car.x;
    rel.z = gem.z - car.z;

    Vector3 forward = getForward(yaw);
    Vector3 sideway = getSideway(yaw);

    float along = abs(dotProduct(rel, forward));
    float across = abs(dotProduct(rel, sideway));

    float along_limit = abs(car_size.x / 2 + outer_radius);
    float across_limit = abs(car_size.z / 2 + outer_radius);

    if (along < along_limit && across < across_limit)
        return true;
    else
        return false;
}

float dotProduct(Vector3 a, Vector3 b) {
    return a.x * b.x + a.z * b.z;
}

Vector3 getCorner(
    Vector3 car_position,
    Vector3 forward,
    Vector3 sideway,
    float along_limit,
    float across_limit,
    float along_sign,
    float across_sign) {

    Vector3 corner = {0.0f, 1.0f, 0.0f};
    corner.x = car_position.x + forward.x * along_limit * along_sign + sideway.x * across_limit * across_sign;
    corner.z = car_position.z + forward.z * along_limit * along_sign + sideway.z * across_limit * across_sign;

    return corner;
}

void drawHitArea(Vector3 car_size, Vector3 car_position, float yaw) {
    Vector3 forward = getForward(yaw);
    Vector3 sideway = getSideway(yaw);

    float along_limit = abs(car_size.x / 2 + outer_radius);
    float across_limit = abs(car_size.z / 2 + outer_radius);

    Vector3 corners[4] = {
        getCorner(car_position, forward, sideway, along_limit, across_limit, +1, +1),
        getCorner(car_position, forward, sideway, along_limit, across_limit, -1, +1),
        getCorner(car_position, forward, sideway, along_limit, across_limit, -1, -1),
        getCorner(car_position, forward, sideway, along_limit, across_limit, +1, -1),
    };

    for (int i = 0; i < 4; i++) {
        DrawLine3D(corners[i], corners[(i + 1) % 4], RED);
    }
}

void drawDebugCheckpoints(Vector3 position) {
    DrawSphereWires(position, outer_radius, 16, 32, BLUE);
}