/**
 * ============================================================================
 * ชื่อไฟล์: Lab1 Propositional Logic Testing.cpp
 * วัตถุประสงค์: โปรแกรมทดสอบและจำลองตรรกศาสตร์ประพจน์ (Propositional Logic)
 *              ครอบคลุมตัวเชื่อมตรรกศาสตร์ทุกประเภทในตำราเรียน, ตารางค่าความจริง,
 *              การตรวจสอบความสมมูล (Logical Equivalence), และสัจนิรันดร์ (Tautology)
 * ผู้พัฒนา: Senior Software Engineer (ร่วมกับนักศึกษา)
 * มาตรฐาน: C++11 ขึ้นไป, Beginner-Friendly, Clean Code, Safe Input Handling
 * ============================================================================
 */

#include <iostream>
#include <iomanip>

#include <string>
#include <vector>
#include <limits>

using namespace std;

// ============================================================================
// หมวดที่ 1: ฟังก์ชันตัวเชื่อมตรรกศาสตร์พื้นฐานและขั้นสูง (Logic Operators)
// ============================================================================

/**
 * 1. นิเสธ (NOT : ~P หรือ !P)
 * นิยาม: กลับค่าความจริงจาก จริง เป็น เท็จ หรือจาก เท็จ เป็น จริง
 */
bool logicNOT(bool p)
{
    return !p;
}

/**
 * 2. และ (AND : P ^ Q)
 * นิยาม: เป็นจริง (T) เฉพาะเมื่อทั้ง P และ Q เป็นจริงทั้งคู่
 */
bool logicAND(bool p, bool q)
{
    return p && q;
}

/**
 * 3. หรือ (OR : P v Q)
 * นิยาม: เป็นเท็จ (F) เฉพาะเมื่อทั้ง P และ Q เป็นเท็จทั้งคู่
 */
bool logicOR(bool p, bool q)
{
    return p || q;
}

/**
 * 4. ถ้า...แล้ว / เงื่อนไข (IMPLICATION : P -> Q)
 * นิยาม: เป็นเท็จ (F) เพียงกรณีเดียวคือ P เป็นจริง แต่ Q เป็นเท็จ
 * สูตรสมมูล: (~P v Q)
 */
bool logicIMPLIES(bool p, bool q)
{
    return !p || q;
}

/**
 * 5. ก็ต่อเมื่อ / เงื่อนไขสองทาง (BICONDITIONAL : P <-> Q)
 * นิยาม: เป็นจริง (T) เมื่อ P และ Q มีค่าความจริงเหมือนกัน
 * สูตรสมมูล: (P == Q) หรือ (P -> Q) ^ (Q -> P)
 */
bool logicIFF(bool p, bool q)
{
    return p == q;
}

/**
 * 6. หรือแบบตัดกัน (EXCLUSIVE OR / XOR : P (+) Q)
 * นิยาม: เป็นจริง (T) เมื่อ P และ Q มีค่าความจริงต่างกัน
 */
bool logicXOR(bool p, bool q)
{
    return p != q;
}

/**
 * 7. แนนด์ (NAND : ~(P ^ Q))
 * นิยาม: ตรงกันข้ามกับ AND (เป็นเท็จกรณีเดียวเมื่อทั้งคู่เป็นจริง)
 */
bool logicNAND(bool p, bool q)
{
    return !(p && q);
}

/**
 * 8. นอร์ (NOR : ~(P v Q))
 * นิยาม: ตรงกันข้ามกับ OR (เป็นจริงกรณีเดียวเมื่อทั้งคู่เป็นเท็จ)
 */
bool logicNOR(bool p, bool q)
{
    return !(p || q);
}

// ============================================================================
// หมวดที่ 2: ฟังก์ชันตัวช่วยด้านการแสดงผลและแปลงค่า (Helper Functions)
// ============================================================================

/**
 * แปลงค่าความจริงแบบบูลีน (bool) ให้เป็นตัวอักษร 'T' หรือ 'F'
 */
