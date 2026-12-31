package com.aetraid

import android.app.Service
import android.content.Intent
import android.os.IBinder
import android.util.Log

/**
 * Tích hợp BlackBox: thêm module BlackBox vào project (clone từ
 * github.com/FBlackBox/BlackBox hoặc BlackBox-Neo) rồi thay phần
 * launchInSandbox bằng API VirtualCore.
 */
class SandboxLauncher : Service() {

    override fun onStartCommand(intent: Intent?, flags: Int, startId: Int): Int {
        val pkg = intent?.getStringExtra("pkg") ?: "com.dts.freefireth"
        launchInSandbox(pkg)
        return START_NOT_STICKY
    }

    private fun launchInSandbox(pkg: String) {
        // TODO: thay bằng VirtualCore.get().launchApp(pkg, 0)
        // Tạm thời mở game bình thường để test UI
        val launch = packageManager.getLaunchIntentForPackage(pkg)
        if (launch != null) {
            launch.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK)
            startActivity(launch)
        } else {
            Log.e("AeTraiDoi", "Không tìm thấy $pkg")
        }
    }

    override fun onBind(intent: Intent?): IBinder? = null
}
