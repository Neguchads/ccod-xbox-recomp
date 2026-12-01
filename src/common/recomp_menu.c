#include "recomp_menu.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * Recomp Menu -- in-game menu model (inspired by recomp-ui).
 *
 * The model owns state, navigation and persistence logic. The host owns
 * input mapping, persistence format, and applying settings to the live
 * game. See recomp_menu.h for the public contract.
 */

/* ---- small helpers ------------------------------------------------------- */

static int same_text(const char *a, const char *b) {
    if (!a) a = "";
    if (!b) b = "";
    return strcmp(a, b) == 0;
}

static const char *first_component_len_ptr(const char *path, size_t *len_out) {
    const char *slash = strchr(path, '/');
    if (slash) { *len_out = (size_t)(slash - path); return path; }
    *len_out = strlen(path);
    return path;
}

/* Path of an item: "Section" or "Section/Page". Returns NULL for malformed. */
static const char *item_path(const RecompMenuItem *item) {
    const char *path = item->section && *item->section ? item->section : "Settings";
    if (*path == '/') return NULL;
    for (const char *p = path; *p; ++p)
        if (*p == '/' && (p[1] == '/' || p[1] == '\0')) return NULL;
    return path;
}

/* ---- structure ----------------------------------------------------------- */

struct RecompMenu {
    RecompMenuConfig config;
    const char **sections;       /* first path components, owned copies  */
    size_t section_count;
    size_t section_index;        /* currently open section               */
    size_t row_index;            /* currently selected row               */
    int open;
    int in_section;              /* unused for now, kept for symmetry    */
    char page[192];              /* path below section; "" = section root*/
    size_t page_depth;
    size_t row_stack[8];         /* row to restore on Back               */
    unsigned status_frames;
    float status_frame_fraction;
    char status[48];
    char toast_title[96];
    char toast_body[320];
    int editing_text;
    char edit_buffer[128];
    float dim;                   /* backdrop dim 0..1                    */
    float opacity;               /* panel opacity 0..1                   */
    const RecompMenuItem *confirm_item;
    const char **owned_confirm_prompts;
};

/* ---- section management -------------------------------------------------- */

static int section_index_of(RecompMenu *ui, const char *name) {
    for (size_t i = 0; i < ui->section_count; ++i)
        if (strcmp(ui->sections[i], name) == 0) return (int)i;
    return -1;
}

RecompMenu *recomp_menu_create(const RecompMenuConfig *cfg) {
    if (!cfg || !cfg->items || cfg->item_count == 0) return NULL;
    RecompMenu *ui = (RecompMenu *)calloc(1, sizeof(*ui));
    if (!ui) return NULL;
    ui->config = *cfg;
    ui->dim = 150.0f / 255.0f;
    ui->opacity = 1.0f;

    ui->sections = (const char **)calloc(cfg->item_count, sizeof(*ui->sections));
    if (!ui->sections) { free(ui); return NULL; }

    for (size_t i = 0; i < cfg->item_count; ++i) {
        const char *path = item_path(&cfg->items[i]);
        if (!path) continue;
        size_t len = 0;
        first_component_len_ptr(path, &len);
        int known = 0;
        for (size_t j = 0; j < ui->section_count && !known; ++j)
            if (strlen(ui->sections[j]) == len &&
                strncmp(ui->sections[j], path, len) == 0)
                known = 1;
        if (known) continue;
        char *name = (char *)malloc(len + 1);
        if (!name) continue;
        memcpy(name, path, len);
        name[len] = '\0';
        ui->sections[ui->section_count++] = name;
    }
    return ui;
}

void recomp_menu_destroy(RecompMenu *ui) {
    if (!ui) return;
    if (ui->open && ui->config.callbacks.visibility_changed)
        ui->config.callbacks.visibility_changed(ui->config.callbacks.context, 0);
    for (size_t i = 0; i < ui->section_count; ++i) free((void *)ui->sections[i]);
    free(ui->sections);
    free(ui->owned_confirm_prompts);
    free(ui);
}

/* ---- basic queries ------------------------------------------------------- */

int recomp_menu_is_open(const RecompMenu *ui) {
    return ui && ui->open;
}

void recomp_menu_open(RecompMenu *ui) {
    if (!ui) return;
    ui->row_index = 0;
    ui->page[0] = '\0';
    ui->page_depth = 0;
    ui->editing_text = 0;
    if (ui->confirm_item) {
        ui->status[0] = '\0';
        ui->status_frames = 0;
        ui->confirm_item = NULL;
    }
    ui->open = 1;
    if (ui->config.callbacks.visibility_changed)
        ui->config.callbacks.visibility_changed(ui->config.callbacks.context, 1);
}

