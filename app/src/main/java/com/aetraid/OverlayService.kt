package com.aetraid

import android.app.*
import android.content.Intent
import android.graphics.PixelFormat
import android.os.Build
import android.os.IBinder
import android.view.*
import androidx.core.app.NotificationCompat
import com.aetraid.jni.Bridge
import kotlin.concurrent.thread

class OverlayService : Service() {

    private lateinit var wm: WindowManager
    private lateinit var espView: EspView
    private lateinit var panel: View
    private var running = false

    override fun onCreate() {
        super.onCreate()
        wm = getSystemService(WINDOW_SERVICE) as WindowManager
        startForeground(1, notif())

        if (!ShmBridge.open()) {
            stopSelf(); return
        }
        Bridge.nativeStart()

        val dm = resources.displayMetrics
        Bridge.nativeSetScreen(dm.widthPixels, dm.heightPixels)

        espView = EspView(this)
        val lpEsp = WindowManager.LayoutParams(
            WindowManager.LayoutParams.MATCH_PARENT,
            WindowManager.LayoutParams.MATCH_PARENT,
            WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY,
            WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE or
                WindowManager.LayoutParams.FLAG_NOT_TOUCHABLE or
                WindowManager.LayoutParams.FLAG_LAYOUT_IN_SCREEN,
            PixelFormat.TRANSLUCENT
        )
        wm.addView(espView, lpEsp)

        panel = LayoutInflater.from(this).inflate(R.layout.panel_floating, null)
        val lpP = WindowManager.LayoutParams(
            WindowManager.LayoutParams.WRAP_CONTENT,
            WindowManager.LayoutParams.WRAP_CONTENT,
            WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY,
            WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE,
            PixelFormat.TRANSLUCENT
        ).apply { gravity = Gravity.TOP or Gravity.START; x = 40; y = 200 }
        wm.addView(panel, lpP)

        running = true
        thread {
            while (running) {
                val s = ShmBridge.read()
                if (s != null) {
                    espView.post { espView.update(s) }
                }
                Thread.sleep(16)
            }
        }
    }

    private fun notif(): Notification {
        if (Build.VERSION.SDK_INT >= 26) {
            val ch = NotificationChannel("aetr", "Ae trại dọi", NotificationManager.IMPORTANCE_LOW)
            (getSystemService(NOTIFICATION_SERVICE) as NotificationManager).createNotificationChannel(ch)
        }
        return NotificationCompat.Builder(this, "aetr")
            .setContentTitle("Ae trại dọi")
            .setContentText("ESP đang chạy")
            .setSmallIcon(android.R.drawable.ic_menu_compass)
            .setOngoing(true)
            .build()
    }

    override fun onDestroy() {
        super.onDestroy()
        running = false
        runCatching { wm.removeView(espView) }
        runCatching { wm.removeView(panel) }
        ShmBridge.close()
    }

    override fun onBind(intent: Intent?): IBinder? = null
}
