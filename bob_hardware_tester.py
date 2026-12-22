"""
INXH Robotics - Bob Robot Hardware Tester & Servo Calibration App
=================================================================
Desktop GUI for testing and calibrating every Bob Robot component over USB Serial:
- COM Port auto-detection, Connect / Disconnect
- Manual Pin Configuration (defaults to v2.0 OttoBlockly pinout, with v1 Legacy preset)
- Servos: Manual angle entry (0-180), interactive sliders, 90 deg homing & sweep test
- LED Matrix (MAX7219): Full ON, Clear, Row/Col scan, Expressions & Brightness (0-15)
- Buzzer: Custom frequency & duration tone testing
- Sensors: Live Ultrasonic (HC-SR04), Tilt (SW-520D), and Touch (TTP223) monitor

Companion Arduino Sketch: Bob_Tester_Firmware/Bob_Tester_Firmware.ino
"""

import json
import threading
import time
import tkinter as tk
from tkinter import messagebox, ttk

import serial
import serial.tools.list_ports

PIN_CHOICES = [f"D{i}" for i in range(2, 14)] + [f"A{i}" for i in range(0, 6)]

PRESET_V2_OTTO = {
    "YL": "D2",
    "YR": "D3",
    "RL": "D4",
    "RR": "D5",
    "BUZZER": "D13",
    "TRIG": "D8",
    "ECHO": "D9",
    "TILT": "D10",
    "TOUCH": "A0",
    "DIN": "A3",
    "CS": "A2",
    "CLK": "A1",
}

PRESET_V1_LEGACY = {
    "YL": "D2",
    "YR": "D3",
    "RL": "D4",
    "RR": "D5",
    "BUZZER": "D6",
    "TRIG": "D10",
    "ECHO": "D9",
    "TILT": "D8",
    "TOUCH": "D7",
    "DIN": "D11",
    "CS": "D12",
    "CLK": "D13",
}

PIN_LABELS = [
    ("YL", "Left Leg Servo (YL)"),
    ("YR", "Right Leg Servo (YR)"),
    ("RL", "Left Foot Servo (RL)"),
    ("RR", "Right Foot Servo (RR)"),
    ("BUZZER", "Buzzer"),
    ("TRIG", "Ultrasonic TRIG"),
    ("ECHO", "Ultrasonic ECHO"),
    ("TILT", "Tilt Sensor"),
    ("TOUCH", "Touch Sensor"),
    ("DIN", "Matrix DIN"),
    ("CS", "Matrix CS"),
    ("CLK", "Matrix CLK"),
]


def pin_name_to_num(name: str) -> int:
    name = name.strip().upper()
    if name.startswith("D"):
        return int(name[1:])
    if name.startswith("A"):
        return 14 + int(name[1:])
    return int(name)


