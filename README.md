# Kalam-V Flight Software (FSW) Unit Tests

Independent C++20 verification suite for the core ascent throttle, engine-out abort watchdog, and Triple-Modular Redundancy (TMR) majority voter logic from the **Kalam-V Heavy Lunar Vehicle (HLV-28)** conceptual engineering dossier.

**Author:** Rishab Kumar  
**Contact:** robotechking.support@gmail.com

---

## What Is Tested

1. **Max-Q Throttle Bucket (`compute_throttle_cmd`)**
   - Verifies linear throttle-down from `102%` to `68%` at peak dynamic pressure (`34.2 kPa`).
   - Verifies full `102%` thrust during normal climb phases.
2. **Engine-Out & Abort Logic (`evaluate_abort_condition`)**
   - Confirms nominal 9-engine core operation returns `false` (no abort).
   - Confirms 1 healthy-sensor engine failure below `185.0 bar` is tolerated (engine-out capability).
   - Confirms 2 concurrent engine failures trigger an immediate LAS abort (`true`).
3. **TMR Majority Voter (`vote_tmr_command`)**
   - Confirms normal consensus across FCC-A, FCC-B, and FCC-C returns the averaged command with fault mask `0x00`.
   - Injects a simulated single-event upset (bit-flip) on FCC-B and confirms the voter isolates FCC-B (`fault_mask == 0x02`) while outputting the clean FCC-A/FCC-C average.

---

## How to Compile & Run

Tested with **GCC 16.2.0 (MSYS2 UCRT64)** on Windows using strict warning flags:

```bash
g++ -std=c++20 -Wall -Wextra -Werror test_klv_fsw.cpp -o test_klv_fsw
./test_klv_fsw
