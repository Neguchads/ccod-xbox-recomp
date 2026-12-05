#pragma once
#include <atomic>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <memory>
#include <string>
#include <vector>
#include "core/input.h"
#include "controller_map.h"
#include "texture_pack.h"
#include "menu_preferences.h"

namespace dev {
inline std::atomic<bool> menu_open{false}, muted{false}, keyboard{true}, mouse_camera{true};
inline std::atomic<bool> controller_shortcut{true};
inline std::atomic<bool> minimap_enabled{true};
inline std::atomic<bool> minimap_rotating{true};
inline std::atomic<float> camera_heading{0};
inline std::atomic<float> minimap_scale{1.0f},minimap_opacity{.8f},minimap_zoom{1.0f};
// Posicao do minimapa na tela, 0..1 em cada eixo (1,0 = canto superior direito)
inline std::atomic<float> minimap_x{1.0f},minimap_y{0.0f};
inline std::atomic<bool> hud_enabled{true},hud_quick_hide{false},hud_always_visible{false};
inline std::atomic<float> hud_scale{.5f},hud_hide_delay{1.0f};
inline std::atomic<float> game_menu_scale{1.0f};
inline std::atomic<bool> game_menu_live{false};
inline std::atomic<bool> ptbr_enabled{false},language_dirty{false};
bool NativeMenuActive(uint8_t* base);
void SelectTextLanguage(int language);
bool TranslationPackAvailable();
bool VerifyLanguageHooks();
bool VerifyMenuBackground();
inline std::atomic<int> camera_mode{0};
inline std::atomic<bool> camera_live{false};
inline std::atomic<float> camera_distance{1.0f},camera_height{0.0f},camera_field{1.0f},camera_fly_speed{600};
// graus somados aos angulos nativos da view (Personalizada e Livre)
inline std::atomic<float> camera_yaw{0},camera_pitch{0},camera_roll{0};
// contador de FPS por cima do jogo; canto 0..3 = sup. esq., sup. dir., inf. esq., inf. dir.
inline std::atomic<bool> show_fps{false};
inline std::atomic<int> fps_corner{1};
// sombra stencil do personagem; desligada por padrao porque aparecia longe dele (relatos de 25/10 e 26/10)
inline std::atomic<bool> character_shadow{false};
inline std::atomic<int> draw_distance_percent{100}, fog_distance_percent{100};
void ValidateViewDistanceImage(uint8_t* base);
bool ViewDistanceSupported();
inline std::atomic<int> gameplay_fov_percent{100};
bool GameplayFovSupported();
// Diagnostico > Registrar desempenho: as linhas "perf:" do XBE_PERF, so nesta sessao (nao salvo)
inline std::atomic<bool> perf_log{false};
// Pesquisa: registra no log os inteiros do inimigo alvo que caem entre quadros (so nesta sessao)
inline std::atomic<bool> enemy_probe{false};
inline std::atomic<float> orbit_smoothing{8.0f};
void OrbitCameraInput(input::Pad& pad,int mouse_x,int mouse_y);
void FreeCameraInput(input::Pad& pad,bool forward,bool back,bool left,bool right,bool up,bool down,int mouse_x,int mouse_y);
bool VerifyHudHooks();
bool VerifyIndicatorHooks();
bool VerifyCameraHooks();
bool VerifyEnemyEditorHooks();
inline std::atomic<bool> invert_mouse_x{true}, invert_mouse_y{false};
inline std::atomic<bool> invert_mouse_wheel{false};
// A opcao "inverter camera" do jogo so troca o eixo vertical (sub_002FDF90); o horizontal fica com o port.
inline std::atomic<bool> invert_stick_x{false}, invert_stick_y{false};
// Controle de cursor: true = visivel, false = escondido. Usa ShowCursor balanceado.
inline std::atomic<bool> cursor_should_be_visible{true};
void UpdateCursorVisibility();
inline std::atomic<int> stick_deadzone_percent{0};
inline std::atomic<bool> godmode{false}, godmode_ready{false};
inline std::atomic<unsigned> prevented_damage{0};
enum class NewGamePhase { Idle, Choosing, Starting };
inline std::atomic<NewGamePhase> new_game_phase{NewGamePhase::Idle};
inline std::atomic<int> new_game_character{0};
inline std::atomic<bool> character_selection_ready{false};
inline std::atomic<bool> character_preview_active{false};
inline bool CharacterChoosing() { return new_game_phase.load() == NewGamePhase::Choosing; }
inline bool UiCapturing() { return menu_open.load() || CharacterChoosing(); }
// padrao: o jogo segue rodando com o menu aberto (analogicos continuam no jogo)
inline std::atomic<bool> pause_with_menu{false}, pause_unfocused{false};
// idioma das ferramentas: falso = portugues (padrao), verdadeiro = ingles; o idioma do jogo e outra opcao
inline std::atomic<bool> menu_english{false};
// barra do menu sendo ajustada: o analogico esquerdo arrasta a barra e nao anda
inline std::atomic<bool> menu_adjusting{false};
// Dificuldade: multiplicadores do dano em vida (stat 6) do jogador (slot 0) e dos Innocent Devils (outros slots)
inline std::atomic<float> damage_taken{1.0f},devil_damage_taken{1.0f};
// Multiplica a vida maxima dos inimigos (sub_00090660); vale para quem nasce depois da mudanca.
inline std::atomic<float> enemy_hp{1.0f};
// Tamanho de todos os inimigos (escala nativa no ator); multiplica o ajuste por tipo do mod Editor.
inline std::atomic<float> enemy_scale{1.0f};
// Aleatorio: cada inimigo sorteia tamanho e vida nas faixas; elite (chance em %) multiplica por cima.
inline std::atomic<bool> enemy_random{false};
inline std::atomic<float> enemy_random_scale_min{.8f},enemy_random_scale_max{1.3f};
inline std::atomic<float> enemy_random_hp_min{1.0f},enemy_random_hp_max{1.5f};
inline std::atomic<float> enemy_elite_chance{0.0f},enemy_elite_scale{2.0f},enemy_elite_hp{3.0f};
// Drops (sub_0008EF10): chance dos itens e dos cristais dos Innocent Devils, cristais por drop,
// item sorteado da tabela de drops do jogo e tamanho dos itens soltos no chao.
inline std::atomic<float> drop_rate{1.0f},crystal_rate{1.0f},crystal_amount{1.0f},item_scale{1.0f};
inline std::atomic<bool> random_drops{false};
bool VerifyDropHooks();
// Diagnostico do cristal (drop_edits.cpp): gravacoes dos atributos 73/29 e resumo para o report.txt.
void NoteCrystalAttributeWrite(uint32_t root, uint32_t id, uint32_t stat, int32_t value, bool absolute);
std::string CrystalDiagnosticReport();
// Economia: multiplicador do ganho de ouro (stat 111) e EXP (stat 3); compras sem gastar ouro
inline std::atomic<float> gold_gain{1.0f},exp_gain{1.0f};
inline std::atomic<bool> free_shopping{false};
// MP infinito: gasto de MP do Hector (atributo 32) zerado no setter
inline std::atomic<bool> infinite_mp{false};
// Simula o save de Lament of Innocence (PS2) para liberar o bonus Moai em jogo novo ou ao carregar
inline std::atomic<bool> lament_save{false};
// Apresentacao: brilho (soma), contraste e saturacao (1 = original)
inline std::atomic<float> brightness{0.0f},contrast{1.0f},saturation{1.0f};
inline constexpr float kDefaultSharpening = 30.0f;
inline std::atomic<int> presentation_antialias{0};
// Proporcao da tela: 0 automatica, 1 4:3, 2 16:9, 3 16:10 (cod_view::kAspect*).
inline std::atomic<int> presentation_aspect{0};
// Proporcao com que o jogo criou o dispositivo (4:3 ou 16:9); corrige a projecao se a pedida diferir.
inline std::atomic<float> presentation_boot_aspect{0};
bool PresentationWidescreen();
float PresentationAspect();
float PresentationProjectionScaleX();
inline std::atomic<float> sharpening{kDefaultSharpening};
inline std::atomic<bool> mute_unfocused{false};
// Menu dev aberto pausa jogo, relogio, vblank e audio (fora da escolha de personagem, que precisa do jogo).
bool GameFocused();
inline bool GamePaused() {
    return ((menu_open.load() && pause_with_menu.load()) || (pause_unfocused.load() && !GameFocused())) &&
        !CharacterChoosing();
}
void PauseClock(bool paused);
bool ValidateCharacterSelection();
bool VerifyCharacterSelection();
inline std::atomic<float> volume{.8f}, balance{0}, sensitivity{.012f}, camera_zoom_speed{.1f}, speed{1};
inline std::atomic<int> shader{0};
inline std::atomic<bool> texture_dump{false};
inline std::atomic<bool> texture_packs{false},translation_textures{false};
// Toggle opt-in: impede que a fada empurre o Hector (default off, comportamento vanilla)
inline std::atomic<bool> fairy_no_push_hector{false};
void ValidateFairyPushImage(uint8_t* base);
bool HdTexturesActive();
inline std::atomic<unsigned> texture_generation{0}, texture_replacements{0}, texture_exports{0};
struct Binding { const char* action; int key; int button; };
struct Mod { std::string name; std::filesystem::path root; bool enabled; };
struct Cheat {
    std::string name;
    uint32_t address = 0, expected = 0, value = 0, original = 0;
    int width = 4;
    bool enabled = false, applied = false;
    std::string status;
};
std::vector<Binding> Bindings();
void BeginBinding(int index);
void SetBinding(int index, int key);
void ClearBindings();
void ResetBindings();
// Mapeamento do controle (jogador 1): botao do jogo -> botao fisico. Menu dev e atalhos usam o fisico.
ControllerMap ControllerMapping();
void SetControllerMapping(const ControllerMap& map);
void BeginControllerCapture(int target);
void CancelControllerCapture();
int ControllerCaptureTarget();
bool ControllerConnected();
void Initialize();
void ShutdownInput();
void RequestTitleRestart();
void Load(const void* table);
void Save(void* table);
std::array<std::string,3> UserProfileNames();
int SelectedProfile();
void SetSelectedProfile(int selection);
bool SaveUserProfile(int slot,const std::string& name);
bool ApplyProfile(int selection);
bool VerifyProfileStorage();
void Draw(double fps);
void DrawMinimap();
void ConfigureMenuFonts();
void UpdateUiInput();
void ProcessControllerShortcut(input::Pad& pad);
// log=false para a barra do menu, que chama a cada quadro do arraste (registra ao soltar).
void SetSpeed(float factor, bool log = true);
uint64_t VirtualNanoseconds();
int64_t RealWaitNanoseconds(int64_t virtual_ns);
bool ValidateGodmodeImage();
bool VerifyGodmodeOriginal();
// Cheats de botao: vida cheia (sem reviver) e ouro no limite do jogo; falso se nada mudou.
bool RefillPlayerHp();
bool RefillPlayerMp();
bool MaxPlayerGold();
bool VerifySpeedRuntime();
void Pad(int port, input::Pad& pad);
bool Message(void* hwnd, uint32_t msg, uintptr_t wp, intptr_t lp, intptr_t* result);
void Window(void* hwnd);
void ApplyAudio(float* frames, uint32_t count);
void CaptureBug();
std::optional<std::filesystem::path> TakeScreenshotRequest();
void ScreenshotDone(bool ok);
std::filesystem::path CurrentReport();
std::string ReportStatus();
bool SaveReport(const std::string& title, const std::string& text);
std::optional<std::filesystem::path> SaveF3Report(const std::filesystem::path& capture_dir);
// Previa da captura no menu: o menu pede o arquivo, o backend sobe a textura e devolve o id do ImGui.
struct ReportPreview { std::filesystem::path path; uint64_t texture = 0; uint32_t width = 0, height = 0; };
void RequestReportPreview(const std::filesystem::path& bmp);
std::optional<std::filesystem::path> TakeReportPreviewRequest();
void SetReportPreview(const std::filesystem::path& bmp, uint64_t texture, uint32_t width, uint32_t height);
ReportPreview CurrentReportPreview();
void NotifyToast(const std::string& message);
std::string ToastMessage();
std::vector<Mod>& Mods();
std::vector<Cheat>& Cheats();
void ReloadMods();
void EnableMod(size_t index, bool enabled);
void ReloadCheats();
void TickCheats();
bool ToggleCheat(Cheat& cheat, bool enabled);
std::optional<std::filesystem::path> ModFile(const std::filesystem::path& relative);
std::optional<std::filesystem::path> ModTexture(uint64_t hash);
std::shared_ptr<const TextureImage> ReplacementTexture(uint64_t hash);
void DumpTexture(uint64_t hash, uint32_t width, uint32_t height, const std::vector<uint8_t>& pixels);
std::filesystem::path Root();
bool ConsumeTestRequest();
void RunIntegrationChecks();

// Quick Save: slots numerados 0..kQuickSaveSlots-1 para salvar/carregar rapido.
// Nao sobrescreve saves nativos do jogo; arquivos proprios em hdd/quicksave/.
inline constexpr uint32_t kQuickSaveSlots = 10;
struct QuickSaveSlot {
    uint32_t index = 0;
    uint64_t timestamp = 0;  // epoch ms quando salvo
    uint32_t stage = 0;      // area atual (se disponivel)
    uint32_t room = 0;       // sala atual (se disponivel)
    std::string label;       // nome opcional do jogador
};
// Retorna lista de slots com metadados (apenas os que tem save).
std::vector<QuickSaveSlot> QuickSaveList();
// Salva o estado atual no slot (retorna false se nao suportado ou erro).
bool QuickSave(uint32_t slot, const std::string& label);
// Carrega o estado do slot (retorna false se nao existe ou erro).
bool QuickLoad(uint32_t slot);
// Apaga o save do slot.
bool QuickSaveDelete(uint32_t slot);
// Verifica se o slot tem save valido.
bool QuickSaveExists(uint32_t slot);

// ---------- Quick Save Automato ----------
// Configuracao de auto-save (carregada/salva em settings.toml).
inline std::atomic<bool> quicksave_enabled{false};   // auto-save ligado/desligado
inline std::atomic<uint32_t> quicksave_interval_ms{300000};  // 5 minutos default
inline std::atomic<uint32_t> quicksave_slot{0};      // slot usado pelo auto-save
inline std::atomic<uint64_t> quicksave_last_ms{0};   // ultimo auto-save (ms)
inline std::atomic<uint32_t> quicksave_last_stage{0}; // ultima area salva
inline std::atomic<uint32_t> quicksave_last_room{0};  // ultima sala salva

// Auto-save: chamada a cada quadro pelo loop principal. Salva so se passou o intervalo
// ou se mudou a area/sala. Nao sobrescreve saves manuais do jogador.
void QuickSaveAuto();

// Carrega o ultimo quick save automatico ao iniciar o jogo (se habilitado).
bool QuickLoadAuto();

// Atualiza o ultimo stage/room conhecidos (chamado a cada quadro).
void QuickSaveTrackStageRoom(uint32_t stage, uint32_t room);

// Auto-save: chamada a cada quadro pelo loop principal.
void QuickSaveAuto();

// Carrega o ultimo quick save automatico ao iniciar o jogo (se habilitado).
bool QuickLoadAuto();

// Le o stage/room atuais da memoria do jogo.
bool ReadStageRoom(uint32_t& stage, uint32_t& room);

// Retorna o ultimo stage conhecido.
inline uint32_t QuickSaveLastStage() { return quicksave_last_stage.load(); }
// Retorna o ultimo room conhecido.
inline uint32_t QuickSaveLastRoom() { return quicksave_last_room.load(); }
}
