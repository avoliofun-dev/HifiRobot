package com.voliofun.companion

import android.Manifest
import android.annotation.SuppressLint
import android.app.Activity
import android.app.AlertDialog
import android.bluetooth.BluetoothAdapter
import android.bluetooth.BluetoothDevice
import android.content.*
import android.content.pm.PackageManager
import android.graphics.Color
import android.os.Build
import android.os.Bundle
import android.provider.Settings
import android.widget.*

@SuppressLint("MissingPermission")
class MainActivity : Activity() {
    private val prefix = "VOLIOFUN"        // nama robot: VOLIOFUN-<nama>-<ID>
    private lateinit var status: TextView
    private lateinit var access: TextView
    private val adapter: BluetoothAdapter?
        get() = getSystemService(android.bluetooth.BluetoothManager::class.java).adapter

    private fun isRobot(d: BluetoothDevice) = d.name?.startsWith(prefix) == true

    private val found = object : BroadcastReceiver() {
        override fun onReceive(c: Context, i: Intent) {
            @Suppress("DEPRECATION")
            val d = i.getParcelableExtra<BluetoothDevice>(BluetoothDevice.EXTRA_DEVICE) ?: return
            if (isRobot(d)) {
                adapter?.cancelDiscovery()
                connect(d)
            }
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
        fun switch(t: String, on: Boolean, change: (Boolean) -> Unit) =
            root.addView(Switch(this).apply {
                text = t; isChecked = on; setTextColor(Color.WHITE)
                setOnCheckedChangeListener { _, v -> change(v) }
            })

        label("VOLIOFUN", 32f)
        status = label(LinkHub.statusText, 18f)
        LinkHub.statusListener = { text, _ -> status.text = text }
        button("Cari dan sambungkan") { search() }
        button("Putuskan") {
            LinkHub.bt.disconnect()
            stopService(Intent(this, LinkService::class.java))
        }
        switch("Sambung ulang otomatis", true) { LinkHub.bt.autoReconnect = it }

        label("Notifikasi WhatsApp", 20f)
        access = label("", 14f)
        button("Izinkan akses notifikasi") {
            startActivity(Intent(Settings.ACTION_NOTIFICATION_LISTENER_SETTINGS))
        }
        switch("Teruskan notifikasi ke robot", LinkHub.forwardEnabled(this)) { LinkHub.setForward(this, it) }
        switch("Sembunyikan isi pesan", LinkHub.hideContent(this)) { LinkHub.setHide(this, it) }

        label("Uji", 20f)
        val sender = EditText(this).apply { hint = "Nama pengirim"; setText("Budi") }
        val message = EditText(this).apply { hint = "Isi pesan"; setText("Halo Voliofun") }
        root.addView(sender); root.addView(message)
        button("Kirim pesan uji") {
            if (LinkHub.connected) LinkHub.send(MessageProtocol.notification(sender.text.toString(), message.text.toString()))
            else toast("Belum tersambung")
        }
        val command = EditText(this).apply { hint = "Perintah, mis. senang / estop" }
        root.addView(command)
        button("Kirim perintah") {
            if (LinkHub.connected) LinkHub.send(MessageProtocol.command(command.text.toString()))
            else toast("Belum tersambung")
        }
        button("Tampilkan wajah") { LinkHub.send(MessageProtocol.home()) }

        setContentView(ScrollView(this).apply {
            setBackgroundColor(Color.parseColor("#101014"))
            addView(root)
        })
        registerReceiver(found, IntentFilter(BluetoothDevice.ACTION_FOUND))
    }

    override fun onResume() {
        super.onResume()
        val enabled = Settings.Secure.getString(contentResolver, "enabled_notification_listeners")
            ?.contains(packageName) == true
        access.text = if (enabled) "Akses notifikasi: AKTIF" else "Akses notifikasi: BELUM DIIZINKAN"
        status.text = LinkHub.statusText
    }

    private fun permissions(): Array<String> {
        val list = if (Build.VERSION.SDK_INT >= 31)
            mutableListOf(Manifest.permission.BLUETOOTH_CONNECT, Manifest.permission.BLUETOOTH_SCAN)
        else mutableListOf(Manifest.permission.ACCESS_FINE_LOCATION)
        if (Build.VERSION.SDK_INT >= 33) list.add(Manifest.permission.POST_NOTIFICATIONS)
        return list.toTypedArray()
    }

    private fun search() {
        val missing = permissions().filter { checkSelfPermission(it) != PackageManager.PERMISSION_GRANTED }
        if (missing.isNotEmpty()) return requestPermissions(missing.toTypedArray(), 1)
        val a = adapter ?: return toast("HP tidak mendukung Bluetooth")
        if (!a.isEnabled) return toast("Nyalakan Bluetooth dulu")
        val paired = a.bondedDevices.filter { isRobot(it) }
        when {
            paired.size == 1 -> connect(paired[0])
            paired.size > 1 -> AlertDialog.Builder(this).setTitle("Pilih robot")
                .setItems(paired.map { it.name }.toTypedArray()) { _, i -> connect(paired[i]) }.show()
            else -> {
                status.text = "Mencari robot VOLIOFUN..."
                a.cancelDiscovery()
                if (!a.startDiscovery()) toast("Pairing dulu lewat Pengaturan Bluetooth")
            }
        }
    }

    private fun connect(device: BluetoothDevice) {
        startForegroundService(Intent(this, LinkService::class.java))
        LinkHub.bt.connect(device)
    }

    override fun onRequestPermissionsResult(code: Int, p: Array<out String>, results: IntArray) {
        // Izin notifikasi boleh ditolak; Bluetooth wajib.
        val btOk = permissions().filter { it != Manifest.permission.POST_NOTIFICATIONS }
            .all { checkSelfPermission(it) == PackageManager.PERMISSION_GRANTED }
        if (btOk) search() else toast("Izin Bluetooth diperlukan")
    }

    private fun toast(t: String) = Toast.makeText(this, t, Toast.LENGTH_SHORT).show()

    override fun onDestroy() {
        LinkHub.statusListener = null
        unregisterReceiver(found)
        super.onDestroy()   // koneksi tetap dijaga LinkService
    }
}
