#include "hook.h"
#include <cstdio>
#include <cstring>
#include <sys/ptrace.h>
#include <android/log.h>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "AeTraiDoi", __VA_ARGS__)

#ifdef USE_DOBBY
#include "dobby.h"

static FILE* (*orig_fopen)(const char*, const char*);
static FILE* my_fopen(const char* path, const char* mode) {
    if (path && (strstr(path, "/maps") || strstr(path, "/status"))) {
        return orig_fopen("/dev/null", mode);
    }
    return orig_fopen(path, mode);
}

static long (*orig_ptrace)(int, pid_t, void*, void*);
static long my_ptrace(int req, pid_t pid, void* addr, void* data) {
    if (req == PTRACE_ATTACH || req == PTRACE_SEIZE) return -1;
    return orig_ptrace(req, pid, addr, data);
}

void hook::install() {
    DobbyHook((void*)fopen, (void*)my_fopen, (void**)&orig_fopen);
    DobbyHook((void*)ptrace, (void*)my_ptrace, (void**)&orig_ptrace);
    LOGI("hooks installed");
}
#else
void hook::install() {
    LOGI("hook: USE_DOBBY=OFF — skip");
}
#endif
