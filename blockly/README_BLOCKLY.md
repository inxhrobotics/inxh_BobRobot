# 🧩 INXH Bob Robot - Visual Block-Based Coding (KG to Primary School)

This extension enables young students (Kindergarten to Grade 6) to program the **INXH Bob Biped Robot** using visual drag-and-drop code blocks in **Otto Blockly**, **BlocklyDuino**, or **Open Roberta**!

---

## 📥 Recommended Software Downloads for Windows

### 1. **Otto Blockly (Recommended Desktop App)**
- **Download**: [ottodiy.com/blockly](https://www.ottodiy.com/blockly) or GitHub [OttoBlockly/releases](https://github.com/OttoDIY/OttoBlockly/releases)
- **Features**: Built-in visual blocks for biped walking, dancing, matrix faces, buzzer tunes, touch petting, and ultrasonic sonar!
- **Board Setup**: Select **Arduino Nano** or **Arduino Uno** -> Select COM Port -> Drag Blocks -> Click Upload!

### 2. **Open Roberta Lab (Web-Based / No Install Required)**
- **Website**: [lab.open-roberta.org](https://lab.open-roberta.org/)
- **Setup**: Select **Arduino / Otto** -> Program visual blocks directly in your Google Chrome or Edge browser!

---

## 🎨 Visual Block Categories & Colors

| Category | Color | Blocks Included |
| :--- | :--- | :--- |
| **🦵 Motion** | Amber (`#FFAB00`) | `Bob Home Legs`, `Bob Walk [Forward/Backward]`, `Bob Turn [Left/Right]`, `Bob Perform Dance` |
| **😃 Expressions** | Green (`#40BF40`) | `Bob Show Expression [Happy/Heart/Wink/Surprise/Sad/Angry/Sleep/Neutral]` |
| **🎵 Sounds** | Purple (`#9966FF`) | `Bob Play Sound [Connection/Happy/Sad/Surprise/Alarm]` |
| **📡 Sensors** | Pink (`#FF6680`) | `Is Head Touch Switch Pressed?`, `Is Robot Tilted or Fallen?`, `Read Ultrasonic Sonar Distance (cm)` |

---

## 🎓 Primary School Lesson Plan (Tier 1 Visual Coding)

### **Lesson B01: Hello Bob!**
- **Objective**: Program Bob to greet the class.
- **Blocks**: `[On Start] -> [Bob Show Expression: Happy Face] -> [Bob Play Sound: Happy Chime]`.

### **Lesson B02: Biped Parade & Dance**
- **Objective**: Program Bob to walk and celebrate.
- **Blocks**: `[Bob Walk Forward 3 steps] -> [Bob Turn Right 2 steps] -> [Bob Perform Full Dance Routine]`.

### **Lesson B03: Interactive Pet Robot**
- **Objective**: Program Bob to react when students pet his head.
- **Blocks**: `[IF Is Head Touch Switch Pressed? THEN [Bob Show Expression: Heart Eyes] -> [Bob Perform Dance]]`.

### **Lesson B04: Cyber Guard Alarm**
- **Objective**: Program Bob to detect obstacles or tumbling.
- **Blocks**: `[IF Read Ultrasonic Sonar Distance < 15cm THEN [Bob Show Expression: Angry Alert] -> [Bob Play Sound: Alarm Siren]]`.
