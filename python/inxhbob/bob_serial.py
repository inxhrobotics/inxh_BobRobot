import time
import json
import serial
import serial.tools.list_ports

class BobRobotSerial:
    """
    High-level Python driver for communicating with Bob Robot's Arduino Serial Bridge (115200 Baud).
    Includes automatic port detection, graceful exception handling, and offline simulation fallback.
    """

    def __init__(self, port=None, baudrate=115200, timeout=1.0):
        self.port = port
        self.baudrate = baudrate
        self.timeout = timeout
        self.ser = None
        self.is_connected = False

        if self.port is None:
            self.port = self.auto_detect_port()

        if self.port:
            self.is_connected = self.connect()

    def auto_detect_port(self):
        """Auto-detects connected Arduino COM port."""
        try:
            ports = list(serial.tools.list_ports.comports())
            for p in ports:
                if "Arduino" in p.description or "CH340" in p.description or "USB Serial" in p.description or "FT232" in p.description:
                    print(f"[inxhbob] Auto-detected Bob Robot on port: {p.device}")
                    return p.device
            if ports:
                print(f"[inxhbob] Using fallback COM port: {ports[0].device}")
                return ports[0].device
        except Exception as e:
            pass
        print("[inxhbob] Warning: No COM port detected. Please specify port manually (e.g. port='COM3').")
        return None

    def connect(self):
        """Establishes Serial Connection with Bob Robot."""
        if not self.port:
            return False
        try:
            self.ser = serial.Serial(self.port, self.baudrate, timeout=self.timeout)
            time.sleep(1.5) # Allow serial bridge stabilization
            print(f"[inxhbob] Connected successfully to Bob Robot on {self.port} at {self.baudrate} baud!")
            return True
        except serial.SerialException as e:
            print(f"\n[inxhbob] COM PORT BUSY NOTICE ({self.port}):")
            print(f"  -> Arduino IDE Serial Monitor or Thonny backend is occupying {self.port}.")
            print("  -> Please close Arduino IDE Serial Monitor or click Stop (Ctrl+F2) in Thonny.")
            print("  -> [Running in Vision Preview Mode]\n")
            self.ser = None
            return False
        except Exception as e:
            print(f"[inxhbob] Connection Error on {self.port}: {e}")
            self.ser = None
            return False

    def send_command(self, cmd):
        """Sends raw command string to Arduino over Serial if connected."""
        if self.ser and self.ser.is_open:
            try:
                full_cmd = f"{cmd}\n"
                self.ser.write(full_cmd.encode('utf-8'))
                self.ser.flush()
            except Exception as e:
                pass

    def display_number(self, digit):
        """Displays digit 0 to 9 on MAX7219 Matrix."""
        digit = max(0, min(9, int(digit)))
        self.send_command(f"N:{digit}")

    def show_expression(self, expression):
        """
        Displays Facial Expression on MAX7219 Matrix.
        Expressions: 'HAPPY', 'SAD', 'WINK', 'SURPRISE', 'HEART', 'ANGRY', 'SLEEP', 'NEUTRAL'
        """
        self.send_command(f"E:{expression.upper()}")

    def play_sound(self, sound):
        """
        Plays Sound Effect / Tone on Piezo Buzzer.
        Sounds: 'BEEP', 'HAPPY', 'SAD', 'SURPRISE', 'ALARM'
        """
        self.send_command(f"S:{sound.upper()}")

    def execute_motion(self, motion):
        """
        Executes Bipedal Gait / Motion.
        Motions: 'WALK_FWD', 'WALK_BWD', 'TURN_L', 'TURN_R', 'DANCE', 'HOME'
        """
        self.send_command(f"M:{motion.upper()}")

    def read_sensors(self):
        """
        Queries Bob's hardware sensors (Touch, Tilt, HC-SR04 Sonar) and returns dict:
        {'touch': 0/1, 'tilt': 0/1, 'sonar': float_cm}
        """
        if not self.ser or not self.ser.is_open:
            return {'touch': 0, 'tilt': 0, 'sonar': 25.0} # Offline preview fallback

        try:
            self.ser.reset_input_buffer()
            self.send_command("R:SENSORS")
            
            # Read response line from Arduino (blocking up to timeout)
            line = self.ser.readline().decode('utf-8', errors='ignore').strip()
            if line.startswith("{") and line.endswith("}"):
                return json.loads(line)
        except Exception as e:
            pass
        return {'touch': 0, 'tilt': 0, 'sonar': 25.0}

    def close(self):
        """Safely closes serial connection and releases COM port."""
        if self.ser and self.ser.is_open:
            try:
                self.ser.flush()
                self.ser.close()
                print("[inxhbob] Serial connection closed cleanly.")
            except Exception as e:
                pass

    def __del__(self):
        """Destructor releasing COM port handle."""
        self.close()
