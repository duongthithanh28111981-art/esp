#pragma once
#include <cstdint>

#pragma pack(push, 1)
struct EspBox {
    float x, y, w, h;
    float hp;
    int   teamId;
    int   id;
};

struct EspShared {
    int    count;
    int    screenW;
    int    screenH;
    int    aimIdx;
    int    valid;

    EspBox boxes[64];

    float aimX, aimY;
    float camPitch, camYaw;
    float qw, qx, qy, qz;
};
#pragma pack(pop)

static_assert(sizeof(EspShared) < 4096, "shm too large");