void recomp_menu_close(RecompMenu *ui) {
    if (!ui) return;
    ui->editing_text = 0;
    if (ui->confirm_item) {
        ui->status[0] = '\0';
        ui->status_frames = 0;
        ui->confirm_item = NULL;
    }
    ui->open = 0;
    if (ui->config.callbacks.visibility_changed)
        ui->config.callbacks.visibility_changed(ui->config.callbacks.context, 0);
}

/* ---- page navigation ----------------------------------------------------- */

static size_t wrap_index(size_t current, int delta, size_t count) {
    if (count == 0) return 0;
    if (delta < 0) return current == 0 ? count - 1 : current - 1;
    return current + 1 >= count ? 0 : current + 1;
}

/* Walk the open page's rows. Returns total count, or stops at `want`
   and fills item_out / folder_out. */
static size_t page_walk(const RecompMenu *ui, size_t want,
                        const RecompMenuItem **item_out,
                        const char **folder_out, size_t *folder_len_out) {
    char page[256];
    size_t row = 0;
    if (!ui || ui->section_index >= ui->section_count) return 0;

    if (!ui->page[0]) snprintf(page, sizeof(page), "%s", ui->sections[ui->section_index]);
    else snprintf(page, sizeof(page), "%s/%s", ui->sections[ui->section_index], ui->page);

    for (size_t i = 0; i < ui->config.item_count; ++i) {
        const char *rest = NULL;
        const int rel = path_relation(item_path(&ui->config.items[i]), page, &rest);
        if (rel == 0) continue;

        size_t folder_len = 0;
        if (rel == 2) {
            folder_len = first_component_len(rest);
            int seen = 0;
            for (size_t j = 0; j < i && !seen; ++j) {
                const char *prev = NULL;
                size_t prev_len = 0;
                const char *prev_path = item_path(&ui->config.items[j]);
                if (!prev_path) continue;
                const char *prev_rest = NULL;
                if (path_relation(prev_path, page, &prev_rest) == 2) {
                    first_component_len_ptr(prev_rest, &prev_len);
                    if (prev_len == folder_len &&
                        strncmp(prev, rest, folder_len) == 0)
                        seen = 1;
                }
            }
            if (seen) continue;
        }
        if (row == want) {
            if (item_out) *item_out = rel == 1 ? &ui->config.items[i] : NULL;
            if (folder_out) *folder_out = rel == 2 ? rest : NULL;
            if (folder_len_out) *folder_len_out = folder_len;
            return row;
        }
        ++row;
    }
    return row;
}

static int path_relation(const char *path, const char *page, const char **rest) {
    if (!path) return 0;
    const size_t n = strlen(page);
    if (strncmp(path, page, n) != 0) return 0;
    if (path[n] == '\0') return 1;
    if (path[n] == '/' && path[n + 1]) { *rest = path + n + 1; return 2; }
    return 0;
}

size_t recomp_menu_row_count(const RecompMenu *ui) {
    return page_walk(ui, (size_t)-1, NULL, NULL, NULL);
}

const RecompMenuItem *recomp_menu_view_row(RecompMenu *ui, size_t row,
                                           char *folder_out, size_t folder_size) {
    const RecompMenuItem *item = NULL;
    const char *folder = NULL;
    size_t folder_len = 0;
    if (folder_out && folder_size) folder_out[0] = '\0';
    if (row >= recomp_menu_row_count(ui)) return NULL;
    page_walk(ui, row, &item, &folder, &folder_len);
    if (folder && folder_out && folder_size) {
        if (folder_len >= folder_size) folder_len = folder_size - 1;
        memcpy(folder_out, folder, folder_len);
        folder_out[folder_len] = '\0';
    }
    return item;
}

static int row_selectable(const RecompMenu *ui, size_t row) {
    if (!(ui->config.navigation_flags & /* RECOMP_MENU_UI_NAVIGATION_SKIP_DISABLED */ 0))
        return 1;
    const RecompMenuItem *item = recomp_menu_view_row(ui, row, NULL, 0);
    return !item || item->type != RECOMP_MENU_ACTION ||
           (ui->config.callbacks.is_enabled &&
            ui->config.callbacks.is_enabled(ui->config.callbacks.context, item));
}

static void select_first_row(RecompMenu *ui) {
    const size_t count = recomp_menu_row_count(ui);
    ui->row_index = 0;
    for (size_t row = 0; row < count; ++row)
        if (row_selectable(ui, row)) { ui->row_index = row; return; }
}

