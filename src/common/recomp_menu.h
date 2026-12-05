#ifndef RECOMP_MENU_H
#define RECOMP_MENU_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * Recomp Menu -- in-game menu system inspired by recomp-ui.
 * Cross-platform model: host owns input mapping and persistence; menu owns
 * state, navigation, and presentation logic.
 */

/* ---- Item types ---------------------------------------------------------- */

typedef enum RecompMenuItemType {
    RECOMP_MENU_BOOL,      /* toggle on/off                      */
    RECOMP_MENU_INT,       /* integer slider / stepper           */
    RECOMP_MENU_CHOICE,    /* pick one from labelled choices     */
    RECOMP_MENU_ACTION,    /* fire-and-forget action             */
    RECOMP_MENU_TEXT,      /* free-form string (keyboard edit)   */
} RecompMenuItemType;

/* ---- Semantic inputs (host maps physical keys/buttons to these) ---------- */

typedef enum RecompMenuInput {
    RECOMP_MENU_INPUT_TOGGLE,   /* open/close menu                    */
    RECOMP_MENU_INPUT_BACK,     /* leave current page / cancel        */
    RECOMP_MENU_INPUT_UP,       /* move selection up                  */
    RECOMP_MENU_INPUT_DOWN,     /* move selection down                */
    RECOMP_MENU_INPUT_LEFT,     /* decrease / previous choice         */
    RECOMP_MENU_INPUT_RIGHT,    /* increase / next choice             */
    RECOMP_MENU_INPUT_ACCEPT,   /* select / confirm / activate        */
} RecompMenuInput;

/* ---- Stable keys (shared between host and menu) -------------------------- */

#define RECOMP_MENU_KEY_FULLSCREEN      "display.fullscreen"
#define RECOMP_MENU_KEY_WINDOW_SCALE    "display.window_scale"
#define RECOMP_MENU_KEY_VSYNC           "display.vsync"
#define RECOMP_MENU_KEY_AUDIO_VOLUME    "audio.volume"
#define RECOMP_MENU_KEY_SHADER          "video.post_shader"
#define RECOMP_MENU_KEY_HD_TEXTURES     "mods.texture_packs"
#define RECOMP_MENU_KEY_PTBR            "mods.ptbr_enabled"
#define RECOMP_MENU_KEY_GODMODE         "cheats.godmode"
#define RECOMP_MENU_KEY_INFINITE_MP     "cheats.infinite_mp"
#define RECOMP_MENU_KEY_FAIRY_NO_PUSH   "cheats.fairy_no_push_hector"
#define RECOMP_MENU_KEY_QUICKSAVE_SLOT  "quicksave.slot"
#define RECOMP_MENU_KEY_RESUME          "system.resume"
#define RECOMP_MENU_KEY_SAVE_STATE      "system.save_state"
#define RECOMP_MENU_KEY_LOAD_STATE      "system.load_state"
#define RECOMP_MENU_KEY_RESET           "system.reset"
#define RECOMP_MENU_KEY_RETURN_LAUNCHER "system.return_to_launcher"
#define RECOMP_MENU_KEY_QUIT            "system.quit"

/* ---- Item descriptor ----------------------------------------------------- */

typedef struct RecompMenuItem {
    const char *key;          /* stable key, used for persistence   */
    const char *section;      /* "Video", "Audio", "Cheats", ...    */
    const char *label;        /* user-visible name                  */
    const char *description;  /* short tooltip / help text          */
    RecompMenuItemType type;
    int minimum;              /* for INT                            */
    int maximum;              /* for INT                            */
    int step;                 /* for INT                            */
    const char * const *choices;   /* for CHOICE                         */
    size_t choice_count;                       /* number of choices                  */
    const int *choice_values;                 /* optional sparse values             */
} RecompMenuItem;

/* ---- Callbacks (host provides) ------------------------------------------- */

typedef struct RecompMenuCallbacks {
    void *context;

    int (*get_value)(void *ctx, const RecompMenuItem *item, int *value_out);
    int (*set_value)(void *ctx, const RecompMenuItem *item, int value);
    int (*run_action)(void *ctx, const RecompMenuItem *item);
    int (*is_enabled)(void *ctx, const RecompMenuItem *item);
    void (*save)(void *ctx);               /* persist changed values             */
    void (*visibility_changed)(void *ctx, int open);

    /* TEXT items only */
    int (*get_text)(void *ctx, const RecompMenuItem *item,
                    char *buf, size_t buf_size);
    int (*set_text)(void *ctx, const RecompMenuItem *item,
                    const char *value);
} RecompMenuCallbacks;

typedef struct RecompMenuConfig {
    const char *title;            /* window title                       */
    const RecompMenuItem *items;  /* array of item descriptors          */
    size_t item_count;
    RecompMenuCallbacks callbacks;
    const char *accept_label;     /* e.g. "A / Enter"                   */
    const char *back_label;       /* e.g. "B / Esc"                     */
} RecompMenuConfig;

/* ---- Opaque handle ------------------------------------------------------- */

typedef struct RecompMenu RecompMenu;

/* ---- Lifecycle ----------------------------------------------------------- */

RecompMenu *recomp_menu_create(const RecompMenuConfig *cfg);
void recomp_menu_destroy(RecompMenu *ui);

int recomp_menu_is_open(const RecompMenu *ui);
void recomp_menu_open(RecompMenu *ui);
void recomp_menu_close(RecompMenu *ui);

/* Returns non-zero if the input was consumed by the menu. */
int recomp_menu_handle_input(RecompMenu *ui,
                             RecompMenuInput input,
                             int pressed, int repeat);

/* Value access ------------------------------------------------------------- */

int recomp_menu_current_value(RecompMenu *ui,
                              const RecompMenuItem *item, int *value_out);

/* Status / feedback -------------------------------------------------------- */

/* Show a temporary status message (e.g. "Saved"). About 3 seconds. */
void recomp_menu_set_status(RecompMenu *ui, const char *text);

/* Toast: small notice over the game, with or without menu open. */
void recomp_menu_set_toast(RecompMenu *ui, const char *title, const char *body);
int recomp_menu_toast_visible(const RecompMenu *ui);

/* Confirmation for destructive actions (quit, reset, etc.).
 * Call from run_action; return 0 while it returns 0.
 * First press shows prompt and returns 0; same row again while up returns 1. */
int recomp_menu_confirm(RecompMenu *ui,
                        const RecompMenuItem *item,
                        const char *prompt);

/* ---- Read-only view (host-drawn presentations) --------------------------- */

typedef struct RecompMenuRowView {
    const RecompMenuItem *item;   /* NULL for section / folder row      */
    char label[96];               /* item label or section/folder name  */
    char value[96];               /* formatted value ("On", choice...)  */
    int enabled;
} RecompMenuRowView;

size_t recomp_menu_row_count(const RecompMenu *ui);
size_t recomp_menu_selected_row(const RecompMenu *ui);
int recomp_menu_view_row(RecompMenu *ui, size_t row,
                         RecompMenuRowView *out);

/* ---- ImGui presentation -------------------------------------------------- */

/* Draw the menu using Dear ImGui into the caller's current frame.
 * Call this each frame while the menu is open. Returns non-zero while open. */
int recomp_menu_render_imgui(RecompMenu *ui);

/* Toggle open/closed state. */
void recomp_menu_toggle(RecompMenu *ui);

#ifdef __cplusplus
}
#endif

#endif /* RECOMP_MENU_H */
