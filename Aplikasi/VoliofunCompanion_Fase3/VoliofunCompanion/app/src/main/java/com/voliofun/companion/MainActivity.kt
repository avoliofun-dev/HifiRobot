package com.voliofun.companion

import android.Manifest
import android.annotation.SuppressLint
import android.app.Activity
import android.bluetooth.BluetoothAdapter
import android.bluetooth.BluetoothDevice
import android.content.*
import android.content.pm.PackageManager
import android.graphics.Color
import android.os.*
import android.widget.*

@SuppressLint("MissingPermission")
class MainActivity : Activity() {
    private val name = "VOLIOFUN_DISPLAY"
    private val handler = Handler(Looper.getMainLooper())
    private lateinit var status: TextView
    private lateinit var bt: BluetoothManager
    private var connected = false
    private val adapter: BluetoothAdapter?
        get() = getSystemService(android.bluetooth.BluetoothManager::class.java).adapter

    private val found = object : BroadcastReceiver() {
        override fun onReceive(c: Context, i: Intent) {
            @Suppress("DEPRECATION")
            val d = i.getParcelableExtra<BluetoothDevice>(BluetoothDevice.EXTRA_DEVICE) ?: return
            if (d.name == name) {
                adapter?.cancelDiscovery()
                bt.connect(d)
            }
        }
    }

    private val heartbeat = object : Runnable {
        override fun run() {
            sendStatus()
            handler.postDelayed(this, 30_000)
        }
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(48, 96, 48, 48)
        }
        fun label(t: String, size: Float) = TextView(this).apply {
            text = t; textSize = size; setTextColor(Color.WHITE); setPadding(0, 16, 0, 16)
            root.addView(this)
        }
        fun button(t: String, action: () -> Unit) =
            root.addView(Button(this).apply { text = t; setOnClickListener { action() } })

        label("VOLIOFUN", 32f)
        status = label("Terputus", 18f)
        bt = BluetoothManager { text, ok ->
            status.text = text
            connected = ok
            if (ok) sendStatus()
        }
        button("Cari dan sambungkan") { search() }
        button("Putuskan") { bt.disconnect() }
        root.addView(Switch(this).apply {
            text = "Sambung ulang otomatis"
            isChecked = true
            setOnCheckedChangeListener { _, on -> bt.autoReconnect = on }
        })
        val sender = EditText(this).apply { hint = "Nama pengirim"; setText("Budi") }
        val message = EditText(this).apply { hint = "Isi pesan"; setText("Halo Voliofun") }
        root.addView(sender)
        root.addView(message)
        button("Kirim pesan uji") {
            if (connected) bt.send(MessageProtocol.notification(sender.text.toString(), message.text.toString()))
            else toast("Belum tersambung")
        }
        button("Layar Home") { bt.send(MessageProtocol.home()) }
        setContentView(ScrollView(this).apply {
            setBackgroundColor(Color.parseColor("#101014"))
            addView(root)
        })
        registerReceiver(found, IntentFilter(BluetoothDevice.ACTION_FOUND))
        handler.post(heartbeat)
    }

    private fun permissions() =
        if (Build.VERSION.SDK_INT >= 31)
            arrayOf(Manifest.permission.BLUETOOTH_CONNECT, Manifest.permission.BLUETOOTH_SCAN)
        else arrayOf(Manifest.permission.ACCESS_FINE_LOCATION)

    private fun search() {
        val missing = permissions().filter { checkSelfPermission(it) != PackageManager.PERMISSION_GRANTED }
        if (missing.isNotEmpty()) return requestPermissions(missing.toTypedArray(), 1)
        val a = adapter ?: return toast("HP tidak mendukung Bluetooth")
        if (!a.isEnabled) return toast("Nyalakan Bluetooth dulu")
        val paired = a.bondedDevices.firstOrNull { it.name == name }
        if (paired != null) bt.connect(paired)
        else {
            status.text = "Mencari $name..."
            a.cancelDiscovery()
            if (!a.startDiscovery()) toast("Pairing dulu lewat Pengaturan Bluetooth")
        }
    }

    override fun onRequestPermissionsResult(code: Int, p: Array<out String>, results: IntArray) {
        if (results.isNotEmpty() && results.all { it == PackageManager.PERMISSION_GRANTED }) search()
        else toast("Izin Bluetooth diperlukan")
    }

    private fun sendStatus() {
        if (!connected) return
        bt.send(MessageProtocol.time())
        val level = getSystemService(BatteryManager::class.java)
            .getIntProperty(BatteryManager.BATTERY_PROPERTY_CAPACITY)
        bt.send(MessageProtocol.battery(level))
    }

    private fun toast(t: String) = Toast.makeText(this, t, Toast.LENGTH_SHORT).show()

    override fun onDestroy() {
        handler.removeCallbacksAndMessages(null)
        unregisterReceiver(found)
        bt.disconnect()
        super.onDestroy()
    }
}