int recomp_menu_enter_folder(RecompMenu *ui, size_t row) {
    if (!ui || ui->page_depth >= 8) return 0;
    const char *name = NULL;
    size_t name_len = 0;
    page_walk(ui, row, NULL, &name, &name_len);
    if (!name || !name_len) return 0;
    const size_t used = strlen(ui->page);
    const size_t need = name_len + (used ? 1 : 0);
    if (used + need >= sizeof(ui->page)) return 0;
    ui->row_stack[ui->page_depth++] = row;
    size_t at = used;
    if (used) ui->page[at++] = '/';
    memcpy(ui->page + at, name, name_len);
    ui->page[at + name_len] = '\0';
    select_first_row(ui);
    return 1;
}

int recomp_menu_leave_folder(RecompMenu *ui) {
    if (!ui || !ui->page[0]) return 0;
    char *slash = strrchr(ui->page, '/');
    if (slash) *slash = '\0';
    else ui->page[0] = '\0';
    ui->row_index = ui->page_depth ? ui->row_stack[--ui->page_depth] : 0;
    return 1;
}

void recomp_menu_page_title(const RecompMenu *ui, char *out, size_t out_size) {
    if (!out || !out_size) return;
    out[0] = '\0';
    if (!ui || ui->section_index >= ui->section_count) return;
    char path[256];
    if (!ui->page[0]) snprintf(path, sizeof(path), "%s", ui->sections[ui->section_index]);
    else snprintf(path, sizeof(path), "%s/%s", ui->sections[ui->section_index], ui->page);
    size_t o = 0;
    for (const char *p = path; *p && o + 4 < out_size; ++p) {
        if (*p == '/') { memcpy(out + o, " > ", 3); o += 3; }
        else out[o++] = *p;
    }
    out[o] = '\0';
}

/* ---- value access -------------------------------------------------------- */

int recomp_menu_current_value(RecompMenu *ui,
                              const RecompMenuItem *item, int *value) {
    if (!ui->config.callbacks.get_value || !value) return 0;
    return ui->config.callbacks.get_value(ui->config.callbacks.context,
                                          item, value) != 0;
}

/* ---- adjustment ---------------------------------------------------------- */

static const char *owned_confirm_prompt(const RecompMenu *ui,
                                        const RecompMenuItem *item) {
    if (!ui->owned_confirm_prompts) return NULL;
    return ui->owned_confirm_prompts[item - ui->config.items];
}

static void accepted_change(RecompMenu *ui, const char *status) {
    snprintf(ui->status, sizeof(ui->status), "%s", status ? status : "Applied");
    ui->status_frames = ui->status[0] ? 90 : 0;
    ui->status_frame_fraction = 0.0f;
    if (ui->config.callbacks.save)
        ui->config.callbacks.save(ui->config.callbacks.context);
}

static void accepted_action(RecompMenu *ui) {
    snprintf(ui->status, sizeof(ui->status), "Done");
    ui->status_frames = 90;
    ui->status_frame_fraction = 0.0f;
}

void recomp_menu_adjust_current(RecompMenu *ui, int direction,
                                int activate, int repeat) {
    char folder[96];
    const RecompMenuItem *item = recomp_menu_view_row(
        ui, ui->row_index, folder, sizeof(folder));
    if (!item) {
        if (folder[0] && activate && !repeat)
            recomp_menu_enter_folder(ui, ui->row_index);
        return;
    }
    if (ui->config.callbacks.is_enabled &&
        !ui->config.callbacks.is_enabled(ui->config.callbacks.context, item))
        return;

    if (item->type == RECOMP_MENU_ACTION) {
        if (!activate || repeat || !ui->config.callbacks.run_action) return;
        const char *prompt = owned_confirm_prompt(ui, item);
        if (prompt && !recomp_menu_confirm(ui, item, prompt)) return;
        if (ui->config.callbacks.run_action(ui->config.callbacks.context, item))
            accepted_action(ui);
        return;
    }
    if (item->type == RECOMP_MENU_TEXT) {
        if (!activate || repeat) return;
        recomp_menu_current_text(ui, item, ui->edit_buffer,
                                 sizeof(ui->edit_buffer));
        ui->editing_text = 1;
        return;
    }
    if (!ui->config.callbacks.set_value) return;
    int value = 0;
    if (!recomp_menu_current_value(ui, item, &value)) return;
    int next = value;
    if (item->type == RECOMP_MENU_BOOL) {
        if (repeat) return;
        next = !value;
    } else if (item->type == RECOMP_MENU_CHOICE) {
        int count = item->choice_count ? (int)item->choice_count
                                       : item->maximum - item->minimum + 1;
        if (count <= 0) return;
        int base = value - item->minimum;
        if (item->choice_values) {
            base = 0;
            for (int i = 0; i < count; ++i)
                if (item->choice_values[i] == value) { base = i; break; }
        }
        int delta = direction < 0 ? -1 : 1;
        base = (base + delta + count) % count;
        next = item->choice_values ? item->choice_values[base]
                                   : item->minimum + base;
    } else {
        int step = item->step > 0 ? item->step : 1;
        next = value + (direction < 0 ? -step : step);
        if (next < item->minimum) next = item->minimum;
        if (next > item->maximum) next = item->maximum;
    }
    if (next != value &&
        ui->config.callbacks.set_value(ui->config.callbacks.context, item, next))
        accepted_change(ui, "Saved");
}