class BobHardwareTesterApp:
    def __init__(self, root: tk.Tk):
        self.root = root
        self.root.title("INXH Robotics - Bob Hardware Tester & Servo Calibrator")
        self.root.geometry("920x740")
        self.root.minsize(840, 680)

        self.ser = None
        self.ser_lock = threading.Lock()
        self.connected = False
        self.polling_active = False

        self.port_map = {}
        self.pin_vars = {key: tk.StringVar(value=PRESET_V2_OTTO[key]) for key, _ in PIN_LABELS}

        self.servo_names = [
            ("YL", "Left Leg (YL)"),
            ("YR", "Right Leg (YR)"),
            ("RL", "Left Foot (RL)"),
            ("RR", "Right Foot (RR)"),
        ]
        self.servo_vars = []
        self.servo_entry_vars = []
        self.all_servo_entry_var = tk.StringVar(value="90")

        self.brightness_var = tk.IntVar(value=2)
        self.buzzer_freq_var = tk.StringVar(value="1500")
        self.buzzer_dur_var = tk.StringVar(value="200")

        self.live_poll_var = tk.BooleanVar(value=False)

        self._build_ui()
        self.refresh_ports()
        self.root.protocol("WM_DELETE_WINDOW", self._on_close)

    # ------------------------------------------------------------------ UI
    def _build_ui(self):
        # 1. Connection Bar
        conn_frame = ttk.LabelFrame(self.root, text="1. Serial Connection (Arduino Nano)", padding=8)
        conn_frame.pack(fill="x", padx=10, pady=(10, 5))

        ttk.Label(conn_frame, text="COM Port:").pack(side="left", padx=(0, 5))
        self.port_combo = ttk.Combobox(conn_frame, state="readonly", width=34)
        self.port_combo.pack(side="left", padx=5)

        ttk.Button(conn_frame, text="Refresh", command=self.refresh_ports).pack(side="left", padx=3)

        ttk.Label(conn_frame, text="Baud:").pack(side="left", padx=(10, 4))
        self.baud_var = tk.StringVar(value="115200")
        ttk.Combobox(
            conn_frame,
            textvariable=self.baud_var,
            values=["115200", "9600", "57600"],
            state="readonly",
            width=8,
        ).pack(side="left", padx=3)

        self.connect_btn = ttk.Button(conn_frame, text="Connect", command=self.toggle_connection)
        self.connect_btn.pack(side="left", padx=8)

        self.status_lbl = tk.Label(
            conn_frame,
            text="DISCONNECTED",
            bg="#d9534f",
            fg="white",
            font=("Segoe UI", 9, "bold"),
            padx=10,
            pady=3,
        )
        self.status_lbl.pack(side="right", padx=5)

        # 2. Configurable Pin Mapping
        pin_frame = ttk.LabelFrame(
            self.root,
            text="2. Hardware Pin Configuration (Default: v2 OttoBlockly — Change Any Pin & Click Apply)",
            padding=8,
        )
        pin_frame.pack(fill="x", padx=10, pady=5)

        grid_frame = ttk.Frame(pin_frame)
        grid_frame.pack(fill="x")

        for idx, (key, label) in enumerate(PIN_LABELS):
            r = idx // 4
            c = (idx % 4) * 2
            ttk.Label(grid_frame, text=f"{label}:").grid(row=r, column=c, sticky="e", padx=(8, 4), pady=3)
            cb = ttk.Combobox(
                grid_frame,
                textvariable=self.pin_vars[key],
                values=PIN_CHOICES,
                state="readonly",
                width=6,
            )
            cb.grid(row=r, column=c + 1, sticky="w", padx=(0, 8), pady=3)

        btn_row = ttk.Frame(pin_frame)
        btn_row.pack(fill="x", pady=(6, 0))
        ttk.Button(
            btn_row,
            text="Preset: v2 (OttoBlockly Default)",
            command=lambda: self.load_preset(PRESET_V2_OTTO, "v2 OttoBlockly"),
        ).pack(side="left", padx=4)
        ttk.Button(
            btn_row,
            text="Preset: v1 (Legacy D6-D13)",
            command=lambda: self.load_preset(PRESET_V1_LEGACY, "v1 Legacy"),
        ).pack(side="left", padx=4)
        ttk.Button(btn_row, text="Apply Pins to Arduino", command=self.apply_pins).pack(side="right", padx=4)

        # 3. Component Test Tabs
        notebook = ttk.Notebook(self.root)
        notebook.pack(fill="both", expand=True, padx=10, pady=5)

        self._build_servo_tab(notebook)
        self._build_matrix_buzzer_tab(notebook)
        self._build_sensors_tab(notebook)

        # 4. Serial Log Console
        log_frame = ttk.LabelFrame(self.root, text="Serial Monitor / Log", padding=6)
        log_frame.pack(fill="x", padx=10, pady=(2, 10))

        self.log_text = tk.Text(log_frame, height=6, state="disabled", bg="#1e1e1e", fg="#d4d4d4", font=("Consolas", 9))
        self.log_text.pack(side="left", fill="both", expand=True)

        sb = ttk.Scrollbar(log_frame, command=self.log_text.yview)
        sb.pack(side="left", fill="y")
        self.log_text.config(yscrollcommand=sb.set)

        ttk.Button(log_frame, text="Clear", command=self.clear_log).pack(side="right", padx=(6, 0), anchor="n")

    def _build_servo_tab(self, notebook: ttk.Notebook):
        tab = ttk.Frame(notebook, padding=12)
        notebook.add(tab, text="Servo Motors (Manual Angle & Homing)")

        ttk.Label(
            tab,
            text="Enter exact angle (0° to 180°) or drag slider. Default Home = 90° (safe hip range: 60°–120°).",
            font=("Segoe UI", 9, "italic"),
        ).pack(anchor="w", pady=(0, 8))

        for i, (key, title) in enumerate(self.servo_names):
            row = ttk.Frame(tab)
            row.pack(fill="x", pady=5)

            lbl_text = f"{title}:"
            ttk.Label(row, text=lbl_text, width=20).pack(side="left")

            angle_var = tk.IntVar(value=90)
            entry_var = tk.StringVar(value="90")
            self.servo_vars.append(angle_var)
            self.servo_entry_vars.append(entry_var)

            scale = tk.Scale(
                row,
                from_=0,
                to=180,
                orient="horizontal",
                variable=angle_var,
                length=320,
                showvalue=False,
                command=lambda val, idx=i: self._on_servo_slider(idx, val),
            )
            scale.pack(side="left", padx=8)

            ent = ttk.Entry(row, textvariable=entry_var, width=6, justify="center")
            ent.pack(side="left", padx=4)
            ent.bind("<Return>", lambda e, idx=i: self.set_servo_from_entry(idx))

            ttk.Label(row, text="°").pack(side="left", padx=(0, 6))
            ttk.Button(row, text="Set Angle", command=lambda idx=i: self.set_servo_from_entry(idx)).pack(
                side="left", padx=3
            )
            ttk.Button(row, text="90° Home", command=lambda idx=i: self.set_servo_angle(idx, 90)).pack(
                side="left", padx=3
            )

        ttk.Separator(tab, orient="horizontal").pack(fill="x", pady=12)

        all_row = ttk.Frame(tab)
        all_row.pack(fill="x", pady=4)
        ttk.Label(all_row, text="All 4 Servos Angle:", width=20).pack(side="left")
        all_ent = ttk.Entry(all_row, textvariable=self.all_servo_entry_var, width=7, justify="center")
        all_ent.pack(side="left", padx=6)
        all_ent.bind("<Return>", lambda e: self.set_all_servos_from_entry())
        ttk.Button(all_row, text="Set All", command=self.set_all_servos_from_entry).pack(side="left", padx=4)
        ttk.Button(all_row, text="Home All (90°)", command=self.home_all_servos).pack(side="left", padx=8)
        ttk.Button(all_row, text="Run Sweep Test (60°-120°)", command=self.sweep_servos).pack(side="left", padx=8)
        ttk.Button(all_row, text="Relax / Detach Servos (0mA)", command=lambda: self.send_cmd("SV_DETACH")).pack(side="left", padx=8)

    def _build_matrix_buzzer_tab(self, notebook: ttk.Notebook):
        tab = ttk.Frame(notebook, padding=12)
        notebook.add(tab, text="LED Matrix (MAX7219) & Buzzer")

        # Matrix section
        mx_frame = ttk.LabelFrame(tab, text="MAX7219 8x8 LED Matrix Test", padding=10)
        mx_frame.pack(fill="x", pady=(0, 10))

        top_mx = ttk.Frame(mx_frame)
        top_mx.pack(fill="x", pady=(0, 8))
        ttk.Label(top_mx, text="Brightness (0–15):").pack(side="left")
        tk.Scale(
            top_mx,
            from_=0,
            to=15,
            orient="horizontal",
            variable=self.brightness_var,
            length=200,
        ).pack(side="left", padx=8)
        ttk.Button(
            top_mx,
            text="Set Brightness",
            command=lambda: self.send_cmd(f"MX:INT:{self.brightness_var.get()}"),
        ).pack(side="left", padx=6)

        btn_grid = ttk.Frame(mx_frame)
        btn_grid.pack(fill="x")
        matrix_cmds = [
            ("All LEDs ON", "MX:FILL"),
            ("Clear (OFF)", "MX:CLEAR"),
            ("Row/Col Scan", "MX:SCAN"),
            ("Heart", "MX:EXP:HEART"),
            ("Smile", "MX:EXP:SMILE"),
            ("Happy", "MX:EXP:HAPPY"),
            ("Sad", "MX:EXP:SAD"),
            ("Angry", "MX:EXP:ANGRY"),
            ("Cross (X)", "MX:EXP:CROSS"),
            ("Square", "MX:EXP:SQUARE"),
        ]
        for idx, (label, cmd) in enumerate(matrix_cmds):
            ttk.Button(btn_grid, text=label, width=15, command=lambda c=cmd: self.send_cmd(c)).grid(
                row=idx // 5, column=idx % 5, padx=4, pady=4
            )

        # Buzzer section
        bz_frame = ttk.LabelFrame(tab, text="Piezo Buzzer Tone Test", padding=10)
        bz_frame.pack(fill="x")

        bz_row = ttk.Frame(bz_frame)
        bz_row.pack(fill="x")
        ttk.Label(bz_row, text="Frequency (Hz):").pack(side="left")
        ttk.Entry(bz_row, textvariable=self.buzzer_freq_var, width=8, justify="center").pack(side="left", padx=6)
        ttk.Label(bz_row, text="Duration (ms):").pack(side="left", padx=(10, 0))
        ttk.Entry(bz_row, textvariable=self.buzzer_dur_var, width=8, justify="center").pack(side="left", padx=6)
        ttk.Button(bz_row, text="Play Tone", command=self.play_buzzer).pack(side="left", padx=8)
        ttk.Button(bz_row, text="Stop Tone", command=lambda: self.send_cmd("BZ_OFF")).pack(side="left", padx=4)

        preset_row = ttk.Frame(bz_frame)
        preset_row.pack(fill="x", pady=(8, 0))
        ttk.Label(preset_row, text="Quick Tones:").pack(side="left", padx=(0, 6))
        for f in [500, 1000, 1500, 2000, 2500]:
            ttk.Button(
                preset_row,
                text=f"{f} Hz",
                command=lambda freq=f: self.send_cmd(f"BZ:{freq}:150"),
            ).pack(side="left", padx=3)

    def _build_sensors_tab(self, notebook: ttk.Notebook):
        tab = ttk.Frame(notebook, padding=12)
        notebook.add(tab, text="Sensors Live Monitor (Sonar, Tilt, Touch)")

        ctrl = ttk.Frame(tab)
        ctrl.pack(fill="x", pady=(0, 12))
        ttk.Button(ctrl, text="Read Sensors Once", command=self.read_sensors_once).pack(side="left", padx=4)
        ttk.Checkbutton(
            ctrl,
            text="Live Auto-Read (every 250 ms)",
            variable=self.live_poll_var,
            command=self.toggle_live_poll,
        ).pack(side="left", padx=12)

        # Sonar
        sonar_f = ttk.LabelFrame(tab, text="HC-SR04 Ultrasonic Sensor", padding=10)
        sonar_f.pack(fill="x", pady=5)
        self.sonar_lbl = ttk.Label(sonar_f, text="Distance: -- cm (-- in)", font=("Segoe UI", 12, "bold"))
        self.sonar_lbl.pack(anchor="w", pady=(0, 6))
        self.sonar_bar = ttk.Progressbar(sonar_f, maximum=100, length=500, mode="determinate")
        self.sonar_bar.pack(fill="x")

        # Tilt & Touch
        io_row = ttk.Frame(tab)
        io_row.pack(fill="x", pady=10)

        tilt_f = ttk.LabelFrame(io_row, text="SW-520D Tilt Sensor", padding=10)
        tilt_f.pack(side="left", fill="both", expand=True, padx=(0, 6))
        self.tilt_badge = tk.Label(
            tilt_f, text="UNKNOWN", bg="#6c757d", fg="white", font=("Segoe UI", 11, "bold"), pady=10
        )
        self.tilt_badge.pack(fill="x")

        touch_f = ttk.LabelFrame(io_row, text="TTP223 Capacitive Touch", padding=10)
        touch_f.pack(side="left", fill="both", expand=True, padx=(6, 0))
        self.touch_badge = tk.Label(
            touch_f, text="UNKNOWN", bg="#6c757d", fg="white", font=("Segoe UI", 11, "bold"), pady=10
        )
        self.touch_badge.pack(fill="x")

    # ------------------------------------------------------------------ Serial
    def log(self, msg: str):
        self.log_text.config(state="normal")
        self.log_text.insert("end", f"{msg}\n")
        self.log_text.see("end")
        self.log_text.config(state="disabled")

    def clear_log(self):
        self.log_text.config(state="normal")
        self.log_text.delete("1.0", "end")
        self.log_text.config(state="disabled")

    def refresh_ports(self):
        ports = list(serial.tools.list_ports.comports())
        self.port_map = {}
        items = []
        preferred_idx = 0
        for idx, p in enumerate(ports):
            label = f"{p.device} - {p.description}"
            items.append(label)
            self.port_map[label] = p.device
            desc = (p.description or "").upper()
            if any(k in desc for k in ("ARDUINO", "CH340", "FT232", "USB SERIAL")):
                preferred_idx = idx
        self.port_combo["values"] = items
        if items:
            self.port_combo.current(preferred_idx)
        else:
            self.port_combo.set("")
        self.log(f"[Ports] Found {len(items)} serial port(s).")

    def toggle_connection(self):
        if self.connected:
            self.disconnect()
        else:
            self.connect()

    def connect(self):
        sel = self.port_combo.get()
        if not sel or sel not in self.port_map:
            messagebox.showwarning("No COM Port", "Please select a valid COM port first (click Refresh).")
            return
        port = self.port_map[sel]
        baud = int(self.baud_var.get())
        try:
            self.ser = serial.Serial(port, baud, timeout=1.0)
        except serial.SerialException as e:
            messagebox.showerror(
                "Connection Failed",
                f"Could not open {port}:\n{e}\n\nClose Arduino IDE Serial Monitor or other apps using {port}.",
            )
            return

        self.connected = True
        self.connect_btn.config(text="Disconnect")
        self.status_lbl.config(text=f"CONNECTED ({port})", bg="#28a745")
        self.log(f"[Serial] Opened {port} at {baud} baud. Waiting for Arduino reset...")

        def _handshake():
            time.sleep(1.6)
            if not self.connected:
                return
            with self.ser_lock:
                try:
                    self.ser.reset_input_buffer()
                except Exception:
                    pass
            self.root.after(0, self.apply_pins)

        threading.Thread(target=_handshake, daemon=True).start()

    def disconnect(self):
        self.live_poll_var.set(False)
        self.polling_active = False
        self.connected = False
        with self.ser_lock:
            if self.ser and self.ser.is_open:
                try:
                    self.ser.close()
                except Exception:
                    pass
            self.ser = None
        self.connect_btn.config(text="Connect")
        self.status_lbl.config(text="DISCONNECTED", bg="#d9534f")
        self.log("[Serial] Disconnected.")

    def send_cmd(self, cmd: str, expect_reply: bool = True):
        if not self.connected or not self.ser or not self.ser.is_open:
            self.log(f"[Offline] Not connected. Command skipped: {cmd}")
            return None

        def _worker():
            reply = None
            with self.ser_lock:
                try:
                    self.ser.reset_input_buffer()
                    self.ser.write(f"{cmd}\n".encode("utf-8"))
                    self.ser.flush()
                    if expect_reply:
                        reply = self.ser.readline().decode("utf-8", errors="ignore").strip()
                except Exception as e:
                    self.root.after(0, lambda err=e: self.log(f"[Serial Error] {err}"))
                    return
            if reply:
                self.root.after(0, lambda r=reply, c=cmd: self.log(f">> {c}   |   << {r}"))
            else:
                self.root.after(0, lambda c=cmd: self.log(f">> {c}"))

        threading.Thread(target=_worker, daemon=True).start()

    # ------------------------------------------------------------------ Actions
    def load_preset(self, preset: dict, name: str):
        for key, val in preset.items():
            self.pin_vars[key].set(val)
        self.log(f"[Pins] Loaded {name} preset. Click 'Apply Pins to Arduino' if connected.")

    def apply_pins(self):
        pin_nums = [str(pin_name_to_num(self.pin_vars[key].get())) for key, _ in PIN_LABELS]
        self.send_cmd("PINS:" + ",".join(pin_nums))

    def _on_servo_slider(self, idx: int, val: str):
        angle = int(float(val))
        self.servo_entry_vars[idx].set(str(angle))
        if self.connected:
            self.send_cmd(f"SV:{idx}:{angle}", expect_reply=False)

    def set_servo_angle(self, idx: int, angle: int):
        angle = max(0, min(180, int(angle)))
        self.servo_vars[idx].set(angle)
        self.servo_entry_vars[idx].set(str(angle))
        self.send_cmd(f"SV:{idx}:{angle}")

    def set_servo_from_entry(self, idx: int):
        try:
            angle = int(self.servo_entry_vars[idx].get().strip())
        except ValueError:
            messagebox.showerror("Invalid Angle", "Please enter a whole number between 0 and 180.")
            return
        if not 0 <= angle <= 180:
            messagebox.showerror("Out of Range", "Servo angle must be between 0 and 180 degrees.")
            return
        self.set_servo_angle(idx, angle)

    def set_all_servos_from_entry(self):
        try:
            angle = int(self.all_servo_entry_var.get().strip())
        except ValueError:
            messagebox.showerror("Invalid Angle", "Please enter a whole number between 0 and 180.")
            return
        if not 0 <= angle <= 180:
            messagebox.showerror("Out of Range", "Servo angle must be between 0 and 180 degrees.")
            return
        for idx in range(4):
            self.servo_vars[idx].set(angle)
            self.servo_entry_vars[idx].set(str(angle))
        self.send_cmd(f"SV:ALL:{angle}")

    def home_all_servos(self):
        for idx in range(4):
            self.servo_vars[idx].set(90)
            self.servo_entry_vars[idx].set("90")
        self.all_servo_entry_var.set("90")
        self.send_cmd("SV_HOME")

    def sweep_servos(self):
        self.send_cmd("SV_SWEEP")

    def play_buzzer(self):
        try:
            freq = max(31, min(20000, int(self.buzzer_freq_var.get().strip())))
            dur = max(10, min(5000, int(self.buzzer_dur_var.get().strip())))
        except ValueError:
            messagebox.showerror("Invalid Input", "Frequency and Duration must be numbers.")
            return
        self.send_cmd(f"BZ:{freq}:{dur}")

    def read_sensors_once(self):
        if not self.connected or not self.ser or not self.ser.is_open:
            self.log("[Offline] Connect to Arduino first to read sensors.")
            return

        def _poll():
            line = ""
            with self.ser_lock:
                try:
                    self.ser.reset_input_buffer()
                    self.ser.write(b"READ\n")
                    self.ser.flush()
                    line = self.ser.readline().decode("utf-8", errors="ignore").strip()
                except Exception as e:
                    self.root.after(0, lambda err=e: self.log(f"[Sensor Read Error] {err}"))
                    return
            if line.startswith("{") and line.endswith("}"):
                try:
                    data = json.loads(line)
                    self.root.after(0, lambda d=data: self._update_sensor_ui(d))
                except json.JSONDecodeError:
                    pass

        threading.Thread(target=_poll, daemon=True).start()

    def _update_sensor_ui(self, data: dict):
        sonar = float(data.get("sonar", -1.0))
        tilt = int(data.get("tilt", 0))
        touch = int(data.get("touch", 0))

        if sonar < 0:
            self.sonar_lbl.config(text="Distance: Out of Range / No Echo")
            self.sonar_bar["value"] = 0
        else:
            inches = sonar / 2.54
            self.sonar_lbl.config(text=f"Distance: {sonar:.1f} cm ({inches:.1f} in)")
            self.sonar_bar["value"] = min(100, sonar)

        if tilt == 1:
            self.tilt_badge.config(text="TILTED / FALLEN (HIGH)", bg="#d9534f")
        else:
            self.tilt_badge.config(text="UPRIGHT (LOW)", bg="#28a745")

        if touch == 1:
            self.touch_badge.config(text="TOUCHED (HIGH)", bg="#0275d8")
        else:
            self.touch_badge.config(text="RELEASED (LOW)", bg="#6c757d")

    def toggle_live_poll(self):
        self.polling_active = self.live_poll_var.get()
        if self.polling_active:
            self._schedule_poll()

    def _schedule_poll(self):
        if not self.polling_active or not self.connected:
            self.live_poll_var.set(False)
            self.polling_active = False
            return
        self.read_sensors_once()
        self.root.after(250, self._schedule_poll)

    def _on_close(self):
        self.disconnect()
        self.root.destroy()


if __name__ == "__main__":
    root = tk.Tk()
    app = BobHardwareTesterApp(root)
    root.mainloop()
