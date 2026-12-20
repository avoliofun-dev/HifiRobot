package com.voliofun.companion

import org.json.JSONObject
import java.util.Calendar

object MessageProtocol {
    private fun json(type: String, vararg fields: Pair<String, Any>) =
        JSONObject().put("type", type).apply { fields.forEach { put(it.first, it.second) } }.toString()

    fun notification(sender: String, message: String, app: String = "WhatsApp") =
        json("notification", "app" to app, "sender" to sender.take(32), "message" to message.take(240))

    fun call(caller: String, number: String) =
        json("call", "caller" to caller, "number" to number)

    fun callEnd() = json("call_end")

    fun battery(level: Int, charging: Boolean = false) =
        json("battery", "level" to level, "charging" to charging)

    fun time(): String {
        val c = Calendar.getInstance()
        return json(
            "time",
            "hour" to c.get(Calendar.HOUR_OF_DAY),
            "minute" to c.get(Calendar.MINUTE),
            "second" to c.get(Calendar.SECOND),
            "epoch" to System.currentTimeMillis() / 1000
        )
    }

    fun navigation(direction: String, distance: String, eta: String) =
        json("navigation", "direction" to direction, "distance" to distance, "eta" to eta)

    fun navigationEnd() = json("navigation_end")

    fun command(text: String) = json("command", "text" to text)

    fun home() = json("home")
}
