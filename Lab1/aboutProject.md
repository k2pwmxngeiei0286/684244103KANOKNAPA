# 📚 โครงการพัฒนาระบบทดสอบตรรกศาสตร์ประพจน์ (Propositional Logic Testing System)
**รายวิชา:** โครงสร้างไม่ต่อเนื่องและตรรกศาสตร์ (Discrete Mathematics & Propositional Logic)  
**ไฟล์โปรแกรมหลัก:** `Lab1 Propositional Logic Testing.cpp`  
**สถานะ:** เสร็จสมบูรณ์พร้อมใช้งาน (Production-Ready)  

---

## 🎯 1. บทนำและวัตถุประสงค์ (Project Overview & Purpose)

โปรเจกต์นี้พัฒนาขึ้นเพื่อเป็นเครื่องมือจำลองและทดสอบการคำนวณทางตรรกศาสตร์ประพจน์ (Propositional Logic) ตามเนื้อหาในตำราเรียนวิชาคณิตศาสตร์ไม่ต่อเนื่องและวิทยาการคอมพิวเตอร์ โดยมีจุดประสงค์หลักดังนี้:
1. **การศึกษาและการเรียนรู้ (Educational Tool):** ช่วยให้ผู้เรียนระดับเริ่มต้นสามารถเห็นภาพการทำงานของตัวเชื่อมตรรกศาสตร์ (Logical Connectives) ผ่านตารางค่าความจริง (Truth Tables) ได้อย่างชัดเจน
2. **การทดสอบความสมมูลทางตรรกศาสตร์ (Logical Equivalence Verification):** มีระบบตรวจสอบว่ารูปแบบประพจน์สองรูปแบบสมมูลกันหรือไม่ในทุกกรณี เช่น กฎของเดอมอร์แกน (De Morgan's Laws), กฎการแจกแจง (Distributive Laws) เป็นต้น
3. **การวิเคราะห์ประเภทของประพจน์ (Proposition Classification):** ตรวจสอบและจำแนกนิพจน์ตรรกศาสตร์ว่าเป็น:
   - **สัจนิรันดร์ (Tautology):** ประพจน์ที่เป็นจริงทุกกรณี ($T$)
   - **ข้อขัดแย้ง (Contradiction / Fallacy):** ประพจน์ที่เป็นเท็จทุกกรณี ($F$)
   - **คอนทินเจนซี (Contingency):** ประพจน์ที่มีโอกาสเป็นได้ทั้งจริงและเท็จขึ้นอยู่กับค่าความจริงของตัวแปราย่อย
4. **การเสริมสร้างความปลอดภัยและความทนทานของซอฟต์แวร์ (Robustness & Security):** ออกแบบระบบตรวจสอบข้อมูลนำเข้า (Safe Input Validation) เพื่อป้องกันข้อผิดพลาดกรณีผู้ใช้กรอกข้อมูลผิดประเภท

---

## 🏗️ 2. สถาปัตยกรรมและโครงสร้างโมดูล (System Architecture)

โปรแกรมถูกออกแบบโดยใช้หลักการ **Modular Programming** โดยแยกความรับผิดชอบของแต่ละส่วนออกจากกันอย่างชัดเจน (Separation of Concerns):

```mermaid
flowchart TD
    subgraph UI_Layer ["🖥️ Presentation & Console UI Layer"]
        Menu["mainMenu(): แสดงตัวเลือกและรับคำสั่ง"]
        InputVal["getSafeChoice() / getSafeBool(): ดักจับข้อผิดพลาดการป้อนข้อมูล"]
        Display["printTruthTable(): จัดรูปแบบตาราง ASCII"]
    end

    subgraph Logic_Engine ["⚡ Propositional Logic Engine"]
        GateBasic["Basic Gates: NOT, AND, OR, XOR"]
        GateAdv["Advanced Operators: IMPLIES, IFF, NAND, NOR"]
        EquivEngine["Equivalence Checker: เปรียบเทียบผลลัพธ์ทุก State"]
        TautologyEngine["Tautology & Contradiction Analyzer"]
    end

    subgraph App_Flow ["🔄 Application Flow"]
        InputVal --> Menu
        Menu -->|Option 1| Display
        Menu -->|Option 2| GateBasic & GateAdv
        Menu -->|Option 3| EquivEngine
        Menu -->|Option 4| TautologyEngine
        Menu -->|Option 5| Quiz["Interactive Practice & Quiz Mode"]
    end
```

### รายละเอียดของแต่ละโมดูล:
- **Core Logic Operators:** ฟังก์ชันตรรกศาสตร์พื้นฐานที่คืนค่าเป็น `bool` (`true` หรือ `false`)
- **Truth Table Formatter:** ฟังก์ชันที่จัดรูปแบบการแสดงผลตารางค่าความจริง ให้อยู่ในตาราง ASCII ที่อ่านง่าย พร้อมสัญลักษณ์ `T` และ `F`
- **Equivalence & Property Verifier:** โมดูลลูปตรวจสอบตรรกศาสตร์ผ่านทุกชุดค่าความจริงที่เป็นไปได้ ($2^n$ กรณี)
- **Safe Input Controller:** ป้องกันปัญหา Infinite Loop และ Crash จาก Buffer Overflow เมื่อผู้ใช้ใส่ค่าที่ไม่ใช่ตัวเลข

---

## 📖 3. ทฤษฎีตรรกศาสตร์ที่นำมาประยุกต์ใช้ (Theoretical Foundations)

### 3.1 ตัวเชื่อมตรรกศาสตร์ในตำราเรียน (Logical Connectives)

| ชื่อตัวเชื่อม (Operator) | สัญลักษณ์สากล | สัญลักษณ์ในโค้ด C++ | นิยามความหมาย |
|---|:---:|:---:|---|
| **NOT (นิเสธ)** | $\neg P$ หรือ $\sim P$ | `!P` | ค่าความจริงตรงกันข้ามกับ $P$ |
| **AND (และ)** | $P \land Q$ | `P && Q` | จริงเฉพาะกรณีที่ $P$ และ $Q$ เป็นจริงทั้งคู่ |
| **OR (หรือ)** | $P \lor Q$ | `P \|\| Q` | เท็จเฉพาะกรณีที่ $P$ และ $Q$ เป็นเท็จทั้งคู่ |
| **IMPLICATION (ถ้า...แล้ว)** | $P \rightarrow Q$ | `!P \|\| Q` | เท็จเพียงกรณีเดียวคือ $P$ เป็นจริง แต่ $Q$ เป็นเท็จ |
| **BICONDITIONAL (ก็ต่อเมื่อ)** | $P \leftrightarrow Q$ | `P == Q` | จริงเมื่อทั้งสองมีค่าความจริงเหมือนกัน |
| **XOR (หรือแบบตัดกัน)** | $P \oplus Q$ | `P != Q` | จริงเมื่อค่าความจริงต่างกันเพียงตัวเดียว |
| **NAND (แนนด์)** | $\neg(P \land Q)$ | `!(P && Q)` | นิเสธของผลลัพธ์ AND |
| **NOR (นอร์)** | $\neg(P \lor Q)$ | `!(P \|\| Q)` | นิเสธของผลลัพธ์ OR |

### 3.2 ตารางค่าความจริงสรุป (Master Truth Table)

| $P$ | $Q$ | $\neg P$ | $P \land Q$ | $P \lor Q$ | $P \rightarrow Q$ | $P \leftrightarrow Q$ | $P \oplus Q$ | $\text{NAND}$ | $\text{NOR}$ |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **T** | **T** | F | **T** | **T** | **T** | **T** | F | F | F |
| **T** | **F** | F | F | **T** | F | F | **T** | **T** | F |
| **F** | **T** | T | F | **T** | **T** | F | **T** | **T** | F |
| **F** | **F** | T | F | F | **T** | **T** | F | **T** | **T** |

### 3.3 กฎการสมมูลที่สำคัญ (Key Logical Equivalences)
1. **กฎของเดอมอร์แกน (De Morgan's Laws):**
   - $\neg(P \land Q) \equiv \neg P \lor \neg Q$
   - $\neg(P \lor Q) \equiv \neg P \land \neg Q$
2. **การแปลงเงื่อนไขเป็นหรือ (Material Implication):**
   - $P \rightarrow Q \equiv \neg P \lor Q$
3. **แย้งสลับที่ (Contrapositive Law):**
   - $P \rightarrow Q \equiv \neg Q \rightarrow \neg P$
4. **เงื่อนไขสองทาง (Biconditional Equivalence):**
   - $P \leftrightarrow Q \equiv (P \rightarrow Q) \land (Q \rightarrow P)$

---

## 💻 4. คู่มือการคอมไพล์และเรียกใช้งาน (How to Compile & Run)

### 4.1 การคอมไพล์ผ่าน Command Prompt / PowerShell
ใช้คอมไพเลอร์ MinGW / GCC:
```powershell
# ไปยังโฟลเดอร์โปรเจกต์
cd "C:\2Cs1_2026\684244103KANOKNAPA"

# คอมไพล์ไฟล์ด้วยคำสั่ง g++
& "C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe" -std=c++11 -Wall "Lab1 Propositional Logic Testing.cpp" -o "Lab1_Logic_Test.exe"

# รันโปรแกรม
.\Lab1_Logic_Test.exe
```

### 4.2 การรันผ่าน IDE (Dev-C++ หรือ VS Code)
1. เปิดโปรแกรม **Dev-C++** หรือ **VS Code**
2. เลือก `File` -> `Open` แล้วเปิดไฟล์ `Lab1 Propositional Logic Testing.cpp`
3. กดปุ่ม `F9` (Compile & Run ใน Dev-C++) หรือกด `Run C/C++ File` ใน VS Code

---

## 🛡️ 5. มาตรฐานความปลอดภัยและการพัฒนา (Best Practices & Security)

1. **Input Validation & Stream Protection:**
   - ใช้ `std::cin.fail()` ตรวจสอบกรณีผู้ใช้พิมพ์ตัวอักษรแทนตัวเลข
   - สั่ง `std::cin.clear()` และ `std::cin.ignore(10000, '\n')` เพื่อเคลียร์ Input Buffer ป้องกันโปรแกรมวนลูปไม่รู้จบ (Denial of Service / Infinite Loop)
2. **No Memory Leak:**
   - ไม่มีการจัดสรรหน่วยความจำแบบไดนามิกด้วย `new` หรือ `malloc` โดยไม่จำเป็น ตัวแปรทั้งหมดถูกจัดการบน Stack Memory อย่างปลอดภัย
3. **Beginner-Friendly Code Architecture:**
   - แยกฟังก์ชันย่อยเป็นระเบียบ ชื่อฟังก์ชันสื่อความหมายชัดเจน
   - มีคอมเมนต์อธิบายรายละเอียดเป็นภาษาไทยทุกจุดสำคัญ
4. **Platform Independence:**
   - ใช้ไลบรารีมาตรฐาน C++ Standard Library (`<iostream>`, `<iomanip>`, `<string>`, `<vector>`) สามารถนำไปรันบนระบบปฏิบัติการใดก็ได้ (Windows, macOS, Linux)

---

## 👥 ข้อมูลผู้จัดทำ (Developer Info)
- **โฟลเดอร์งาน:** `C:\2Cs1_2026\684244103KANOKNAPA`
- **ระบบปฏิบัติการ:** Windows
- **เครื่องมือที่รองรับ:** MinGW GCC 4.9.2+ / Dev-C++ / Visual Studio Code
