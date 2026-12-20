package com.voliofun.companion

import org.json.JSONObject
import java.util.Calendar

object MessageProtocol {
    private fun json(type: String, vararg fields: Pair<String, Any>) =
        JSONObject().put("type", type).apply { fields.forEach { put(it.first, it.second) } }.toString()

    fun notification(sender: String, message: String) =
        json("notification", "app" to "WhatsApp", "sender" to sender.take(32), "message" to message.take(240))

    fun battery(level: Int) = json("battery", "level" to level)

    fun time(): String {
        val c = Calendar.getInstance()
        return json("time", "hour" to c.get(Calendar.HOUR_OF_DAY),
            "minute" to c.get(Calendar.MINUTE), "second" to c.get(Calendar.SECOND),
            "epoch" to System.currentTimeMillis() / 1000)
    }

    fun command(text: String) = json("command", "text" to text)

    fun call(caller: String) = json("call", "caller" to caller.take(32))

    fun callEnd() = json("call_end")

    fun home() = json("home")
}