char boolToChar(bool val)
{
    return val ? 'T' : 'F';
}

/**
 * แปลงค่าความจริงแบบบูลีน (bool) ให้เป็นข้อความ "True" หรือ "False"
 */
string boolToString(bool val)
{
    return val ? "True" : "False";
}

/**
 * ฟังก์ชันรับค่าจำนวนเต็มอย่างปลอดภัย (Safe Integer Input)
 * ป้องกันโปรแกรมค้างหรือเกิด Infinite Loop เมื่อผู้ใช้พิมพ์ตัวอักษรแทนตัวเลข
 */
int getSafeIntInput(const string &prompt, int minVal, int maxVal)
{
    int choice;
    while (true)
    {
        cout << prompt;
        if (cin >> choice)
        {
            if (choice >= minVal && choice <= maxVal)
            {
                return choice;
            }
            else
            {
                cout << "  [!] กรุณาเลือกตัวเลขระหว่าง " << minVal << " ถึง " << maxVal << " เท่านั้น\n";
            }
        }
        else
        {
            cout << "  [!] ข้อมูลไม่ถูกต้อง กรุณากรอกเฉพาะตัวเลขจำนวนเต็ม\n";
            cin.clear();                                         // ล้างสถานะข้อผิดพลาดของ cin
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // ล้างข้อมูลที่ค้างอยู่ใน Buffer
        }
    }
}

/**
 * ฟังก์ชันรับค่าความจริงบูลีนจากผู้ใช้ (1 = True, 0 = False)
 */
bool getSafeBoolInput(const string &varName)
{
    cout << "  กรุณาระบุค่าความจริงสำหรับตัวแปร " << varName << " (1 = True, 0 = False): ";
    int val = getSafeIntInput("", 0, 1);
    return val == 1;
}

/**
 * ฟังก์ชันหยุดพักหน้าจอเพื่อให้ผู้ใช้อ่านผลลัพธ์
 */
