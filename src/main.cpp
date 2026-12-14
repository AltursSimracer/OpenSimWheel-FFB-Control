// Copyright (C) 2026 Alex (OpenSimWheel)
// SPDX-License-Identifier: GPL-3.0-or-later
#include "ffb_engine.hpp"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>

#include <cmath>
#include <csignal>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>

static volatile std::sig_atomic_t g_quit_signal = 0;
static void handle_exit_signal(int) { g_quit_signal = 1; }

int main(int argc, char** argv) {
    std::signal(SIGINT, handle_exit_signal);
    std::signal(SIGTERM, handle_exit_signal);
    if (!glfwInit()) return 1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    bool start_minimized = false;
    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "--minimized") start_minimized = true;
    }
    if (start_minimized) glfwWindowHint(GLFW_ICONIFIED, GLFW_TRUE);
    GLFWwindow* window = glfwCreateWindow(880, 640, "OpenSimWheel FFB Control v1.2.0 — Linux Direct Drive & Wheel Manager", nullptr, nullptr);
    if (!window) { glfwTerminate(); return 1; }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr;
    ImGui::StyleColorsDark();

    ImGuiStyle& st = ImGui::GetStyle();
    st.WindowRounding = 8.0f;
    st.FrameRounding = 6.0f;
    st.GrabRounding = 6.0f;
    st.FramePadding = ImVec2(10.0f, 6.0f);
    st.Colors[ImGuiCol_WindowBg] = ImVec4(0.055f, 0.075f, 0.105f, 1.0f);
    st.Colors[ImGuiCol_ChildBg]  = ImVec4(0.080f, 0.110f, 0.155f, 1.0f);
    st.Colors[ImGuiCol_Button]   = ImVec4(0.14f, 0.24f, 0.36f, 1.0f);
    st.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.06f, 0.52f, 0.82f, 1.0f);

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    osw_ffb::FfbEngine engine;

    std::string lang = "en";
    if (const char* env_l = std::getenv("LANG")) {
        std::string ls(env_l);
        if (ls.rfind("it", 0) == 0) lang = "it";
        else if (ls.rfind("de", 0) == 0) lang = "de";
        else if (ls.rfind("es", 0) == 0) lang = "es";
        else if (ls.rfind("fr", 0) == 0) lang = "fr";
    }
    auto tr = [&](const char* it, const char* en, const char* de, const char* es, const char* fr) -> const char* {
        if (lang == "it") return it;
        if (lang == "de") return de;
        if (lang == "es") return es;
        if (lang == "fr") return fr;
        return en;
    };

    static bool auto_switch_sim = false;
    int gain_pct = 85;
    int auto_pct = 0;
    int range_deg = 900;
    int damper_pct = 0;
    int friction_pct = 0;
    int spring_pct = 0;
    char profile_buf[64] = "GT3_540";

    if (engine.selected_wheel_idx() >= 0) {
        range_deg = engine.devices()[engine.selected_wheel_idx()].current_range;
        engine.set_gain(gain_pct);
        engine.set_autocenter(auto_pct);
    }

    while (!glfwWindowShouldClose(window) && !g_quit_signal) {
        glfwPollEvents();
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
            engine.stop_all_effects();
        }
        static double last_hp_check = 0.0;
        static size_t last_ev_count = 0;
        double now_t = glfwGetTime();
        if (now_t - last_hp_check > 1.5) {
            last_hp_check = now_t;
            std::error_code ec;
            size_t cnt = 0;
            for (const auto& _ : std::filesystem::directory_iterator("/sys/class/input", ec)) cnt++;
            if (last_ev_count != 0 && cnt != last_ev_count) engine.scan_devices();
            last_ev_count = cnt;

            std::string sim_now = engine.detect_running_sim();
            engine.set_passive_suspended(!sim_now.empty(), damper_pct, friction_pct, spring_pct);

            static std::string last_detected_sim = "";
            if (auto_switch_sim) {
                if (sim_now != last_detected_sim) {
                    last_detected_sim = sim_now;
                    if (engine.load_profile(sim_now, gain_pct, auto_pct, range_deg, damper_pct, friction_pct, spring_pct)) {
                        std::snprintf(profile_buf, sizeof(profile_buf), "%s", sim_now.c_str());
                        engine.set_gain(gain_pct);
                        engine.set_autocenter(auto_pct);
                        engine.set_rotation_range(range_deg);
                        engine.update_passive_effects(damper_pct, friction_pct, spring_pct);
                    }
                }
            }
        }
        engine.poll_inputs();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ImVec2(880, 620));
        ImGui::Begin("##MainFFB", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);

        ImGui::TextColored(ImVec4(0.0f, 0.90f, 1.0f, 1.0f), "OPENSIMWHEEL FFB CONTROL");
        ImGui::SameLine();
        ImGui::TextDisabled("%s", tr("Gestore Direct Drive e Volanti Linux (evdev / PIDFF)", "Linux DD & Wheel Manager (evdev / PIDFF)", "Linux DD- & Lenkrad-Manager (evdev / PIDFF)", "Gestor Direct Drive y Volantes Linux (evdev / PIDFF)", "Gestionnaire Direct Drive & Volants Linux (evdev / PIDFF)"));
        ImGui::SameLine(565.0f);
        for (const char* lc : {"it","en","de","es","fr"}) {
            ImGui::PushStyleColor(ImGuiCol_Button, (lang == lc) ? ImVec4(0.06f, 0.55f, 0.85f, 1.0f) : ImVec4(0.14f, 0.18f, 0.24f, 1.0f));
            char up[4] = { (char)toupper(lc[0]), (char)toupper(lc[1]), 0 };
            if (ImGui::Button(up, ImVec2(28.0f, 24.0f))) lang = lc;
            ImGui::PopStyleColor();
            ImGui::SameLine(0.0f, 3.0f);
        }
        ImGui::SameLine(735.0f);
        if (ImGui::Button(tr("SCANSIONA USB","SCAN USB","USB SCANNEN","ESCANEAR USB","SCANNER USB"), ImVec2(130.0f, 26.0f))) engine.scan_devices();
        ImGui::Separator();
        ImGui::Spacing();

        const auto& devs = engine.devices();
        int sel = engine.selected_wheel_idx();
        std::string preview = (sel >= 0 && sel < static_cast<int>(devs.size()))
            ? (devs[sel].name + "  [" + devs[sel].driver + (devs[sel].has_ff ? tr(" - FFB ATTIVO]", " - FFB ACTIVE]", " - FFB AKTIV]", " - FFB ACTIVO]", " - FFB ACTIF]") : tr(" - INGRESSI]", " - INPUT]", " - EINGABE]", " - ENTRADA]", " - ENTREE]")))
            : tr("Nessuna periferica rilevata","No device detected","Kein Geraet erkannt","Ningun dispositivo detectado","Aucun peripherique detecte");

        ImGui::SetNextItemWidth(635.0f);
        if (ImGui::BeginCombo(tr("Periferica","Device","Geraet","Dispositivo","Peripherique"), preview.c_str())) {
            for (int i = 0; i < static_cast<int>(devs.size()); ++i) {
                std::string lbl = devs[i].name + " (" + devs[i].event_path + " | " + devs[i].driver + ")";
                if (ImGui::Selectable(lbl.c_str(), i == sel)) {
                    engine.select_wheel(i);
                    range_deg = devs[i].current_range;
                }
            }
            ImGui::EndCombo();
        }
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.25f, 0.85f, 0.45f, 1.0f), tr("Periferiche: %d","Devices: %d","Geraete: %d","Dispositivos: %d","Peripheriques : %d"), static_cast<int>(devs.size()));
        ImGui::Spacing();

        ImGui::BeginChild("##LeftControls", ImVec2(460.0f, 445.0f), true);
        ImGui::TextColored(ImVec4(0.25f, 0.75f, 0.98f, 1.0f), tr("1. ANGOLO DI ROTAZIONE & FORZA FFB","1. ROTATION ANGLE & FFB STRENGTH","1. LENKWINKEL & FFB-STAERKE","1. ANGULO DE GIRO Y FUERZA FFB","1. ANGLE DE ROTATION & FORCE FFB"));
        ImGui::Spacing();

        if (ImGui::SliderInt(tr("Angolo (gradi)","Angle (deg)","Winkel (Grad)","Angulo (grados)","Angle (degres)"), &range_deg, 180, 1440, tr("%d gradi","%d deg","%d Grad","%d grados","%d degres"))) engine.set_rotation_range(range_deg);
        const int presets[] = { 270, 360, 540, 720, 900, 1080 };
        for (int p : presets) {
            char b[16];
            std::snprintf(b, sizeof(b), "%d", p);
            if (ImGui::Button(b, ImVec2(67.0f, 24.0f))) { range_deg = p; engine.set_rotation_range(range_deg); }
            if (p != 1080) ImGui::SameLine(0.0f, 6.0f);
        }

        ImGui::Spacing();
        if (ImGui::SliderInt(tr("Forza FFB (Gain)","FFB Strength (Gain)","FFB-Staerke (Gain)","Fuerza FFB (Gain)","Force FFB (Gain)"), &gain_pct, 0, 100, "%d%%")) engine.set_gain(gain_pct);
        ImGui::SetNextItemWidth(220.0f);
        if (ImGui::SliderInt(tr("Centraggio Auto","Autocenter","Autozentrierung","Autocentrado","Autocentrage"), &auto_pct, 0, 100, "%d%%")) engine.set_autocenter(auto_pct);
        ImGui::SameLine(0.0f, 6.0f);
        static int saved_auto_pct = 35;
        if (auto_pct > 0) saved_auto_pct = auto_pct;
        ImGui::PushStyleColor(ImGuiCol_Button, (auto_pct > 0) ? ImVec4(0.06f, 0.65f, 0.43f, 1.0f) : ImVec4(0.18f, 0.22f, 0.28f, 1.0f));
        if (ImGui::Button((auto_pct > 0) ? "AUTO: ON" : "AUTO: OFF", ImVec2(76.0f, 24.0f))) {
            auto_pct = (auto_pct > 0) ? 0 : saved_auto_pct;
            engine.set_autocenter(auto_pct);
        }
        ImGui::PopStyleColor();
        ImGui::SameLine(0.0f, 4.0f);
        if (ImGui::Button(tr("CENTRA","CENTER","ZENTRIEREN","CENTRAR","CENTRER"), ImVec2(64.0f, 24.0f))) {
            engine.run_test_effect(1);
        }

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        ImGui::TextColored(ImVec4(0.25f, 0.75f, 0.98f, 1.0f), tr("2. FILTRI DIRECT DRIVE (EFFETTI PASSIVI)","2. DIRECT DRIVE FILTERS (PASSIVE EFFECTS)","2. DIRECT-DRIVE-FILTER (PASSIVE EFFEKTE)","2. FILTROS DIRECT DRIVE (EFECTOS PASIVOS)","2. FILTRES DIRECT DRIVE (EFFETS PASSIFS)"));
        ImGui::Spacing();

        bool eff_changed = false;
        eff_changed |= ImGui::SliderInt(tr("Smorzamento (Damper)","Damper (Damping)","Daempfung (Damper)","Amortiguacion (Damper)","Amortissement (Damper)"), &damper_pct, 0, 100, "%d%%");
        eff_changed |= ImGui::SliderInt(tr("Attrito (Friction)","Friction","Reibung (Friction)","Friccion (Friction)","Friction"), &friction_pct, 0, 100, "%d%%");
        eff_changed |= ImGui::SliderInt(tr("Molla (Spring)","Spring","Feder (Spring)","Muelle (Spring)","Ressort (Spring)"), &spring_pct, 0, 100, "%d%%");
        if (eff_changed) engine.update_passive_effects(damper_pct, friction_pct, spring_pct);

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        ImGui::TextColored(ImVec4(0.95f, 0.72f, 0.20f, 1.0f), tr("3. TEST FORCE FEEDBACK SICURO","3. SAFE FORCE FEEDBACK TEST","3. SICHERER FORCE-FEEDBACK-TEST","3. PRUEBA SEGURA FORCE FEEDBACK","3. TEST FORCE FEEDBACK SECURISE"));
        ImGui::Spacing();
        if (ImGui::Button(tr("Molla Centrale","Center Spring","Zentrierfeder","Muelle Central","Ressort Central"), ImVec2(128.0f, 28.0f))) engine.run_test_effect(1);
        ImGui::SameLine();
        if (ImGui::Button(tr("Cordolo 22Hz","Curb 22Hz","Curb 22Hz","Piano 22Hz","Vibreur 22Hz"), ImVec2(128.0f, 28.0f))) engine.run_test_effect(2);
        ImGui::SameLine();
        if (ImGui::Button(tr("Colpo","Bump","Schlag","Golpe","Choc"), ImVec2(80.0f, 28.0f))) engine.run_test_effect(3);
        ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.75f, 0.16f, 0.16f, 1.0f));
        if (ImGui::Button("STOP", ImVec2(75.0f, 28.0f))) engine.stop_all_effects();
        ImGui::PopStyleColor();

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        ImGui::TextColored(ImVec4(0.25f, 0.85f, 0.45f, 1.0f), tr("4. PROFILI SIMULATORE","4. SIMULATOR PROFILES","4. SIMULATOR-PROFILE","4. PERFILES DE SIMULADOR","4. PROFILS SIMULATEUR"));
        ImGui::SameLine(245.0f);
        ImGui::Checkbox(tr("Auto-Switch Giochi","Auto-Switch Games","Auto-Profil Spiele","Auto-Perfil Juegos","Auto-Profil Jeux"), &auto_switch_sim);
        ImGui::SetNextItemWidth(165.0f);
        ImGui::InputText("##ProfName", profile_buf, sizeof(profile_buf));
        ImGui::SameLine();
        if (ImGui::Button(tr("SALVA","SAVE","SPEICHERN","GUARDAR","SAUVER"), ImVec2(95.0f, 26.0f))) engine.save_profile(profile_buf, gain_pct, auto_pct, range_deg, damper_pct, friction_pct, spring_pct);
        ImGui::SameLine();
        if (ImGui::Button(tr("BASE","INIT","BASIS","BASE","BASE"), ImVec2(62.0f, 26.0f))) {
            engine.create_default_profiles();
        }
        ImGui::SameLine();
        if (ImGui::Button(tr("CARICA","LOAD","LADEN","CARGAR","CHARGER"), ImVec2(85.0f, 26.0f))) {
            if (engine.load_profile(profile_buf, gain_pct, auto_pct, range_deg, damper_pct, friction_pct, spring_pct)) {
                engine.set_gain(gain_pct);
                engine.set_autocenter(auto_pct);
                engine.set_rotation_range(range_deg);
                engine.update_passive_effects(damper_pct, friction_pct, spring_pct);
            }
        }
        ImGui::EndChild();

        ImGui::SameLine(0.0f, 10.0f);

        ImGui::BeginChild("##RightMonitor", ImVec2(390.0f, 445.0f), true);
        ImGui::TextColored(ImVec4(0.25f, 0.75f, 0.98f, 1.0f), tr("MONITOR LIVE VOLANTE & PEDALI","LIVE WHEEL & PEDALS MONITOR","LIVE-LENKRAD- & PEDALMONITOR","MONITOR EN VIVO VOLANTE Y PEDALES","MONITEUR LIVE VOLANT & PEDALES"));
        ImGui::Spacing();

        const auto& st_in = engine.state();
        float deg_now = st_in.steer_norm * (range_deg * 0.5f);

        ImVec2 p0 = ImGui::GetCursorScreenPos();
        float cx = p0.x + 185.0f, cy = p0.y + 62.0f, rad = 52.0f;
        ImDrawList* dl = ImGui::GetWindowDrawList();
        dl->AddCircle(ImVec2(cx, cy), rad, IM_COL32(60, 85, 115, 255), 48, 8.0f);
        float ang_rad = (deg_now - 90.0f) * 3.14159265f / 180.0f;
        ImVec2 rim_pt(cx + std::cos(ang_rad) * rad, cy + std::sin(ang_rad) * rad);
        dl->AddLine(ImVec2(cx, cy), rim_pt, IM_COL32(0, 229, 255, 255), 4.0f);
        dl->AddCircleFilled(rim_pt, 7.0f, IM_COL32(250, 204, 21, 255));
        ImGui::Dummy(ImVec2(370.0f, 124.0f));

        char deg_str[64];
        std::snprintf(deg_str, sizeof(deg_str), tr("Sterzo: %+.1f gradi  (%.0f%%)", "Steering: %+.1f deg  (%.0f%%)", "Lenkung: %+.1f Grad  (%.0f%%)", "Direccion: %+.1f grados  (%.0f%%)", "Direction: %+.1f degres  (%.0f%%)"), deg_now, st_in.steer_norm * 100.0f);
        ImGui::Text("%s", deg_str);
        ImGui::Spacing();

        char b_cl[48], b_br[48], b_th[48];
        std::snprintf(b_cl, sizeof(b_cl), tr("%s  %.0f%% (GREZZO %.0f%%)", "%s  %.0f%% (RAW %.0f%%)", "%s  %.0f%% (ROH %.0f%%)", "%s  %.0f%% (BRUTO %.0f%%)", "%s  %.0f%% (BRUT %.0f%%)"), tr("FRIZIONE","CLUTCH","KUPPLUNG","EMBRAGUE","EMBRAYAGE"), st_in.clutch_cal * 100.0f, st_in.clutch_norm * 100.0f);
        std::snprintf(b_br, sizeof(b_br), tr("%s  %.0f%% (GREZZO %.0f%%)", "%s  %.0f%% (RAW %.0f%%)", "%s  %.0f%% (ROH %.0f%%)", "%s  %.0f%% (BRUTO %.0f%%)", "%s  %.0f%% (BRUT %.0f%%)"), tr("FRENO","BRAKE","BREMSE","FRENO","FREIN"), st_in.brake_cal * 100.0f, st_in.brake_norm * 100.0f);
        std::snprintf(b_th, sizeof(b_th), tr("%s  %.0f%% (GREZZO %.0f%%)", "%s  %.0f%% (RAW %.0f%%)", "%s  %.0f%% (ROH %.0f%%)", "%s  %.0f%% (BRUTO %.0f%%)", "%s  %.0f%% (BRUT %.0f%%)"), tr("ACCELERATORE","THROTTLE","GAS","ACELERADOR","ACCELERATEUR"), st_in.throttle_cal * 100.0f, st_in.throttle_norm * 100.0f);

        ImGui::PushStyleColor(ImGuiCol_PlotHistogram, ImVec4(0.15f, 0.55f, 0.95f, 1.0f));
        ImGui::ProgressBar(st_in.clutch_cal, ImVec2(-1, 17.0f), b_cl);
        ImGui::PopStyleColor();

        ImGui::PushStyleColor(ImGuiCol_PlotHistogram, ImVec4(0.90f, 0.22f, 0.22f, 1.0f));
        ImGui::ProgressBar(st_in.brake_cal, ImVec2(-1, 17.0f), b_br);
        ImGui::PopStyleColor();

        ImGui::PushStyleColor(ImGuiCol_PlotHistogram, ImVec4(0.15f, 0.80f, 0.38f, 1.0f));
        ImGui::ProgressBar(st_in.throttle_cal, ImVec2(-1, 17.0f), b_th);
        ImGui::PopStyleColor();

        if (ImGui::TreeNode(tr("Curva, Zone Morte & Pedali Virtuali uinput", "Pedal Curves, Deadzones & Virtual uinput", "Pedal-Kurven & Virtuelle uinput-Pedale", "Curvas, Zonas Muertas y Pedales uinput", "Courbes & Pedales Virtuelles uinput"))) {
            bool vped_on = engine.virtual_pedals_enabled();
            if (ImGui::Checkbox(tr("Pedali Virtuali uinput (Applica curve in gioco)", "Virtual uinput Pedals (Apply curves in-game)", "Virtuelle uinput-Pedale (Im Spiel aktiv)", "Pedales Virtuales uinput (En juego)", "Pedales Virtuelles uinput (En jeu)"), &vped_on)) {
                engine.set_virtual_pedals_enabled(vped_on);
            }
            const char* pnames[3] = { tr("Friz.","Clutch","Kuppl.","Embr.","Embr."), tr("Freno","Brake","Bremse","Freno","Frein"), tr("Gas","Gas","Gas","Gas","Gaz") };
            for (int pi = 0; pi < 3; ++pi) {
                ImGui::PushID(pi);
                ImGui::Text("%-5s", pnames[pi]);
                ImGui::SameLine();
                ImGui::SetNextItemWidth(58.0f);
                ImGui::SliderInt("Min", &engine.pedal_curves[pi].dz_min_pct, 0, 25, "%d%%");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(58.0f);
                ImGui::SliderInt("Max", &engine.pedal_curves[pi].dz_max_pct, 75, 100, "%d%%");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(62.0f);
                ImGui::SliderFloat("Gam", &engine.pedal_curves[pi].gamma, 0.50f, 2.50f, "%.2f");
                ImGui::SameLine();
                ImGui::Checkbox("Inv", &engine.pedal_curves[pi].invert);
                ImGui::PopID();
            }
            ImGui::TreePop();
        }

        if (ImGui::TreeNode(tr("Diagnostica Kernel PIDFF & Avvio Automatico", "Kernel PIDFF Diagnostics & Autostart", "Kernel-PIDFF-Diagnose & Autostart", "Diagnostico Kernel PIDFF y Autoinicio", "Diagnostic Kernel PIDFF & Demarrage Auto"))) {
            bool pidff_ok = engine.is_pidff_module_loaded();
            ImGui::TextColored(pidff_ok ? ImVec4(0.15f, 0.85f, 0.45f, 1.0f) : ImVec4(0.95f, 0.55f, 0.15f, 1.0f),
                tr("Modulo Kernel PIDFF: %s | Frequenza: %.0f Hz", "Kernel PIDFF Module: %s | Polling: %.0f Hz", "Kernel-PIDFF-Modul: %s | Abfrage: %.0f Hz", "Modulo Kernel PIDFF: %s | Frecuencia: %.0f Hz", "Module Kernel PIDFF: %s | Frequence: %.0f Hz"), pidff_ok ? tr("ATTIVO (hid-universal-pidff)", "ACTIVE (hid-universal-pidff)", "AKTIV (hid-universal-pidff)", "ACTIVO (hid-universal-pidff)", "ACTIF (hid-universal-pidff)") : tr("STANDARD / NON RILEVATO", "STANDARD / NOT DETECTED", "STANDARD / NICHT ERKANNT", "ESTANDAR / NO DETECTADO", "STANDARD / NON DETECTE"), ImGui::GetIO().Framerate);

            std::filesystem::path autostart_file = std::filesystem::path(std::getenv("HOME") ? std::getenv("HOME") : ".") / ".config/autostart/opensimwheel-ffb-control.desktop";
            bool auto_boot = std::filesystem::exists(autostart_file);
            if (ImGui::Checkbox(tr("Avvia con Linux (ridotto a icona)", "Start with Linux (minimized)", "Mit Linux starten (minimiert)", "Iniciar con Linux (minimizado)", "Demarrer avec Linux (reduit)"), &auto_boot)) {
                std::error_code ec;
                if (auto_boot) {
                    std::filesystem::create_directories(autostart_file.parent_path(), ec);
                    FILE* af = std::fopen(autostart_file.c_str(), "w");
                    if (af) {
                        std::fprintf(af, "[Desktop Entry]\nType=Application\nName=OpenSimWheel FFB Control\nExec=%s/.local/bin/osw_ffb_control --minimized\nIcon=opensimwheel-ffb-control\nTerminal=false\n", std::getenv("HOME") ? std::getenv("HOME") : "");
                        std::fclose(af);
                    }
                } else {
                    std::filesystem::remove(autostart_file, ec);
                }
            }
            ImGui::SameLine();
            if (ImGui::SmallButton(tr("Copia Report", "Copy Report", "Bericht kopieren", "Copiar Informe", "Copier Rapport"))) {
                std::string rep = engine.build_diagnostic_report(gain_pct, auto_pct, range_deg, damper_pct, friction_pct, spring_pct);
                ImGui::SetClipboardText(rep.c_str());
            }
            ImGui::TreePop();
        }

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        int last_b = st_in.last_button_num;
        const char* active_lbl = (last_b >= 1 && last_b <= 96 && !engine.button_labels[last_b - 1].empty())
            ? engine.button_labels[last_b - 1].c_str() : "-";
        ImGui::Text(tr("Attivi: %d | Ultimo: #%d [%s] | Enc: %+d", "Active: %d | Last: #%d [%s] | Enc: %+d", "Aktiv: %d | Letzte: #%d [%s] | Enc: %+d", "Activos: %d | Ultimo: #%d [%s] | Enc: %+d", "Actifs: %d | Dernier: #%d [%s] | Enc: %+d"), st_in.active_button_count, last_b, active_lbl, st_in.rel_wheel_delta);
        for (int b = 0; b < 96; ++b) {
            if (b % 16 != 0) ImGui::SameLine(0.0f, 3.0f);
            bool on = st_in.buttons[b];
            bool has_lbl = !engine.button_labels[b].empty();
            ImVec4 col = on ? ImVec4(0.06f, 0.78f, 0.42f, 1.0f) : (has_lbl ? ImVec4(0.16f, 0.30f, 0.48f, 1.0f) : ImVec4(0.14f, 0.18f, 0.24f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_Button, col);
            char bl[8];
            std::snprintf(bl, sizeof(bl), "%d", b + 1);
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(2.0f, 2.0f));
            ImGui::Button(bl, ImVec2(19.5f, 16.0f));
            if (ImGui::IsItemHovered()) {
                if (has_lbl) ImGui::SetTooltip("BTN #%d: %s", b + 1, engine.button_labels[b].c_str());
                else ImGui::SetTooltip(tr("Tasto #%d (nessuna etichetta)", "BTN #%d (no label)", "Taste #%d (kein Label)", "Boton #%d (sin etiqueta)", "Bouton #%d (aucun libelle)"), b + 1);
            }
            ImGui::PopStyleVar();
            ImGui::PopStyleColor();
        }
        static char btn_lbl_buf[48] = "";
        static int last_synced_b = -1;
        if (last_b >= 1 && last_b <= 96 && last_b != last_synced_b) {
            last_synced_b = last_b;
            std::snprintf(btn_lbl_buf, sizeof(btn_lbl_buf), "%s", engine.button_labels[last_b - 1].c_str());
        }
        ImGui::SetNextItemWidth(250.0f);
        ImGui::InputTextWithHint("##BtnLbl", tr("Nome tasto/manettino (es. TC+, Pit)...", "Button/switch name (e.g. TC+, Pit)...", "Tasten-/Schaltername (z.B. TC+, Pit)...", "Nombre boton/selector (ej. TC+, Pit)...", "Nom bouton/selecteur (ex. TC+, Pit)..."), btn_lbl_buf, sizeof(btn_lbl_buf));
        ImGui::SameLine();
        if (ImGui::Button(tr("ASSEGNA", "ASSIGN", "ZUWEISEN", "ASIGNAR", "ASSIGNER"), ImVec2(105.0f, 22.0f)) && last_b >= 1 && last_b <= 96) {
            engine.button_labels[last_b - 1] = btn_lbl_buf;
            engine.save_button_labels();
        }
        ImGui::EndChild();

        ImGui::Spacing();
        ImGui::TextColored(ImVec4(0.95f, 0.82f, 0.30f, 1.0f), "%s: %s", tr("Stato", "Status", "Status", "Estado", "Etat"), engine.last_status().c_str());

        ImGui::End();
        ImGui::Render();
        int dw, dh;
        glfwGetFramebufferSize(window, &dw, &dh);
        glViewport(0, 0, dw, dh);
        glClearColor(0.055f, 0.075f, 0.105f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    engine.stop_all_effects();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