void recomp_menu_current_text(RecompMenu *ui,
                              const RecompMenuItem *item, char *buf,
                              size_t buf_size) {
    if (!buf || buf_size == 0) return;
    buf[0] = '\0';
    if (!ui || !item || !ui->config.callbacks.get_text) return;
    if (!ui->config.callbacks.get_text(ui->config.callbacks.context, item,
                                       buf, buf_size))
        buf[0] = '\0';
    buf[buf_size - 1] = '\0';
}

int recomp_menu_commit_text(RecompMenu *ui,
                            const RecompMenuItem *item,
                            const char *value) {
    if (!ui || !item || !ui->config.callbacks.set_text) return 0;
    return ui->config.callbacks.set_text(ui->config.callbacks.context,
                                         item, value) != 0;
}

/* ---- status / toast ------------------------------------------------------ */

static void show_status(RecompMenu *ui, const char *text, unsigned frames) {
    snprintf(ui->status, sizeof(ui->status), "%s", text);
    ui->status_frames = ui->status[0] ? frames : 0;
    ui->status_frame_fraction = 0.0f;
    ui->confirm_item = NULL;
}

void recomp_menu_set_status(RecompMenu *ui, const char *text) {
    if (!ui) return;
    show_status(ui, text, 90);
}

void recomp_menu_set_toast(RecompMenu *ui, const char *title, const char *body) {
    if (!ui) return;
    if (title) { strncpy(ui->toast_title, title, sizeof(ui->toast_title) - 1);
                 ui->toast_title[sizeof(ui->toast_title) - 1] = '\0'; }
    else ui->toast_title[0] = '\0';
    if (body) { strncpy(ui->toast_body, body, sizeof(ui->toast_body) - 1);
                ui->toast_body[sizeof(ui->toast_body) - 1] = '\0'; }
    else ui->toast_body[0] = '\0';
}

int recomp_menu_toast_visible(const RecompMenu *ui) {
    if (!ui) return 0;
    return ui->toast_title[0] != '\0' || ui->toast_body[0] != '\0';
}

/* ---- confirm ------------------------------------------------------------- */

int recomp_menu_confirm(RecompMenu *ui,
                        const RecompMenuItem *item,
                        const char *prompt) {
    if (!ui) return 0;
    const char *p = prompt ? prompt : "Press again to confirm";
    if (!ui->confirm_item || ui->confirm_item != item ||
        strcmp(ui->status, p) != 0) {
        ui->confirm_item = item;
        show_status(ui, p, 90);
        return 0;
    }
    ui->confirm_item = NULL;
    ui->status[0] = '\0';
    ui->status_frames = 0;
    return 1;
}

/* ---- advance (call each frame) ------------------------------------------ */

void recomp_menu_advance(RecompMenu *ui, float frames) {
    if (!ui) return;
    if (!ui->status_frames || !(frames > 0.0f)) return;
    const float elapsed = ui->status_frame_fraction + frames;
    if (elapsed >= (float)ui->status_frames) {
        ui->status_frames = 0;
        ui->status_frame_fraction = 0.0f;
        ui->status[0] = '\0';
    } else {
        const unsigned whole = (unsigned)elapsed;
        ui->status_frames -= whole;
        ui->status_frame_fraction = elapsed - (float)whole;
    }
}

/* ---- ImGui presentation -------------------------------------------------- */

#include <imgui.h>

