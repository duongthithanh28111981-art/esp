package com.aetraid.jni

object Bridge {
    init { System.loadLibrary("aetraid") }

    external fun nativeAttachFd(fd: Int): Long
    external fun nativeStart()
    external fun nativeStop()
    external fun nativeSetScreen(w: Int, h: Int)
    external fun nativeSetMatchGame(ptr: Long)
}
