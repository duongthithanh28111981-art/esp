#include "esp.h"
#include "offsets.h"
#include <cmath>
#include <cstring>

struct Vec3 { float x, y, z; };
struct Vec2 { float x, y; };

template<typename T> inline T rd(uintptr_t a) { return *reinterpret_cast<T*>(a); }

static int gSw = 1920, gSh = 1080;

void esp::setScreen(int w, int h) { gSw = w; gSh = h; }

static bool w2s(const Vec3& w, const float* m, int sw, int sh, Vec2& o) {
    float x = w.x*m[0] + w.y*m[4] + w.z*m[8]  + m[12];
    float y = w.x*m[1] + w.y*m[5] + w.z*m[9]  + m[13];
    float wv= w.x*m[3] + w.y*m[7] + w.z*m[11] + m[15];
    if (wv < 0.001f) return false;
    float inv = 1.0f / wv;
    o.x = (x * inv * 0.5f + 0.5f) * sw;
    o.y = (1.0f - (y * inv * 0.5f + 0.5f)) * sh;
    return true;
}

void esp::tick(uintptr_t matchGame, EspShared* out) {
    if (!matchGame || !out) return;
    out->valid = 0;

    uintptr_t match = rd<uintptr_t>(matchGame + ff::MatchGame_m_Match);
    if (!match) return;
    uintptr_t lp = rd<uintptr_t>(match + ff::Match_LocalPlayer);
    if (!lp) return;

    int selfTeam = rd<int>(lp + ff::Player_TeamModeId);

    uintptr_t ds = rd<uintptr_t>(lp + ff::EntityDataStore);
    if (!ds) return;
    uintptr_t dict = rd<uintptr_t>(ds + ff::DataStoreDict);
    if (!dict) return;
    uintptr_t entries = rd<uintptr_t>(dict + ff::Dict_Entries);
    int count = rd<int>(dict + ff::Dict_Count);
    if (!entries || count <= 0 || count > 512) return;

    uintptr_t cam = rd<uintptr_t>(lp + ff::Player_MainCamera);
    if (!cam) return;
    const float* vp = reinterpret_cast<const float*>(cam + ff::Camera_Matrix);

    int sw = gSw, sh = gSh;
    int n = 0;

    for (int i = 0; i < count && n < 64; ++i) {
        uintptr_t e = entries + i * ff::DictEntry_Size;
        if (rd<int>(e) < 0) continue;
        uintptr_t ent = rd<uintptr_t>(e + ff::DictEntry_Value);
        if (!ent) continue;

        if (rd<uint8_t>(ent + ff::Player_IsDead)) continue;
        int team = rd<int>(ent + ff::Player_TeamModeId);
        if (team == selfTeam) continue;

        Vec3 feet = rd<Vec3>(ent + ff::Player_Pos1);
        Vec3 head = rd<Vec3>(ent + ff::Player_Pos3);
        Vec2 sf, shd;
        if (!w2s(feet, vp, sw, sh, sf)) continue;
        if (!w2s(head, vp, sw, sh, shd)) continue;

        float h = fabsf(sf.y - shd.y);
        if (h < 4.f || h > sh * 0.85f) continue;
        float w = h * 0.5f;

        float hpCur = rd<float>(ent + ff::HudCurrentHp);
        float hpMax = rd<float>(ent + ff::HudTotalHp);
        float hp = hpMax > 0.01f ? hpCur / hpMax : 0.f;

        out->boxes[n++] = { sf.x - w/2, shd.y, w, h, hp, team, i };
    }

    out->count = n;
    out->screenW = sw;
    out->screenH = sh;

    float cx = sw * 0.5f, cy = sh * 0.5f;
    float best = 1e9f;
    out->aimIdx = -1;
    for (int i = 0; i < n; ++i) {
        auto& b = out->boxes[i];
        float tx = b.x + b.w * 0.5f;
        float ty = b.y;
        float d = hypotf(tx - cx, ty - cy);
        if (d < best) {
            best = d;
            out->aimX = tx;
            out->aimY = ty;
            out->aimIdx = i;
        }
    }

    out->camPitch = rd<float>(lp + ff::CamPitch);
    out->camYaw   = rd<float>(lp + ff::CamYaw);
    out->qw = rd<float>(lp + ff::AimRotationQuat + 0);
    out->qx = rd<float>(lp + ff::AimRotationQuat + 4);
    out->qy = rd<float>(lp + ff::AimRotationQuat + 8);
    out->qz = rd<float>(lp + ff::AimRotationQuat + 12);

    out->valid = 1;
}
