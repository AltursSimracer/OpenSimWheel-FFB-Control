// Copyright (C) 2026 Alex (OpenSimWheel)
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace osw_ffb {

struct InputDeviceInfo {
    std::string event_path;
    std::string name;
    std::string driver;
    std::string vid;
    std::string pid;
    std::string hid_bus_id;
    std::string sysfs_range_path;
    bool has_ff = false;
    bool supports_gain = false;
    bool supports_autocenter = false;
    bool supports_spring = false;
    bool supports_damper = false;
    bool supports_friction = false;
    bool supports_periodic = false;
    bool supports_constant = false;
    int current_range = 900;
};

struct PedalCurve {
    int dz_min_pct = 0;    // 0..25%
    int dz_max_pct = 100;  // 75..100%
    float gamma = 1.0f;    // 0.50..2.50
};

struct LiveInputState {
    float steer_norm = 0.0f;      // -1.0 .. +1.0
    float throttle_norm = 0.0f;   //  0.0 ..  1.0
    float brake_norm = 0.0f;      //  0.0 ..  1.0
    float clutch_norm = 0.0f;     //  0.0 ..  1.0
    float throttle_cal = 0.0f;
    float brake_cal = 0.0f;
    float clutch_cal = 0.0f;
    std::array<bool, 128> buttons{};
    int active_button_count = 0;
    int last_button_num = 0;
    int rel_wheel_delta = 0;
};

class FfbEngine {
public:
    FfbEngine();
    ~FfbEngine();

    void scan_devices();
    const std::vector<InputDeviceInfo>& devices() const { return devices_; }
    int selected_wheel_idx() const { return selected_wheel_; }
    void select_wheel(int idx);

    void poll_inputs();
    const LiveInputState& state() const { return state_; }

    // Controlli FFB & Hardware
    bool set_gain(int gain_pct);               // 0..100
    bool set_autocenter(int auto_pct);         // 0..100
    bool set_rotation_range(int degrees);      // 180..1440
    bool update_passive_effects(int damper_pct, int friction_pct, int spring_pct);

    // Test FFB sicuri
    bool run_test_effect(int test_type);       // 0=Stop, 1=Spring Center, 2=Curb Rumble, 3=Side Bump
    void stop_all_effects();

    // Profili config.ini
    bool save_profile(const std::string& profile_name, int gain, int autocenter, int range, int damper, int friction, int spring);
    bool load_profile(const std::string& profile_name, int& gain, int& autocenter, int& range, int& damper, int& friction, int& spring);
    std::vector<std::string> list_profiles() const;
    std::string detect_running_sim() const;
    void create_default_profiles();
    std::array<PedalCurve, 3> pedal_curves{}; // 0=Clutch, 1=Brake, 2=Throttle
    void apply_pedal_calibration();
    std::array<std::string, 96> button_labels{};
    void save_button_labels() const;
    void load_button_labels();

    std::string last_status() const { return last_status_; }

private:
    void close_fds();
    void open_all_devices();
    void erase_effect(int& effect_id);

    std::vector<InputDeviceInfo> devices_;
    std::vector<int> fds_;
    int selected_wheel_ = -1;
    int selected_wheel_fd_ = -1;
    LiveInputState state_{};

    int eff_damper_id_ = -1;
    int eff_friction_id_ = -1;
    int eff_spring_id_ = -1;
    int eff_test_id_ = -1;
    int eff_center_damper_id_ = -1;
    bool centering_active_ = false;
    int centering_ticks_ = 0;

    std::string last_status_ = "Pronto";
};

} // namespace osw_ffb