void pauseScreen()
{
    cout << "\nกด Enter เพื่อดำเนินการต่อไป...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// ============================================================================
// หมวดที่ 3: โมดูลแสดงตารางค่าความจริง (Truth Table Generator)
// ============================================================================

/**
 * แสดงตารางค่าความจริงของตัวเชื่อมตรรกศาสตร์ทุกประเภทในตารางเดียว
 */
void showAllTruthTables()
{
    cout << "\n=======================================================================================\n";
    cout << "             ตารางค่าความจริงของตัวเชื่อมตรรกศาสตร์ทุกประเภท (Truth Table)             \n";
    cout << "=======================================================================================\n";
    cout << "|  P  |  Q  | ~P  | P^Q | PvQ | P->Q | P<->Q | P(+)Q | ~(P^Q) | ~(PvQ) |\n";
    cout << "|-----+-----+-----+-----+-----+------+-------+-------+--------+--------|\n";

    bool pValues[4] = {true, true, false, false};
    bool qValues[4] = {true, false, true, false};

    for (int i = 0; i < 4; ++i)
    {
        bool p = pValues[i];
        bool q = qValues[i];

        cout << "|  " << boolToChar(p) << "  |"
             << "  " << boolToChar(q) << "  |"
             << "  " << boolToChar(logicNOT(p)) << "  |"
             << "  " << boolToChar(logicAND(p, q)) << "  |"
             << "  " << boolToChar(logicOR(p, q)) << "  |"
             << "  " << boolToChar(logicIMPLIES(p, q)) << "   |"
             << "   " << boolToChar(logicIFF(p, q)) << "   |"
             << "   " << boolToChar(logicXOR(p, q)) << "   |"
             << "   " << boolToChar(logicNAND(p, q)) << "    |"
             << "   " << boolToChar(logicNOR(p, q)) << "    |\n";
    }
    cout << "=======================================================================================\n";
    cout << "คำอธิบายสัญลักษณ์:\n";
    cout << "  ~P     : นิเสธ (NOT)\n";
    cout << "  P ^ Q  : และ (AND)\n";
    cout << "  P v Q  : หรือ (OR)\n";
    cout << "  P -> Q : ถ้า...แล้ว (Implication)\n";
    cout << "  P <-> Q: ก็ต่อเมื่อ (Biconditional)\n";
    cout << "  P(+)Q  : หรือแบบตัดกัน (XOR)\n";
    cout << "  ~(P^Q) : แนนด์ (NAND)\n";
    cout << "  ~(PvQ) : นอร์ (NOR)\n";
}

// ============================================================================
// หมวดที่ 4: โมดูลคำนวณค่าความจริงแบบกำหนดค่าเอง (Manual Evaluation)
// ============================================================================

void manualEvaluationMode()
{
    cout << "\n---------------------------------------------------------------------------------------\n";
    cout << "                โหมดคำนวณค่าความจริงแบบกำหนดค่าตัวแปรเอง (Manual Mode)                \n";
    cout << "---------------------------------------------------------------------------------------\n";

    bool p = getSafeBoolInput("P");
    bool q = getSafeBoolInput("Q");

    cout << "\nผลลัพธ์การคำนวณเมื่อ P = " << boolToString(p) << " และ Q = " << boolToString(q) << ":\n";
    cout << "-------------------------------------------------------\n";
    cout << " 1. NOT P             (~P)     = " << boolToString(logicNOT(p)) << "\n";
    cout << " 2. NOT Q             (~Q)     = " << boolToString(logicNOT(q)) << "\n";
    cout << " 3. P AND Q           (P ^ Q)  = " << boolToString(logicAND(p, q)) << "\n";
    cout << " 4. P OR Q            (P v Q)  = " << boolToString(logicOR(p, q)) << "\n";
    cout << " 5. P IMPLIES Q       (P -> Q) = " << boolToString(logicIMPLIES(p, q)) << "\n";
    cout << " 6. Q IMPLIES P       (Q -> P) = " << boolToString(logicIMPLIES(q, p)) << "\n";
    cout << " 7. P IFF Q           (P <-> Q)= " << boolToString(logicIFF(p, q)) << "\n";
    cout << " 8. P XOR Q           (P (+) Q)= " << boolToString(logicXOR(p, q)) << "\n";
    cout << " 9. NAND              ~(P ^ Q) = " << boolToString(logicNAND(p, q)) << "\n";
    cout << "10. NOR               ~(P v Q) = " << boolToString(logicNOR(p, q)) << "\n";
    cout << "-------------------------------------------------------\n";
}

// ============================================================================
// หมวดที่ 5: โมดูลทดสอบการสมมูลทางตรรกศาสตร์ (Logical Equivalence Testing)
// ============================================================================

/**
 * ฟังก์ชันช่วยตรวจสอบว่าผลลัพธ์จากสองประพจน์มีค่าเหมือนกันทุกกรณีหรือไม่
 */
void checkEquivalence(const string &lawName, const string &expr1Name, const string &expr2Name,
                      bool (*fn1)(bool, bool), bool (*fn2)(bool, bool))
{
    cout << "\nทดสอบ: " << lawName << "\n";
    cout << "เปรียบเทียบระหว่าง [" << expr1Name << "] และ [" << expr2Name << "]\n";
    cout << "| P | Q | " << setw(12) << expr1Name << " | " << setw(12) << expr2Name << " | ผลการตรงกัน |\n";
    cout << "|---+---+--------------+--------------+-------------|\n";

    bool pVals[4] = {true, true, false, false};
    bool qVals[4] = {true, false, true, false};
    bool isEquivalent = true;

    for (int i = 0; i < 4; ++i)
    {
        bool p = pVals[i];
        bool q = qVals[i];
        bool res1 = fn1(p, q);
        bool res2 = fn2(p, q);
        bool match = (res1 == res2);

        if (!match)
        {
            isEquivalent = false;
        }

        cout << "| " << boolToChar(p) << " | " << boolToChar(q) << " |      "
             << boolToChar(res1) << "       |      "
             << boolToChar(res2) << "       |    "
             << (match ? "ตรงกัน" : "ไม่ตรง") << "   |\n";
    }

    cout << "-------------------------------------------------------------\n";
    if (isEquivalent)
    {
        cout << ">>> สรุป: [" << expr1Name << "] สมมูลกับ [" << expr2Name << "] อย่างแท้จริง (Equivalent: ==)\n";
    }
    else
    {
        cout << ">>> สรุป: ทั้งสองประพจน์ \"ไม่สมมูลกัน\" (Not Equivalent)\n";
    }
}

// ฟังก์ชันห่อหุ้มสำหรับนิพจน์ต่างๆ เพื่อใช้ส่งเข้าตัวทดสอบ
bool deMorgan1_Left(bool p, bool q) { return !logicAND(p, q); }  // ~(P ^ Q)
bool deMorgan1_Right(bool p, bool q) { return logicOR(!p, !q); } // ~P v ~Q

bool deMorgan2_Left(bool p, bool q) { return !logicOR(p, q); }    // ~(P v Q)
bool deMorgan2_Right(bool p, bool q) { return logicAND(!p, !q); } // ~P ^ ~Q

bool implies_Left(bool p, bool q) { return logicIMPLIES(p, q); } // P -> Q
bool implies_Right(bool p, bool q) { return logicOR(!p, q); }    // ~P v Q

bool contrapositive_Right(bool p, bool q) { return logicIMPLIES(!q, !p); } // ~Q -> ~P

void testLogicalEquivalences()
{
    cout << "\n=======================================================================================\n";
    cout << "             การทดสอบกฎความสมมูลทางตรรกศาสตร์ (Logical Equivalence Testing)            \n";
    cout << "=======================================================================================\n";

    // 1. De Morgan's Law 1
    checkEquivalence("1. กฎของเดอมอร์แกน ข้อที่ 1", "~(P ^ Q)", "~P v ~Q",
                     deMorgan1_Left, deMorgan1_Right);

    // 2. De Morgan's Law 2
    checkEquivalence("2. กฎของเดอมอร์แกน ข้อที่ 2", "~(P v Q)", "~P ^ ~Q",
                     deMorgan2_Left, deMorgan2_Right);

    // 3. Material Implication
    checkEquivalence("3. การแปลงเงื่อนไขเป็นหรือ (Material Implication)", "P -> Q", "~P v Q",
                     implies_Left, implies_Right);

    // 4. Contrapositive
    checkEquivalence("4. กฎการแย้งสลับที่ (Contrapositive Law)", "P -> Q", "~Q -> ~P",
                     implies_Left, contrapositive_Right);
}

// ============================================================================
// หมวดที่ 6: โมดูลวิเคราะห์ประเภทประพจน์ (Tautology, Contradiction, Contingency)
// ============================================================================

void analyzePropositionType()
{
    cout << "\n=======================================================================================\n";
    cout << "            การวิเคราะห์ประเภทประพจน์ (Tautology / Contradiction / Contingency)        \n";
    cout << "=======================================================================================\n";
    cout << "ตัวอย่างประพจน์ในระบบที่จะทำการวิเคราะห์:\n";
    cout << "  รูปแบบ A: P v ~P           (กฎแห่งการตัดทางเลือกที่สาม - Law of Excluded Middle)\n";
    cout << "  รูปแบบ B: P ^ ~P           (กฎของความขัดแย้ง - Law of Contradiction)\n";
    cout << "  รูปแบบ C: (P -> Q) <-> (~P v Q)  (ความสมมูลของ Implication)\n";
    cout << "  รูปแบบ D: P -> (P v Q)     (การบวกเข้า - Addition Rule)\n";
    cout << "  รูปแบบ E: P ^ Q            (ประพจน์และทั่วไป)\n\n";

    struct TestCase
    {
        string name;
        string expression;
    };

    vector<TestCase> cases = {
        {"รูปแบบ A", "P v ~P"},
        {"รูปแบบ B", "P ^ ~P"},
        {"รูปแบบ C", "(P -> Q) <-> (~P v Q)"},
        {"รูปแบบ D", "P -> (P v Q)"},
        {"รูปแบบ E", "P ^ Q"}};

    for (size_t c = 0; c < cases.size(); ++c)
    {
        int trueCount = 0;
        int falseCount = 0;

        bool pVals[4] = {true, true, false, false};
        bool qVals[4] = {true, false, true, false};

        cout << "วิเคราะห์ " << cases[c].name << ": " << cases[c].expression << "\n";
        cout << "| P | Q | ผลลัพธ์ |\n";
        cout << "|---+---+--------|\n";

        for (int i = 0; i < 4; ++i)
        {
            bool p = pVals[i];
            bool q = qVals[i];
            bool res = false;

            if (c == 0)
                res = logicOR(p, !p);
            else if (c == 1)
                res = logicAND(p, !p);
            else if (c == 2)
                res = logicIFF(logicIMPLIES(p, q), logicOR(!p, q));
            else if (c == 3)
                res = logicIMPLIES(p, logicOR(p, q));
            else if (c == 4)
                res = logicAND(p, q);

            if (res)
                trueCount++;
            else
                falseCount++;

            cout << "| " << boolToChar(p) << " | " << boolToChar(q) << " |   " << boolToChar(res) << "    |\n";
        }

        cout << "สรุปผล: ";
        if (trueCount == 4)
        {
            cout << ">> เป็น 'สัจนิรันดร์' (Tautology: จริงทุกกรณี)\n";
        }
        else if (falseCount == 4)
        {
            cout << ">> เป็น 'ข้อขัดแย้ง' (Contradiction: เท็จทุกกรณี)\n";
        }
        else
        {
            cout << ">> เป็น 'คอนทินเจนซี' (Contingency: จริง " << trueCount << " กรณี, เท็จ " << falseCount << " กรณี)\n";
        }
        cout << "---------------------------------------------------------------------------------------\n";
    }
}

// ============================================================================
// หมวดที่ 7: โมดูลแบบทดสอบทบทวนความรู้ (Interactive Logic Quiz)
// ============================================================================

void runQuizMode()
{
    cout << "\n=======================================================================================\n";
    cout << "                     แบบทดสอบทบทวนความรู้ตรรกศาสตร์ (Logic Quiz)                       \n";
    cout << "=======================================================================================\n";

    int score = 0;
    int totalQuestions = 3;

    // คำถามที่ 1
    cout << "\nข้อที่ 1: ถ้า P มีค่าความจริงเป็น True และ Q มีค่าความจริงเป็น False\n";
    cout << "         นิพจน์ (P -> Q) จะมีค่าความจริงเป็นอะไร?\n";
    cout << "  1. True\n";
    cout << "  2. False\n";
    int ans1 = getSafeIntInput("เลือกคำตอบ (1 หรือ 2): ", 1, 2);
    if (ans1 == 2)
    {
        cout << ">> ถูกต้อง! (Implication จะเป็น False เพียงกรณีเดียวคือ หน้าจริง-หลังเท็จ)\n";
        score++;
    }
    else
    {
        cout << ">> ยังไม่ถูกต้อง (คำตอบที่ถูกคือ False เนื่องจาก True -> False ได้ False)\n";
    }

    // คำถามที่ 2
    cout << "\nข้อที่ 2: ตามกฎของ De Morgan นิพจน์ ~(P v Q) มีค่าสมมูลกับนิพจน์ใด?\n";
    cout << "  1. ~P v ~Q\n";
    cout << "  2. ~P ^ ~Q\n";
    cout << "  3. P ^ Q\n";
    int ans2 = getSafeIntInput("เลือกคำตอบ (1-3): ", 1, 3);
    if (ans2 == 2)
    {
        cout << ">> ถูกต้อง! (~(P v Q) สมมูลกับ ~P ^ ~Q)\n";
        score++;
    }
    else
    {
        cout << ">> ยังไม่ถูกต้อง (คำตอบที่ถูกคือ ~P ^ ~Q)\n";
    }

    // คำถามที่ 3
    cout << "\nข้อที่ 3: ประพจน์ที่มีค่าความจริงเป็น 'จริงในทุกกรณี' เรียกว่าอะไร?\n";
    cout << "  1. Contradiction (ข้อขัดแย้ง)\n";
    cout << "  2. Contingency (คอนทินเจนซี)\n";
    cout << "  3. Tautology (สัจนิรันดร์)\n";
    int ans3 = getSafeIntInput("เลือกคำตอบ (1-3): ", 1, 3);
    if (ans3 == 3)
    {
        cout << ">> ถูกต้อง! (Tautology คือประพจน์ที่เป็นจริงในทุกกรณี)\n";
        score++;
    }
    else
    {
        cout << ">> ยังไม่ถูกต้อง (คำตอบที่ถูกคือ Tautology)\n";
    }

    cout << "\n=======================================================\n";
    cout << "  คะแนนรวมของคุณ: " << score << " / " << totalQuestions << " คะแนน\n";
    if (score == totalQuestions)
    {
        cout << "  ยอดเยี่ยมมาก! คุณมีความเข้าใจตรรกศาสตร์เป็นอย่างดี\n";
    }
    else
    {
        cout << "  พยายามได้ดี! สามารถลองกลับไปดูตารางค่าความจริงเพื่อทบทวนได้ครับ\n";
    }
    cout << "=======================================================\n";
}

// ============================================================================
// หมวดที่ 8: เมนูหลักของโปรแกรม (Main Menu Controller)
// ============================================================================

int main()
{
    // กำหนดรูปแบบการแสดงผลภาษาอังกฤษและตรรกศาสตร์ให้คงที่
    while (true)
    {
        cout << "\n=======================================================================================\n";
        cout << "             ระบบทดสอบตรรกศาสตร์ประพจน์ (Propositional Logic Testing System)          \n";
        cout << "                                  [Lab 1 - C++ Edition]                                \n";
        cout << "=======================================================================================\n";
        cout << "  1. แสดงตารางค่าความจริงของตัวเชื่อมตรรกศาสตร์ทุกประเภท (Truth Table Generator)\n";
        cout << "  2. โหมดคำนวณค่าความจริงแบบกำหนดค่าตัวแปรเอง (Manual Truth Value Evaluation)\n";
        cout << "  3. ทดสอบการสมมูลทางตรรกศาสตร์ (Logical Equivalence Testing: De Morgan, etc.)\n";
        cout << "  4. วิเคราะห์ประเภทประพจน์ (Tautology, Contradiction, Contingency Analyzer)\n";
        cout << "  5. ทำแบบทดสอบทบทวนความรู้ตรรกศาสตร์ (Interactive Logic Quiz)\n";
        cout << "  0. ออกจากโปรแกรม (Exit)\n";
        cout << "=======================================================================================\n";

        int choice = getSafeIntInput("กรุณาเลือกเมนูที่ต้องการ (0-5): ", 0, 5);

        if (choice == 0)
        {
            cout << "\nขอขอบคุณที่ใช้งานโปรแกรมระบบทดสอบตรรกศาสตร์ ขอให้สนุกกับการเรียนรู้ครับ! สวัสดีครับ.\n";
            break;
        }

        switch (choice)
        {
        case 1:
            showAllTruthTables();
            break;
        case 2:
            manualEvaluationMode();
            break;
        case 3:
            testLogicalEquivalences();
            break;
        case 4:
            analyzePropositionType();
            break;
        case 5:
            runQuizMode();
            break;
        default:
            cout << "  [!] เมนูไม่ถูกต้อง\n";
            break;
        }

        pauseScreen();
    }

    return 0;
}
