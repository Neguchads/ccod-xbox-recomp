#include "recomp_menu.h"
#include <imgui.h>
#include <cstring>

extern "C" {

struct RecompMenu {
    RecompMenuConfig cfg;
    bool is_open = false;
};

RecompMenu *recomp_menu_create(const RecompMenuConfig *cfg) {
    auto *menu = new RecompMenu();
    if (cfg) menu->cfg = *cfg;
    return menu;
}

void recomp_menu_destroy(RecompMenu *ui) {
    delete ui;
}

int recomp_menu_is_open(const RecompMenu *ui) {
    return ui ? ui->is_open : 0;
}

void recomp_menu_open(RecompMenu *ui) {
    if (ui) ui->is_open = true;
}

void recomp_menu_close(RecompMenu *ui) {
    if (ui) ui->is_open = false;
}

int recomp_menu_handle_input(RecompMenu *ui,
                             RecompMenuInput input,
                             int pressed, int repeat) {
    (void)ui; (void)input; (void)pressed; (void)repeat;
    return 0;
}

int recomp_menu_current_value(RecompMenu *ui,
                              const RecompMenuItem *item, int *value_out) {
    (void)ui; (void)item; (void)value_out;
    return 0;
}

void recomp_menu_set_status(RecompMenu *ui, const char *text) {
    (void)ui; (void)text;
}

void recomp_menu_set_toast(RecompMenu *ui, const char *title, const char *body) {
    (void)ui; (void)title; (void)body;
}

int recomp_menu_toast_visible(const RecompMenu *ui) {
    (void)ui;
    return 0;
}

int recomp_menu_confirm(RecompMenu *ui,
                        const RecompMenuItem *item,
                        const char *prompt) {
    (void)ui; (void)item; (void)prompt;
    return 1;
}

size_t recomp_menu_row_count(const RecompMenu *ui) {
    return ui ? ui->cfg.item_count : 0;
}

size_t recomp_menu_selected_row(const RecompMenu *ui) {
    (void)ui;
    return 0;
}

int recomp_menu_view_row(RecompMenu *ui, size_t row,
                         RecompMenuRowView *out) {
    (void)ui; (void)row; (void)out;
    return 0;
}

int recomp_menu_render_imgui(RecompMenu *ui) {
    if (!ui || !ui->is_open) return 0;

    ImGui::Begin(ui->cfg.title, &ui->is_open, ImGuiWindowFlags_AlwaysAutoResize);

    for (size_t i = 0; i < ui->cfg.item_count; ++i) {
        const auto &item = ui->cfg.items[i];
        if (!item.key) {
            ImGui::Separator();
            ImGui::Text("%s", item.section ? item.section : "");
            continue;
        }

        const char *label = item.label ? item.label : "";
        bool selected = false;

        switch (item.type) {
        case RECOMP_MENU_BOOL: {
            int val = 0;
            if (ui->cfg.callbacks.get_value(ui->cfg.callbacks.context, &item, &val))
                selected = val != 0;
            if (ImGui::Checkbox(label, &selected)) {
                ui->cfg.callbacks.set_value(ui->cfg.callbacks.context, &item, selected ? 1 : 0);
            }
            break;
        }
        case RECOMP_MENU_INT: {
            int val = 0;
            if (ui->cfg.callbacks.get_value(ui->cfg.callbacks.context, &item, &val)) {
                if (ImGui::SliderInt(label, &val, item.minimum, item.maximum))
                    ui->cfg.callbacks.set_value(ui->cfg.callbacks.context, &item, val);
            }
            break;
        }
        case RECOMP_MENU_CHOICE: {
            int val = 0;
            if (ui->cfg.callbacks.get_value(ui->cfg.callbacks.context, &item, &val)) {
                if (item.choices && item.choice_count > 0) {
                    if (ImGui::Combo(label, &val, item.choices, (int)item.choice_count))
                        ui->cfg.callbacks.set_value(ui->cfg.callbacks.context, &item, val);
                }
            }
            break;
        }
        case RECOMP_MENU_ACTION: {
            if (ImGui::Button(label))
                ui->cfg.callbacks.run_action(ui->cfg.callbacks.context, &item);
            break;
        }
        case RECOMP_MENU_TEXT: {
            char buf[256] = "";
            if (ui->cfg.callbacks.get_text(ui->cfg.callbacks.context, &item, buf, sizeof(buf))) {
                if (ImGui::InputText(label, buf, sizeof(buf)))
                    ui->cfg.callbacks.set_text(ui->cfg.callbacks.context, &item, buf);
            }
            break;
        }
        }
    }

    if (ui->cfg.back_label)
        ImGui::Text("%s", ui->cfg.back_label);

    ImGui::End();
    return ui->is_open ? 1 : 0;
}

void recomp_menu_toggle(RecompMenu *ui) {
    if (ui) ui->is_open = !ui->is_open;
}

} // extern "C"
