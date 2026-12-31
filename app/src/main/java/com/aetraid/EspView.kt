package com.aetraid

import android.content.Context
import android.graphics.*
import android.view.View

class EspView(ctx: Context) : View(ctx) {

    private val paintBox = Paint(Paint.ANTI_ALIAS_FLAG).apply {
        style = Paint.Style.STROKE
        strokeWidth = 2.5f
        color = Color.parseColor("#FF5252")
    }
    private val paintHpBg = Paint().apply { color = Color.parseColor("#99000000") }
    private val paintHp   = Paint().apply { color = Color.parseColor("#00E676") }
    private val paintLine = Paint(Paint.ANTI_ALIAS_FLAG).apply {
        strokeWidth = 1.5f
        color = Color.parseColor("#FFC107")
    }
    private val paintText = Paint(Paint.ANTI_ALIAS_FLAG).apply {
        color = Color.WHITE
        textSize = 26f
    }

    private var snap: EspSnapshot? = null

    fun update(s: EspSnapshot) {
        snap = s
        invalidate()
    }

    override fun onDraw(canvas: Canvas) {
        super.onDraw(canvas)
        val s = snap ?: return
        if (s.valid == 0) return

        val cx = s.sw / 2f
        val cy = s.sh / 2f

        for (b in s.boxes) {
            canvas.drawRect(b.x, b.y, b.x + b.w, b.y + b.h, paintBox)

            val hpW = 5f
            val hpX = b.x - hpW - 3f
            canvas.drawRect(hpX, b.y, hpX + hpW, b.y + b.h, paintHpBg)
            val fillH = b.h * b.hp
            canvas.drawRect(hpX, b.y + b.h - fillH, hpX + hpW, b.y + b.h, paintHp)

            canvas.drawLine(cx, cy, b.x + b.w / 2, b.y, paintLine)
            canvas.drawText("${(b.hp * 100).toInt()}%", b.x, b.y - 6f, paintText)
        }
    }
}
