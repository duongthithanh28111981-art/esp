package com.aetraid

import android.os.MemoryFile
import android.os.ParcelFileDescriptor
import com.aetraid.jni.Bridge
import java.io.FileDescriptor
import java.nio.ByteBuffer
import java.nio.ByteOrder

object ShmBridge {
    private const val SIZE = 4096
    private var mf: MemoryFile? = null
    private var shmPtr: Long = 0

    fun open(): Boolean = try {
        mf = MemoryFile("aetraid", SIZE)
        val method = MemoryFile::class.java.getDeclaredMethod("getFileDescriptor")
        method.isAccessible = true
        val fd = method.invoke(mf) as FileDescriptor
        val pfd = ParcelFileDescriptor.dup(fd)
        shmPtr = Bridge.nativeAttachFd(pfd.fd)
        pfd.close()
        shmPtr != 0L
    } catch (e: Exception) {
        e.printStackTrace()
        false
    }

    fun read(): EspSnapshot? {
        val m = mf ?: return null
        return try {
            val bytes = ByteArray(SIZE)
            m.readBytes(bytes, 0, 0, SIZE)
            val bb = ByteBuffer.wrap(bytes).order(ByteOrder.LITTLE_ENDIAN)

            val count  = bb.int
            val sw     = bb.int
            val sh     = bb.int
            val aimIdx = bb.int
            val valid  = bb.int

            val n = count.coerceIn(0, 64)
            val boxes = Array(n) {
                EspBox(bb.float, bb.float, bb.float, bb.float,
                       bb.float, bb.int, bb.int)
            }

            val aimX = bb.float; val aimY = bb.float
            val camP = bb.float; val camY = bb.float
            val qw = bb.float; val qx = bb.float; val qy = bb.float; val qz = bb.float

            EspSnapshot(boxes, sw, sh, aimIdx, valid,
                        aimX, aimY, camP, camY, qw, qx, qy, qz)
        } catch (e: Exception) { null }
    }

    fun close() {
        runCatching { Bridge.nativeStop() }
        runCatching { mf?.close() }
        mf = null; shmPtr = 0
    }
}

data class EspBox(
    val x: Float, val y: Float, val w: Float, val h: Float,
    val hp: Float, val teamId: Int, val id: Int
)

data class EspSnapshot(
    val boxes: Array<EspBox>,
    val sw: Int, val sh: Int,
    val aimIdx: Int, val valid: Int,
    val aimX: Float, val aimY: Float,
    val camPitch: Float, val camYaw: Float,
    val qw: Float, val qx: Float, val qy: Float, val qz: Float
)