static void render_row_text(RecompMenu *ui, const RecompMenuItem *it) {
    int value = 0;
    if (!recomp_menu_current_value(ui, it, &value)) {
        ImGui::TextDisabled("%s", it->label);
        return;
    }
    ImGui::PushID((int)(it - ui->config.items));
    if (it->type == RECOMP_MENU_BOOL) {
        bool b = value != 0;
        if (ImGui::Checkbox(it->label, &b)) {
            menu_set_value(ui->config.callbacks.context, it, b ? 1 : 0);
            if (ui->config.callbacks.save)
                ui->config.callbacks.save(ui->config.callbacks.context);
        }
    } else if (it->type == RECOMP_MENU_INT) {
        if (ImGui::SliderInt(it->label, &value, it->minimum, it->maximum)) {
            menu_set_value(ui->config.callbacks.context, it, value);
            if (ui->config.callbacks.save)
                ui->config.callbacks.save(ui->config.callbacks.context);
        }
    } else if (it->type == RECOMP_MENU_CHOICE) {
        int idx = value - item->minimum;
        if (idx < 0) idx = 0;
        if (idx >= (int)item->choice_count) idx = item->choice_count - 1;
        if (ImGui::Combo(it->label, &idx, item->choices, item->choice_count)) {
            int newval = item->choice_values ? item->choice_values[idx]
                                             : item->minimum + idx;
            menu_set_value(ui->config.callbacks.context, it, newval);
            if (ui->config.callbacks.save)
                ui->config.callbacks.save(ui->config.callbacks.context);
        }
    } else if (it->type == RECOMP_MENU_ACTION) {
        if (ImGui::Button(it->label)) {
            menu_run_action(ui->config.callbacks.context, it);
            if (ui->config.callbacks.save)
                ui->config.callbacks.save(ui->config.callbacks.context);
        }
    } else if (it->type == RECOMP_MENU_TEXT) {
        ImGui::TextDisabled("%s: %s", it->label, "<text edit>");
    }
    ImGui::PopID();
}

int recomp_menu_render_imgui(RecompMenu *ui) {
    if (!ui || !ui->open) return 0;

    ImGui::SetNextWindowSize(ImVec2(700, 500), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(100, 100), ImGuiCond_FirstUseEver);
    bool open = ui->open;
    if (!ImGui::Begin(ui->config.title ? ui->config.title : "Menu",
                      &open, ImGuiWindowFlags_NoCollapse)) {
        ImGui::End();
        ui->open = false;
        return 0;
    }
    ui->open = open;

    ImGui::Text("%s", ui->config.title ? ui->config.title : "Menu");
    ImGui::Separator();

    size_t total = ui->config.item_count;
    for (size_t i = 0; i < total; ++i) {
        const RecompMenuItem *it = &ui->config.items[i];
        int value = 0;
        if (!recomp_menu_current_value(ui, it, &value)) {
            ImGui::TextDisabled("%s", it->label);
            continue;
        }
        ImGui::PushID((int)i);
        if (it->type == RECOMP_MENU_BOOL) {
            bool b = value != 0;
            if (ImGui::Checkbox(it->label, &b)) {
                menu_set_value(ui->config.callbacks.context, it, b ? 1 : 0);
                if (ui->config.callbacks.save)
                    ui->config.callbacks.save(ui->config.callbacks.context);
            }
        } else if (it->type == RECOMP_MENU_INT) {
            if (ImGui::SliderInt(it->label, &value, it->minimum, it->maximum)) {
                menu_set_value(ui->config.callbacks.context, it, value);
                if (ui->config.callbacks.save)
                    ui->config.callbacks.save(ui->config.callbacks.context);
            }
        } else if (it->type == RECOMP_MENU_CHOICE) {
            int idx = value - item->minimum;
            if (idx < 0) idx = 0;
            if (idx >= (int)item->choice_count) idx = item->choice_count - 1;
            if (ImGui::Combo(it->label, &idx, item->choices, item->choice_count)) {
                int newval = item->choice_values ? item->choice_values[idx]
                                                 : item->minimum + idx;
                menu_set_value(ui->config.callbacks.context, it, newval);
                if (ui->config.callbacks.save)
                    ui->config.callbacks.save(ui->config.callbacks.context);
            }
        } else if (it->type == RECOMP_MENU_ACTION) {
            if (ImGui::Button(it->label)) {
                menu_run_action(ui->config.callbacks.context, it);
                if (ui->config.callbacks.save)
                    ui->config.callbacks.save(ui->config.callbacks.context);
            }
        } else if (it->type == RECOMP_MENU_TEXT) {
            ImGui::TextDisabled("%s: <text edit>", it->label);
        }
        ImGui::PopID();
    }

    ImGui::TextDisabled("Press F1 to close");
    ImGui::End();

    if (!ui->open) {
        if (ui->config.callbacks.visibility_changed)
            ui->config.callbacks.visibility_changed(ui->config.callbacks.context, 0);
    }
    return ui->open;
}

void recomp_menu_toggle(RecompMenu *ui) {
    if (!ui) return;
    if (ui->open) recomp_menu_close(ui);
    else recomp_menu_open(ui);
}

