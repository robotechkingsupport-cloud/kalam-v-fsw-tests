#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <iostream>

namespace isro::klv::fsw {

enum class FlightPhase : uint8_t {
    PRE_LAUNCH  = 0U,
    LIFTOFF     = 1U,
    MAX_Q_BUCKET = 2U,
    CORE_CLIMB  = 3U,
    TLI_BURN    = 4U,
    ABORT_LAS   = 9U
};

struct EngineTelemetry {
    float chamber_pressure_bar; // Nominal: 300.0 bar
    float turbopump_rpm;        // Nominal: 38,400 RPM
    bool sensor_healthy;
};

constexpr float NOMINAL_PRESSURE_BAR = 300.0F;
constexpr float ABORT_PRESSURE_FLOOR = 185.0F;
constexpr uint8_t MAX_FAILED_ENGINES = 2U;

float compute_throttle_cmd(const FlightPhase phase, const float dyn_pressure_kpa) noexcept {
    if (phase == FlightPhase::MAX_Q_BUCKET) {
        const float q_ratio = (dyn_pressure_kpa > 34.2F) ? 1.0F : (dyn_pressure_kpa / 34.2F);
        return 1.02F - (0.34F * q_ratio);
    }
    if ((phase == FlightPhase::LIFTOFF) || (phase == FlightPhase::CORE_CLIMB)) {
        return 1.02F;
    }
    return 0.0F;
}

bool evaluate_abort_condition(const std::array<EngineTelemetry, 9U>& core_engines) noexcept {
    uint8_t anomaly_count = 0U;
    for (uint8_t i = 0U; i < 9U; ++i) {
        const auto& eng = core_engines[i];
        if (eng.sensor_healthy && (eng.chamber_pressure_bar < ABORT_PRESSURE_FLOOR)) {
            ++anomaly_count;
        }
    }
    return (anomaly_count >= MAX_FAILED_ENGINES);
}

float vote_tmr_command(float cmd_a, float cmd_b, float cmd_c, float tol_deg, uint8_t& fault_mask) noexcept {
    const bool ab_ok = (std::fabs(cmd_a - cmd_b) <= tol_deg);
    const bool bc_ok = (std::fabs(cmd_b - cmd_c) <= tol_deg);
    const bool ac_ok = (std::fabs(cmd_a - cmd_c) <= tol_deg);

    if (ab_ok && bc_ok) { fault_mask = 0x00U; return (cmd_a + cmd_b + cmd_c) / 3.0F; }
    if (ab_ok)          { fault_mask = 0x04U; return 0.5F * (cmd_a + cmd_b); } // FCC-C fault
    if (ac_ok)          { fault_mask = 0x02U; return 0.5F * (cmd_a + cmd_c); } // FCC-B fault
    if (bc_ok)          { fault_mask = 0x01U; return 0.5F * (cmd_b + cmd_c); } // FCC-A fault

    fault_mask = 0x07U; // Triple disagreement: hold last valid safe state
    return 0.0F;
}

} // namespace isro::klv::fsw

int main() {
    using namespace isro::klv::fsw;

    // 1. Test Max-Q throttle bucket
    float t_peak = compute_throttle_cmd(FlightPhase::MAX_Q_BUCKET, 34.2F);
    assert(std::fabs(t_peak - 0.68F) < 0.001F);

    float t_climb = compute_throttle_cmd(FlightPhase::CORE_CLIMB, 5.0F);
    assert(std::fabs(t_climb - 1.02F) < 0.001F);

    // 2. Test engine-out & abort logic
    std::array<EngineTelemetry, 9U> engines{};
    engines.fill({300.0F, 38400.0F, true});
    assert(evaluate_abort_condition(engines) == false); // All nominal

    engines[0].chamber_pressure_bar = 150.0F; // 1 failure -> engine-out, no abort
    assert(evaluate_abort_condition(engines) == false);

    engines[1].chamber_pressure_bar = 140.0F; // 2 failures -> abort triggered
    assert(evaluate_abort_condition(engines) == true);

    // 3. Test TMR voter (normal vs. cosmic-ray bit-flip on FCC-B)
    uint8_t fault_mask = 0xFFU;
    float out_ok = vote_tmr_command(2.50F, 2.52F, 2.51F, 0.1F, fault_mask);
    assert(fault_mask == 0x00U && std::fabs(out_ok - 2.51F) < 0.01F);

    float out_seu = vote_tmr_command(2.50F, 9.99F, 2.52F, 0.1F, fault_mask);
    assert(fault_mask == 0x02U && std::fabs(out_seu - 2.51F) < 0.01F);

    std::cout << "ALL KALAM-V FSW UNIT TESTS PASSED.\n";
    return 0;
}
