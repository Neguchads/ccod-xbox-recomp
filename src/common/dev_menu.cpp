#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <imgui.h>
#include <algorithm>
#include <array>
#include <cfloat>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <unordered_map>
#include "app/app.h"
#include "core/log.h"
#include "kernel/kernel.h"
#include "area_names.h"
#include "stage_select.h"
#include "dev_runtime.h"
#include "recomp_menu.h"
#include "menu_input.h"
#include "menu_language.h"
#include "menu_language_ui.h"
#include "menu_defaults.h"
#include "menu_layout.h"
#include "menu_nav.h"
#include "game_cheat_rules.h"
#include "drop_rules.h"
#include "enemy_editor.h"
#include "menu_search.h"
#include "menu_search_index.h"
#include "presentation_math.h"
#include "report_gallery.h"
#include "scaled_clock.h"
#include "translation_pack_rules.h"
#include "render_pipeline.h"

namespace dev {
MenuNav nav{};
int page = 1;

render::RenderPipelineConfig g_pipeline_config{};
bool g_pipeline_initialized = false;

// Forward declarations
void GameMenuPage();
void General();
void Graphics();
void tools_menu();
void ControllerPage();
void CheatsPage();
void ModsPage();
void HUD_CAMERA();
void MinimapPage();
void SavesPage();
void ReportsGallery();
void LogsPage();
float LanguageButtonsWidth(float scale);
bool LanguageButtons(bool& english, float scale);
bool DrawCharacterSelection();
void ShowPage(int page_idx);

namespace {
char search_text[64]{};
bool search_keys = false, search_keys_focus = false;
std::string jump_label;
void ScrollIfJumped(const char* label) {
    if (jump_label.empty() || jump_label != label) return;
    ImGui::SetScrollHereY(.3f);
    jump_label.clear();
}
char profile_name[65] = "Meu perfil";
ImVec4 gold{ .88f, .76f, .50f, 1 }, crimson{ .75f, .19f, .25f, 1 };
const ImVec4 muted_text{ .77f, .70f, .61f, 1 };
ImFont* section_font = nullptr;
ImFont* brand_font = nullptr;
ImVec2 MenuSize(float width, float height) {
    const float scale = ImGui::GetIO().FontGlobalScale;
    return { width > 0 ? width * scale : width, height > 0 ? height * scale : height };
}
void DrawToast() {
    const std::string message = MenuText(ToastMessage().c_str(), menu_english.load());
    if (message.empty()) return;
    const auto& io = ImGui::GetIO();
    const float scale = std::clamp(std::min(io.DisplaySize.x / 1920.0f, io.DisplaySize.y / 1080.0f), .65f, 1.5f);
    const float max_width = std::max(160.0f, std::min(io.DisplaySize.x - 48.0f, 760.0f * scale) - 32.0f * scale);
    const ImVec2 text_size = ImGui::CalcTextSize(message.c_str(), nullptr, false, max_width);
    const ImVec2 padding{ 18.0f * scale, 12.0f * scale };
    const ImVec2 size{ text_size.x + padding.x * 2, text_size.y + padding.y * 2 };
    const ImVec2 position{ std::max(12.0f, (io.DisplaySize.x - size.x) * .5f), 18.0f * scale };
    const ImVec2 end{ position.x + size.x, position.y + size.y };
    auto* draw = ImGui::GetForegroundDrawList();
    draw->AddRectFilled(position, end, IM_COL32(12, 9, 12, 238), 7.0f * scale);
    draw->AddRect(position, end, IM_COL32(159, 130, 79, 255), 7.0f * scale, 0, 1.5f * scale);
    draw->AddText(ImGui::GetFont(), ImGui::GetFontSize(), { position.x + padding.x, position.y + padding.y },
        IM_COL32(245, 222, 173, 255), message.c_str(), nullptr, max_width);
}
void DrawFps(double fps) {
    if (!show_fps.load()) return;
    const auto& io = ImGui::GetIO();
    const float scale = std::clamp(std::min(io.DisplaySize.x / 1920.0f, io.DisplaySize.y / 1080.0f), .65f, 1.5f);
    char text[48];
    std::snprintf(text, sizeof(text), "%.0f FPS  %.1f ms", fps, fps > 0 ? 1000.0 / fps : 0.0);
    const float font = ImGui::GetFontSize() * 1.1f;
    const ImVec2 size = ImGui::GetFont()->CalcTextSizeA(font, FLT_MAX, 0, text);
    const ImVec2 padding{ 10 * scale, 6 * scale };
    const int corner = std::clamp(fps_corner.load(), 0, 3);
    const float margin = 12 * scale;
    const ImVec2 position{ corner & 1 ? io.DisplaySize.x - size.x - padding.x * 2 - margin : margin,
                          corner & 2 ? io.DisplaySize.y - size.y - padding.y * 2 - margin : margin };
    const ImU32 color = fps >= 55 ? IM_COL32(120, 230, 120, 255) : fps >= 30 ? IM_COL32(240, 210, 90, 255) : IM_COL32(240, 90, 90, 255);
    auto* draw = ImGui::GetForegroundDrawList();
    draw->AddRectFilled(position,{ position.x + size.x + padding.x * 2, position.y + size.y + padding.y * 2 },IM_COL32(0,0,0,170),4*scale);
    draw->AddText(ImGui::GetFont(),font,{position.x+padding.x,position.y+padding.y},color,text);
}

} // namespace

void ConfigureMenuFonts() {
    auto& io = ImGui::GetIO();
    char windows[MAX_PATH]{};
    const UINT length = GetWindowsDirectoryA(windows, MAX_PATH);
    if (!length || length >= MAX_PATH) { io.Fonts->AddFontDefault(); return; }
    const std::filesystem::path directory = std::filesystem::path(windows) / "Fonts";
    ImFontConfig config;
    config.OversampleH = 3; config.OversampleV = 2;
    config.RasterizerDensity = 3.0f;
    if (std::filesystem::is_regular_file(directory / "segoeui.ttf")) {
        io.FontDefault = io.Fonts->AddFontFromFileTTF((directory / "segoeui.ttf").string().c_str(), 20, &config);
    } else io.Fonts->AddFontDefault();
    if (std::filesystem::is_regular_file(directory / "segoeuib.ttf"))
        section_font = io.Fonts->AddFontFromFileTTF((directory / "segoeuib.ttf").string().c_str(), 25, &config);
    if (std::filesystem::is_regular_file(directory / "georgia.ttf"))
        brand_font = io.Fonts->AddFontFromFileTTF((directory / "georgia.ttf").string().c_str(), 34, &config);
}

void Draw(double fps) {
    static bool was_open=false, editing_item=false;
    static const bool checked_image = ValidateGodmodeImage();
    static const bool checked_character = ValidateCharacterSelection();
    (void)checked_image;
    (void)checked_character;
    RunIntegrationChecks();

    // Integração com o pipeline de render (TAA, FSR, HDR, DXR, DLSS)
    // A inicialização real requer o device D3D12 do SDK XboxXBERecomp.
    // Quando integrado, chamar render_pipeline.PrepareFrame(command_list)
    // no início de cada frame e render_pipeline.Execute(...) antes de
    // apresentar o frame na swap chain.
    if (g_pipeline_initialized) {
        // placeholder: pipeline configurado, aguarda integração com D3D12
    }

    GameMenuPage();

    if (!menu_open) { if(was_open) app::Save();was_open=false;editing_item=false;DrawToast();return; }
    static bool preview=false;
    if (!preview && std::getenv("COD_CHARACTER_PREVIEW")) {
        preview=true;
        character_preview_active.store(true);
        new_game_phase.store(NewGamePhase::Choosing);
    }
    TickCheats();
    if(language_dirty.exchange(false))app::Save();
    DrawMinimap();
    DrawFps(fps);
    if (DrawCharacterSelection()) {DrawToast();return;}
    if (!menu_open) { if(was_open) app::Save();was_open=false;editing_item=false;DrawToast();return; }
    const bool was_editing=editing_item || ImGui::IsAnyItemActive();
    if(!was_open) { nav.level=MenuNav::Level::Titles;nav.focus=true; }
    was_open=true;
    if (!CurrentReport().empty() && ReportStatus().find("Capturando") == 0 && page!=1) ShowPage(1);
    const float scale=ImGui::GetIO().FontGlobalScale;
    ImGuiStyle& style=ImGui::GetStyle();
    menu_preferences.Sanitize();
    gold={menu_preferences.highlight[0],menu_preferences.highlight[1],menu_preferences.highlight[2],1};
    crimson={menu_preferences.accent[0],menu_preferences.accent[1],menu_preferences.accent[2],1};
    style.WindowRounding=2*scale;style.ChildRounding=0;style.FrameRounding=3*scale;
    style.WindowPadding={24*scale,22*scale};style.ItemSpacing={14*scale,12*scale};
    style.FramePadding={12*scale,7*scale};style.ScrollbarSize=12*scale;
    style.ItemInnerSpacing={6*scale,4*scale};style.IndentSpacing=21*scale;
    style.GrabMinSize=12*scale;style.ScrollbarRounding=3*scale;
    style.Colors[ImGuiCol_WindowBg]={.065f,.043f,.048f,.985f};
    style.Colors[ImGuiCol_ChildBg]={.065f,.043f,.048f,1};
    style.Colors[ImGuiCol_Border]={.38f,.29f,.18f,1};
    style.Colors[ImGuiCol_Separator]={.32f,.24f,.16f,1};
    style.Colors[ImGuiCol_Text]={.96f,.92f,.85f,1};
    style.Colors[ImGuiCol_TextDisabled]=muted_text;
    style.Colors[ImGuiCol_Button]={.25f,.09f,.12f,1};
    style.Colors[ImGuiCol_ButtonHovered]={.38f,.12f,.17f,1};
    style.Colors[ImGuiCol_ButtonActive]={.48f,.15f,.20f,1};
    style.Colors[ImGuiCol_FrameBg]={.13f,.085f,.095f,1};
    style.Colors[ImGuiCol_FrameBgHovered]={.20f,.12f,.13f,1};
    style.Colors[ImGuiCol_FrameBgActive]={.26f,.14f,.15f,1};
    style.Colors[ImGuiCol_Header]={.34f,.10f,.14f,1};
    style.Colors[ImGuiCol_HeaderHovered]={.42f,.13f,.17f,1};
    style.Colors[ImGuiCol_HeaderActive]={.46f,.15f,.19f,1};
    style.Colors[ImGuiCol_NavHighlight]=gold;
    style.Colors[ImGuiCol_ScrollbarBg]={.07f,.045f,.05f,1};
    style.Colors[ImGuiCol_ScrollbarGrab]={.36f,.27f,.19f,1};
    style.Colors[ImGuiCol_ScrollbarGrabHovered]={.54f,.40f,.25f,1};
    style.Colors[ImGuiCol_TextSelectedBg]={.40f,.14f,.18f,1};
    ImVec2 screen=ImGui::GetIO().DisplaySize;
    const auto condition=menu_geometry_reset ? ImGuiCond_Always : ImGuiCond_Once;
    ImGui::SetNextWindowSizeConstraints({std::min(640.0f,screen.x),std::min(420.0f,screen.y)},screen);
    ImGui::SetNextWindowSize({std::min(screen.x-24,menu_preferences.width),std::min(screen.y-24,menu_preferences.height)},condition);
    ImGui::SetNextWindowPos({std::clamp(menu_preferences.x,0.0f,std::max(0.0f,screen.x-std::min(screen.x-24,menu_preferences.width))),std::clamp(menu_preferences.y,0.0f,std::max(0.0f,screen.y-std::min(screen.y-24,menu_preferences.height)))},condition);
    menu_geometry_reset=false;
    bool open=true;
    if (ImGui::Begin((std::string(MenuText("Castlevania | Ferramentas", menu_english.load()))+"###dev_tools").c_str(), &open, ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar)) {
        const ImVec2 pos=ImGui::GetWindowPos(),size=ImGui::GetWindowSize();
        menu_preferences.x=pos.x;menu_preferences.y=pos.y;menu_preferences.width=size.x;menu_preferences.height=size.y;menu_preferences.positioned=true;
        ImGui::GetWindowDrawList()->AddRect({pos.x+6,pos.y+6},{pos.x+size.x-6,pos.y+size.y-6},IM_COL32(105,78,39,255));
        ImGui::PushFont(brand_font);ImGui::TextColored(gold,"Castlevania");ImGui::PopFont();
        ImGui::SameLine();ImGui::PushFont(section_font);ImGui::TextColored(crimson,"Curse of Darkness");ImGui::PopFont();
        char status[64];std::snprintf(status,sizeof(status),"%.0f FPS  |  %.2fx",fps,speed.load());
        const float languages=LanguageButtonsWidth(scale);
        ImGui::SameLine(std::max(ImGui::GetCursorPosX(),size.x-ImGui::CalcTextSize(status).x-languages-40*scale));
        ImGui::TextColored(muted_text,"%s",status);
        ImGui::SameLine(std::max(ImGui::GetCursorPosX(),size.x-languages-24*scale));
        bool english = menu_english.load();
        if(LanguageButtons(english,scale)) menu_english.store(english);
        if(kernel::g_base) {
            ImGui::Separator();
            ImGui::TextColored(gold,"%s",MenuText("Dev menu", menu_english.load()));
            ImGui::Separator();
            if (ImGui::BeginTabBar("dev_tabs", ImGuiTabBarFlags_NoCloseWithMiddleMouseButton)) {
                if (ImGui::BeginTabItem(MenuText("Jogabilidade", menu_english.load()))) {
                    General();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(MenuText("Vídeo e áudio", menu_english.load()))) {
                    Graphics();
                    tools_menu();
                    ImGui::Separator();
                    ImGui::TextColored(gold,"%s",MenuText("Pipeline de renderizacao", menu_english.load()));
                    ImGui::Separator();
                    ImGui::Checkbox(MenuText("TAA (anti-aliasing temporal)", menu_english.load()), &g_pipeline_config.taa_enabled);
                    ImGui::Checkbox(MenuText("FSR (upscaling)", menu_english.load()), &g_pipeline_config.fsr_enabled);
                    ImGui::Checkbox(MenuText("HDR (alto alcance dinamico)", menu_english.load()), &g_pipeline_config.hdr_enabled);
                    ImGui::Checkbox(MenuText("DXR (ray tracing)", menu_english.load()), &g_pipeline_config.dxr_enabled);
                    ImGui::Checkbox(MenuText("DLSS (upscaling NVIDIA)", menu_english.load()), &g_pipeline_config.dlss_enabled);
                    if (ImGui::Button(MenuText("Aplicar pipeline", menu_english.load()))) {
                        g_pipeline_initialized = true;
                        LOGI("render_pipeline: configuracao aplicada");
                    }
                    ImGui::SameLine();
                    if (g_pipeline_initialized) {
                        ImGui::TextColored(ImVec4(0,1,0,1), "%s", MenuText("ativo", menu_english.load()));
                    } else {
                        ImGui::TextColored(ImVec4(1,1,0,1), "%s", MenuText("pendente", menu_english.load()));
                    }
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(MenuText("Controles", menu_english.load()))) {
                    ControllerPage();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(MenuText("Cheats", menu_english.load()))) {
                    CheatsPage();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(MenuText("Mods", menu_english.load()))) {
                    ModsPage();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(MenuText("HUD-Câmera", menu_english.load()))) {
                    HUD_CAMERA();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(MenuText("Minimap", menu_english.load()))) {
                    MinimapPage();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(MenuText("Saves e sessao", menu_english.load()))) {
                    SavesPage();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(MenuText("Relatorios", menu_english.load()))) {
                    ReportsGallery();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(MenuText("Logs e travamentos", menu_english.load()))) {
                    LogsPage();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(MenuText("Encerrar", menu_english.load()))) {
                    ImGui::TextWrapped("%s",MenuText("Para sair do jogo, pressione Alt+F4 ou use o menu do sistema.", menu_english.load()));
                    ImGui::Separator();
                    if(ImGui::Button(MenuText("Reiniciar no titulo / carregar save", menu_english.load()))) ImGui::OpenPopup("###confirm_restart");
                    if(ImGui::BeginPopupModal((std::string(MenuText("Confirmar reinicio", menu_english.load()))+"###confirm_restart").c_str(),nullptr,ImGuiWindowFlags_AlwaysAutoResize)) {
                        ImGui::TextUnformatted(MenuText("O progresso nao salvo sera perdido. Seus saves gravados ficam preservados.", menu_english.load()));
                        if(ImGui::Button(MenuText("Reiniciar no titulo", menu_english.load()))) { app::Save();RequestTitleRestart();ImGui::CloseCurrentPopup(); }
                        ImGui::SameLine();if(ImGui::Button(MenuText("Continuar jogando", menu_english.load()))) ImGui::CloseCurrentPopup();
                        ImGui::EndPopup();
                    }
                    ImGui::Separator();
                    if(ImGui::Button(MenuText("Sair do jogo", menu_english.load()))) {}
                }
                ImGui::EndTabBar();
            }
        }
        ImGui::End();
    }
}

// ============================================================================
// Stub de páginas do menu dev (implementacao completa pendente)
// ============================================================================

void General() {
    ImGui::TextUnformatted("Jogabilidade:");
    ImGui::Separator();

    // Warp para área — permite testar texturas em locais específicos (Issue #4: água/clouds na Abandoned Castle).
    static int warp_stage = 6; // Dracula's Castle
    static int area_idx = 3; // índice padrão = Dracula's Castle (6)
    static int warp_room = 0;
    static bool warp_sent = false;

    const char* area_labels[] = {
        "Garibaldi Temple (2)", "Eneomaos Machine Tower (3)",
        "Aiolon Ruins (4)", "Dracula's Castle (6)",
        "Forest of Jigramunt (8)", "Infinite Corridor (9)",
        "Mortvia Aqueduct (10)", "Cordova (11)", "Baljhet Mountains (13)"
    };
    const int area_values[] = {2, 3, 4, 6, 8, 9, 10, 11, 13};
    const int area_count = IM_ARRAYSIZE(area_labels);

    if (ImGui::Combo("##warp_area", &area_idx, area_labels, area_count)) {
        warp_stage = area_values[area_idx];
    }
    ImGui::SameLine();
    ImGui::InputInt("Sala", &warp_room);
    ImGui::SameLine();
    if (ImGui::Button("Ir para##warp")) {
        auto all = dev::stage_select::AllDestinations();
        for (size_t i = 0; i < all.size(); ++i) {
            if (all[i].stage == static_cast<uint8_t>(warp_stage) &&
                all[i].room == static_cast<uint8_t>(warp_room)) {
                dev::stage_select::request.store(
                    dev::stage_select::Pack(dev::stage_select::MakeRequest(
                        all[i], static_cast<unsigned>(dev::stage_select::kNativeEntryCount + i),
                        dev::stage_select::NowMs())));
                warp_sent = true;
                break;
            }
        }
    }
    ImGui::SameLine();
    if (warp_sent) {
        ImGui::TextColored(ImVec4(0, 1, 0, 1), "Warp enviado");
        warp_sent = false;
    }
    ImGui::Text("Dicas: Abandoned Castle = área 6 (sala 0 = entrada). Água e nuvens ficam nas salas externas.");
    ImGui::Separator();
}

void Graphics() {
    ImGui::TextUnformatted("Video e audio: em implementacao.");
}

void tools_menu() {
    ImGui::TextUnformatted("Ferramentas: em implementacao.");
}

void ControllerPage() {
    ImGui::TextUnformatted("Controles: em implementacao.");
}

void CheatsPage() {
    ImGui::TextUnformatted("Cheats:");
    ImGui::Separator();
    bool fairy = dev::fairy_no_push_hector.load();
    if (ImGui::Checkbox(MenuText("Fada nao empurra Hector", menu_english.load()), &fairy)) {
        dev::fairy_no_push_hector.store(fairy);
    }
    ImGui::SameLine();
    ImGui::TextDisabled("Opt-in: impede a fada de empurrar Hector (comportamento vanilla quando desligado).");
}

void ModsPage() {
    ImGui::TextUnformatted("Mods: em implementacao.");
}

void HUD_CAMERA() {
    ImGui::TextUnformatted("HUD-Camera: em implementacao.");
}

void MinimapPage() {
    ImGui::TextUnformatted("Minimapa: em implementacao.");
}

void SavesPage() {
    ImGui::TextUnformatted("Saves e sessao: em implementacao.");
}

void ReportsGallery() {
    ImGui::TextUnformatted("Relatorios: em implementacao.");
}

void LogsPage() {
    ImGui::TextUnformatted("Logs e travamentos: em implementacao.");
}

bool DrawCharacterSelection() {
    return false;
}

void ShowPage(int /*page_idx*/) {
    // sem operacao por enquanto
}

} // namespace dev
