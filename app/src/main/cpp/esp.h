#pragma once
#include <cstdint>
#include "shm.h"

namespace esp {
    void setScreen(int w, int h);
    void tick(uintptr_t matchGame, EspShared* out);
}
