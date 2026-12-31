#include <jni.h>
#include <android/log.h>
#include <sys/mman.h>
#include <dlfcn.h>
#include <unistd.h>
#include <thread>
#include <atomic>
#include <chrono>
#include <cstring>

#include "esp.h"
#include "hook.h"
#include "shm.h"

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "AeTraiDoi", __VA_ARGS__)

static EspShared* gShm = nullptr;
static uintptr_t  gMatchGame = 0;
static std::atomic<bool> gRunning{false};
static std::thread gThread;

// ── IL2CPP finder ──────────────────────────────────────────
static uintptr_t findMatchGameIL2CPP() {
    void* il2cpp = dlopen("libil2cpp.so", RTLD_NOLOAD);
    if (!il2cpp) return 0;

    typedef void* (*domain_get_t)();
    typedef void* (*domain_get_assemblies_t)(void*, size_t*);
    typedef void* (*assembly_get_image_t)(void*);
    typedef void* (*class_from_name_t)(void*, const char*, const char*);
    typedef void* (*class_get_field_t)(void*, const char*);
    typedef void* (*field_static_get_t)(void*, void*);

    auto domain_get = (domain_get_t)dlsym(il2cpp, "il2cpp_domain_get");
    auto domain_get_assemblies = (domain_get_assemblies_t)dlsym(il2cpp, "il2cpp_domain_get_assemblies");
    auto assembly_get_image = (assembly_get_image_t)dlsym(il2cpp, "il2cpp_assembly_get_image");
    auto class_from_name = (class_from_name_t)dlsym(il2cpp, "il2cpp_class_from_name");
    auto class_get_field = (class_get_field_t)dlsym(il2cpp, "il2cpp_class_get_field_from_name");
    auto field_static_get = (field_static_get_t)dlsym(il2cpp, "il2cpp_field_static_get_value");

    if (!domain_get || !domain_get_assemblies || !assembly_get_image ||
        !class_from_name || !class_get_field || !field_static_get) {
        return 0;
    }

    void* domain = domain_get();
    if (!domain) return 0;

    size_t n = 0;
    void** asms = (void**)domain_get_assemblies(domain, &n);
    if (!asms) return 0;

    for (size_t i = 0; i < n; ++i) {
        void* img = assembly_get_image(asms[i]);
        if (!img) continue;

        void* cls = class_from_name(img, "", "MatchGame");
        if (!cls) continue;

        void* fld = class_get_field(cls, "m_Match");
        if (!fld) continue;

        uintptr_t val = 0;
        field_static_get(fld, &val);
        if (val) return val;
    }
    return 0;
}

// ── Native attach shared memory ────────────────────────────
extern "C" JNIEXPORT jlong JNICALL
Java_com_aetraid_jni_Bridge_nativeAttachFd(JNIEnv*, jclass, jint fd) {
    void* p = mmap(nullptr, sizeof(EspShared), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (p == MAP_FAILED) {
        LOGI("mmap failed errno=%d", errno);
        return 0;
    }
    gShm = reinterpret_cast<EspShared*>(p);
    memset(gShm, 0, sizeof(EspShared));
    gShm->valid = 0;
    return (jlong)gShm;
}

extern "C" JNIEXPORT void JNICALL
Java_com_aetraid_jni_Bridge_nativeStart(JNIEnv*, jclass) {
    hook::install();
    if (gRunning.exchange(true)) return;

    gThread = std::thread([]{
        while (gRunning.load()) {
            if (!gMatchGame) {
                uintptr_t mg = findMatchGameIL2CPP();
                if (mg) {
                    gMatchGame = mg;
                    LOGI("MatchGame found: %p", (void*)mg);
                }
            }
            if (gShm && gMatchGame) {
                esp::tick(gMatchGame, gShm);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }
    });
}

extern "C" JNIEXPORT void JNICALL
Java_com_aetraid_jni_Bridge_nativeStop(JNIEnv*, jclass) {
    gRunning = false;
    if (gThread.joinable()) gThread.join();
}

extern "C" JNIEXPORT void JNICALL
Java_com_aetraid_jni_Bridge_nativeSetScreen(JNIEnv*, jclass, jint w, jint h) {
    esp::setScreen(w, h);
}

extern "C" JNIEXPORT void JNICALL
Java_com_aetraid_jni_Bridge_nativeSetMatchGame(JNIEnv*, jclass, jlong ptr) {
    gMatchGame = (uintptr_t)ptr;
}
