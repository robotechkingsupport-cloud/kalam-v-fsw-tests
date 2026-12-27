# Kalam-V (HLV-28) — Independent Conceptual Study & Verification Suite

Independent aerospace conceptual analysis, flight software unit tests, electrical power bus trade study, and Tsiolkovsky $\Delta v$ mass budget for the **Kalam-V Heavy Lunar Vehicle (HLV-28)**.

**Author:** Rishab Kumar  
**Contact:** robotechking.support@gmail.com

---

## Repository Contents

| File | Description |
| :--- | :--- |
| `Kalam_V_Final_Verified_Report.pdf` | Final 7–8 page verified conceptual engineering report (reconciled thrust, mass, power trade, and FSW results) |
| `Kalam_V_Power_Bus_and_DeltaV_Model.xlsx` | Interactive Excel model with Summary Dashboard, live Tsiolkovsky $\Delta v$ formulas, and 270 VDC vs. 28 VDC copper mass trade |
| `test_klv_fsw.cpp` | C++20 flight software logic & unit tests (Max-Q throttle, engine-out abort watchdog, TMR majority voter) |
| `test_output.png` | Clean MSYS2 GCC 16.2.0 verification screenshot showing all unit tests passing |

---

## Key Verified Figures

- **Corrected Liftoff Thrust:** `50,232 kN` (23 × Agni-M100 engines at 2,184 kN SL thrust each)
- **Gross Lift-Off Mass (GLOM):** `4,850.0 metric tonnes`
- **Reconciled Payload (SM-28 + CM-28):** `128.5 metric tonnes`
- **Primary Power Bus:** `270 VDC` regulated vs. legacy `28 VDC` (reduces copper conductor mass over the 118.4 m run)

---

## Flight Software Verification (C++20)

Compiled and verified with **GCC 16.2.0 (MSYS2 UCRT64)** under strict warning flags:

```bash
g++ -std=c++20 -Wall -Wextra -Werror test_klv_fsw.cpp -o test_klv_fsw
./test_klv_fsw
