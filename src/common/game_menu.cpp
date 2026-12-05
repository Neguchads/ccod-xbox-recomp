#include "dev_menu.h"
#include "recomp_menu.h"
#include "app/app.h"
#include "core/log.h"
#include "kernel/kernel.h"
#include "dev_runtime.h"
#include "imgui.h"
#include <windows.h>

namespace dev {
namespace {

static RecompMenu *game_menu = nullptr;
static bool game_menu_open = false;

// ---------- Video ----------
static int menu_get_fullscreen(void *ctx, const RecompMenuItem *item, int *out) {
    *out = app::Get().display_mode == app::DisplayMode::Fullscreen ? 1 : 0;
    return 1;
}
static int menu_set_fullscreen(void *ctx, const RecompMenuItem *item, int value) {
    auto &s = app::Get();
    s.display_mode = value ? app::DisplayMode::Fullscreen : app::DisplayMode::Windowed;
    app::ApplyDisplay();
    app::Save();
    return 1;
}
static int menu_get_window_scale(void *ctx, const RecompMenuItem *item, int *out) {
    *out = app::Get().render_percent;
    return 1;
}
static int menu_set_window_scale(void *ctx, const RecompMenuItem *item, int value) {
    auto &s = app::Get();
    s.render_percent = value;
    app::ApplyDisplay();
    app::Save();
    return 1;
}
static int menu_get_vsync(void *ctx, const RecompMenuItem *item, int *out) {
    *out = app::Get().vsync ? 1 : 0;
    return 1;
}
static int menu_set_vsync(void *ctx, const RecompMenuItem *item, int value) {
    auto &s = app::Get();
    s.vsync = value != 0;
    app::Save();
    return 1;
}
static int menu_get_shader(void *ctx, const RecompMenuItem *item, int *out) {
    *out = dev::shader.load();
    return 1;
}
static int menu_set_shader(void *ctx, const RecompMenuItem *item, int value) {
    dev::shader.store(value);
    app::Save();
    return 1;
}
static const char *const shader_choices[] = { "Original", "Grayscale", "Light CRT", "Sharpen" };
static const int shader_values[] = { 0, 1, 2, 3 };

// ---------- Audio ----------
static int menu_get_volume(void *ctx, const RecompMenuItem *item, int *out) {
    *out = int(dev::volume.load() * 100.0f);
    return 1;
}
static int menu_set_volume(void *ctx, const RecompMenuItem *item, int value) {
    dev::volume.store(value / 100.0f);
    app::Save();
    return 1;
}
static int menu_get_muted(void *ctx, const RecompMenuItem *item, int *out) {
    *out = dev::muted.load() ? 1 : 0;
    return 1;
}
static int menu_set_muted(void *ctx, const RecompMenuItem *item, int value) {
    dev::muted.store(value != 0);
    app::Save();
    return 1;
}

// ---------- Cheats ----------
static int menu_get_godmode(void *ctx, const RecompMenuItem *item, int *out) {
    *out = dev::godmode.load() ? 1 : 0;
    return 1;
}
static int menu_set_godmode(void *ctx, const RecompMenuItem *item, int value) {
    dev::godmode.store(value != 0);
    app::Save();
    return 1;
}
static int menu_get_infinite_mp(void *ctx, const RecompMenuItem *item, int *out) {
    *out = dev::infinite_mp.load() ? 1 : 0;
    return 1;
}
static int menu_set_infinite_mp(void *ctx, const RecompMenuItem *item, int value) {
    dev::infinite_mp.store(value != 0);
    app::Save();
    return 1;
}
static int menu_get_fairy(void *ctx, const RecompMenuItem *item, int *out) {
    *out = dev::fairy_no_push_hector.load() ? 1 : 0;
    return 1;
}
static int menu_set_fairy(void *ctx, const RecompMenuItem *item, int value) {
    dev::fairy_no_push_hector.store(value != 0);
    app::Save();
    return 1;
}

// ---------- System actions ----------
static int menu_action_resume(void *ctx, const RecompMenuItem *item) {
    (void)ctx; (void)item;
    return 1;
}
static int menu_action_reset(void *ctx, const RecompMenuItem *item) {
    (void)ctx; (void)item;
    RequestTitleRestart();
    return 1;
}
static int menu_action_return_launcher(void *ctx, const RecompMenuItem *item) {
    (void)ctx; (void)item;
    return 1;
}
static int menu_action_quit(void *ctx, const RecompMenuItem *item) {
    (void)ctx; (void)item;
    return 1;
}

// ---------- Item definitions ----------
static RecompMenuItem game_menu_items[] = {
    {RECOMP_MENU_KEY_FULLSCREEN, "Video", "Fullscreen", "Janela ou tela cheia", RECOMP_MENU_BOOL, 0, 1, 1, nullptr, 0, nullptr},
    {RECOMP_MENU_KEY_WINDOW_SCALE, "Video", "Resolucao interna", "Escala de renderizacao", RECOMP_MENU_INT, 25, 200, 25, nullptr, 0, nullptr},
    {RECOMP_MENU_KEY_VSYNC, "Video", "VSync", "Sincronia vertical", RECOMP_MENU_BOOL, 0, 1, 1, nullptr, 0, nullptr},
    {RECOMP_MENU_KEY_SHADER, "Video", "Shader de apresentacao", "Efeito de pos-processo", RECOMP_MENU_CHOICE, 0, 3, 1, shader_choices, 4, shader_values},
    {RECOMP_MENU_KEY_AUDIO_VOLUME, "Audio", "Volume", "Volume geral do jogo", RECOMP_MENU_INT, 0, 100, 5, nullptr, 0, nullptr},
    {RECOMP_MENU_KEY_HD_TEXTURES, "Audio", "Texturas HD", "Pacotes de textura PNG", RECOMP_MENU_BOOL, 0, 1, 1, nullptr, 0, nullptr},
    {RECOMP_MENU_KEY_GODMODE, "Cheats", "Godmode", "Dano bloqueado para o jogador", RECOMP_MENU_BOOL, 0, 1, 1, nullptr, 0, nullptr},
    {RECOMP_MENU_KEY_INFINITE_MP, "Cheats", "MP infinito", "MP de Hector nunca acaba", RECOMP_MENU_BOOL, 0, 1, 1, nullptr, 0, nullptr},
    {RECOMP_MENU_KEY_FAIRY_NO_PUSH, "Cheats", "Fada nao empurra Hector", "Toggle opt-in para a fada nao empurrar", RECOMP_MENU_BOOL, 0, 1, 1, nullptr, 0, nullptr},
    {RECOMP_MENU_KEY_RESUME, "Sistema", "Voltar ao jogo", "Fecha o menu e continua", RECOMP_MENU_ACTION, 0, 0, 0, nullptr, 0, nullptr},
    {RECOMP_MENU_KEY_RESET, "Sistema", "Reiniciar no titulo", "Volta para a tela de titulo", RECOMP_MENU_ACTION, 0, 0, 0, nullptr, 0, nullptr},
    {RECOMP_MENU_KEY_RETURN_LAUNCHER, "Sistema", "Voltar ao launcher", "Sai para o selecionador de jogos", RECOMP_MENU_ACTION, 0, 0, 0, nullptr, 0, nullptr},
    {RECOMP_MENU_KEY_QUIT, "Sistema", "Sair do jogo", "Fecha o jogo completamente", RECOMP_MENU_ACTION, 0, 0, 0, nullptr, 0, nullptr},
};

static int menu_get_value(void *ctx, const RecompMenuItem *item, int *out) {
    if (!item->key) return 0;
    if (strcmp(item->key, RECOMP_MENU_KEY_FULLSCREEN) == 0) return menu_get_fullscreen(ctx, item, out);
    if (strcmp(item->key, RECOMP_MENU_KEY_WINDOW_SCALE) == 0) return menu_get_window_scale(ctx, item, out);
    if (strcmp(item->key, RECOMP_MENU_KEY_VSYNC) == 0) return menu_get_vsync(ctx, item, out);
    if (strcmp(item->key, RECOMP_MENU_KEY_SHADER) == 0) return menu_get_shader(ctx, item, out);
    if (strcmp(item->key, RECOMP_MENU_KEY_AUDIO_VOLUME) == 0) return menu_get_volume(ctx, item, out);
    if (strcmp(item->key, RECOMP_MENU_KEY_HD_TEXTURES) == 0) { *out = dev::texture_packs.load() ? 1 : 0; return 1; }
    if (strcmp(item->key, RECOMP_MENU_KEY_PTBR) == 0) { *out = dev::ptbr_enabled.load() ? 1 : 0; return 1; }
    if (strcmp(item->key, RECOMP_MENU_KEY_GODMODE) == 0) return menu_get_godmode(ctx, item, out);
    if (strcmp(item->key, RECOMP_MENU_KEY_INFINITE_MP) == 0) return menu_get_infinite_mp(ctx, item, out);
    if (strcmp(item->key, RECOMP_MENU_KEY_FAIRY_NO_PUSH) == 0) return menu_get_fairy(ctx, item, out);
    if (strcmp(item->key, RECOMP_MENU_KEY_QUICKSAVE_SLOT) == 0) { *out = dev::quicksave_slot.load(); return 1; }
    return 0;
}

static int menu_set_value(void *ctx, const RecompMenuItem *item, int value) {
    if (!item->key) return 0;
    if (strcmp(item->key, RECOMP_MENU_KEY_FULLSCREEN) == 0) return menu_set_fullscreen(ctx, item, value);
    if (strcmp(item->key, RECOMP_MENU_KEY_WINDOW_SCALE) == 0) return menu_set_window_scale(ctx, item, value);
    if (strcmp(item->key, RECOMP_MENU_KEY_VSYNC) == 0) return menu_set_vsync(ctx, item, value);
    if (strcmp(item->key, RECOMP_MENU_KEY_SHADER) == 0) return menu_set_shader(ctx, item, value);
    if (strcmp(item->key, RECOMP_MENU_KEY_AUDIO_VOLUME) == 0) return menu_set_volume(ctx, item, value);
    if (strcmp(item->key, RECOMP_MENU_KEY_HD_TEXTURES) == 0) { dev::texture_packs.store(value != 0); app::Save(); return 1; }
    if (strcmp(item->key, RECOMP_MENU_KEY_PTBR) == 0) { dev::ptbr_enabled.store(value != 0); app::Save(); return 1; }
    if (strcmp(item->key, RECOMP_MENU_KEY_GODMODE) == 0) return menu_set_godmode(ctx, item, value);
    if (strcmp(item->key, RECOMP_MENU_KEY_INFINITE_MP) == 0) return menu_set_infinite_mp(ctx, item, value);
    if (strcmp(item->key, RECOMP_MENU_KEY_FAIRY_NO_PUSH) == 0) return menu_set_fairy(ctx, item, value);
    if (strcmp(item->key, RECOMP_MENU_KEY_QUICKSAVE_SLOT) == 0) { dev::quicksave_slot.store(value); app::Save(); return 1; }
    return 0;
}

static int menu_run_action(void *ctx, const RecompMenuItem *item) {
    if (!item->key) return 0;
    if (strcmp(item->key, RECOMP_MENU_KEY_RESUME) == 0) return menu_action_resume(ctx, item);
    if (strcmp(item->key, RECOMP_MENU_KEY_RESET) == 0) return menu_action_reset(ctx, item);
    if (strcmp(item->key, RECOMP_MENU_KEY_RETURN_LAUNCHER) == 0) return menu_action_return_launcher(ctx, item);
    if (strcmp(item->key, RECOMP_MENU_KEY_QUIT) == 0) return menu_action_quit(ctx, item);
    return 0;
}

static int menu_is_enabled(void *ctx, const RecompMenuItem *item) {
    return 1;
}

static void menu_save(void *ctx) {
    app::Save();
}

static void menu_visibility_changed(void *ctx, int open) {
    game_menu_open = open != 0;
}

static int menu_get_text(void *ctx, const RecompMenuItem *item, char *buf, size_t buf_size) {
    buf[0] = '\0';
    return 0;
}

static int menu_set_text(void *ctx, const RecompMenuItem *item, const char *value) {
    return 0;
}

} // namespace

void GameMenuPage() {
    static RecompMenu *menu = nullptr;
    if (!menu) {
        RecompMenuConfig cfg{};
        cfg.title = "Castlevania: Curse of Darkness";
        cfg.items = game_menu_items;
        cfg.item_count = sizeof(game_menu_items) / sizeof(game_menu_items[0]);
        cfg.callbacks.context = nullptr;
        cfg.callbacks.get_value = menu_get_value;
        cfg.callbacks.set_value = menu_set_value;
        cfg.callbacks.run_action = menu_run_action;
        cfg.callbacks.is_enabled = menu_is_enabled;
        cfg.callbacks.save = menu_save;
        cfg.callbacks.visibility_changed = menu_visibility_changed;
        cfg.callbacks.get_text = menu_get_text;
        cfg.callbacks.set_text = menu_set_text;
        cfg.accept_label = "A / Enter";
        cfg.back_label = "B / Esc";
        menu = recomp_menu_create(&cfg);
    }
    if (!menu) return;

    if (auto hwnd = static_cast<HWND>(app::Window()); hwnd && GetForegroundWindow() == hwnd) {
        static bool f1_pressed = false;
        if (GetAsyncKeyState(VK_F1) & 0x8000) {
            if (!f1_pressed) {
                recomp_menu_toggle(menu);
                f1_pressed = true;
            }
        } else f1_pressed = false;
    }

    recomp_menu_render_imgui(menu);
}

} // namespace dev
