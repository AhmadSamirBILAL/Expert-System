#include "gui.h"
#include "font.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Color palette definitions - Cyber-Industrial Graphite, Amber, and Violet
const SDL_Color COLOR_BG = {24, 24, 27, 255};             // Zinc 900 (Dark Graphite)
const SDL_Color COLOR_PANEL_BG = {9, 9, 11, 255};         // Zinc 950 (Matte Black)
const SDL_Color COLOR_BORDER = {63, 63, 70, 255};          // Zinc 700 (Medium Zinc Gray)
const SDL_Color COLOR_TEXT = {244, 244, 245, 255};          // Zinc 100 (Crisp Silver White)
const SDL_Color COLOR_TEXT_MUTED = {113, 113, 122, 255};    // Zinc 500 (Muted Zinc Gray)
const SDL_Color COLOR_HIGHLIGHT = {249, 115, 22, 255};      // Amber / Neon Orange 500
const SDL_Color COLOR_NODE_BASE = {59, 130, 246, 255};      // Electric Blue 500
const SDL_Color COLOR_NODE_DEDUCED = {139, 92, 246, 255};   // Vibrant Violet 500
const SDL_Color COLOR_ARROW = {82, 82, 91, 255};            // Zinc 600
const SDL_Color COLOR_ARROW_ACTIVE = {16, 185, 129, 255};   // Electric Green 500

// Dependency Graph Visual Node representation
typedef struct {
    char name[64];
    int level;
    int x, y;
    int is_deduced;
    int is_hovered;
    int highlight;
} VisualNode;

static VisualNode nodes[128];
static size_t node_count = 0;

static void draw_cyber_panel(SDL_Renderer *renderer, SDL_Rect rect, SDL_Color bg_color, SDL_Color border_color, SDL_Color corner_color) {
    // Fill background
    SDL_SetRenderDrawColor(renderer, bg_color.r, bg_color.g, bg_color.b, bg_color.a);
    SDL_RenderFillRect(renderer, &rect);

    // Draw border outline
    SDL_SetRenderDrawColor(renderer, border_color.r, border_color.g, border_color.b, border_color.a);
    SDL_RenderDrawRect(renderer, &rect);

    // Draw corner brackets
    SDL_SetRenderDrawColor(renderer, corner_color.r, corner_color.g, corner_color.b, corner_color.a);
    int x = rect.x;
    int y = rect.y;
    int w = rect.w;
    int h = rect.h;
    int len = 8; // length of brackets

    // Top-Left
    SDL_RenderDrawLine(renderer, x, y, x + len, y);
    SDL_RenderDrawLine(renderer, x, y, x, y + len);

    // Top-Right
    SDL_RenderDrawLine(renderer, x + w - 1, y, x + w - 1 - len, y);
    SDL_RenderDrawLine(renderer, x + w - 1, y, x + w - 1, y + len);

    // Bottom-Left
    SDL_RenderDrawLine(renderer, x, y + h - 1, x + len, y + h - 1);
    SDL_RenderDrawLine(renderer, x, y + h - 1, x, y + h - 1 - len);

    // Bottom-Right
    SDL_RenderDrawLine(renderer, x + w - 1, y + h - 1, x + w - 1 - len, y + h - 1);
    SDL_RenderDrawLine(renderer, x + w - 1, y + h - 1, x + w - 1, y + h - 1 - len);
}

void draw_char(SDL_Renderer *renderer, char c, int x, int y, int scale, SDL_Color color) {
    if (c < 32 || c > 127) {
        c = '?';
    }

    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

    for (int col = 0; col < 5; col++) {
        unsigned char b = font_5x7[(unsigned char)c][col];
        for (int row = 0; row < 7; row++) {
            if ((b >> row) & 1) {
                // High-tech italicized slant: shifts top rows to the right
                int slant_offset = (6 - row) * scale / 3;

                // Dot-matrix rendering: leaves a 1-pixel gap for clean HUD text texture
                int draw_w = (scale > 1) ? (scale - 1) : 1;
                int draw_h = (scale > 1) ? (scale - 1) : 1;

                SDL_Rect pixel_rect = {
                    x + col * scale + slant_offset,
                    y + row * scale,
                    draw_w,
                    draw_h
                };
                SDL_RenderFillRect(renderer, &pixel_rect);
            }
        }
    }
}

void draw_string(SDL_Renderer *renderer, const char *str, int x, int y, int scale, SDL_Color color) {
    int cur_x = x;
    int cur_y = y;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n') {
            cur_x = x;
            cur_y += 8 * scale;
        } else {
            draw_char(renderer, str[i], cur_x, cur_y, scale, color);
            cur_x += 6 * scale;
        }
    }
}

void draw_string_centered(SDL_Renderer *renderer, const char *str, int cx, int cy, int scale, SDL_Color color) {
    int len = 0;
    while (str[len] != '\0' && str[len] != '\n') {
        len++;
    }
    int w = len * 6 * scale - scale;
    int slant_max = 2 * scale; // Width shift offset from italics slant
    int h = 7 * scale;
    draw_string(renderer, str, cx - (w + slant_max) / 2, cy - h / 2, scale, color);
}

void draw_button(SDL_Renderer *renderer, Button *btn, int mx, int my) {
    btn->is_hovered = (mx >= btn->x && mx < btn->x + btn->w && my >= btn->y && my < btn->y + btn->h);
    
    SDL_Color bg = btn->is_hovered ? btn->hover_color : btn->bg_color;
    SDL_Color text_col = btn->is_hovered ? (SDL_Color){9, 9, 11, 255} : btn->text_color;
    
    draw_cyber_panel(renderer, (SDL_Rect){btn->x, btn->y, btn->w, btn->h}, bg, COLOR_BORDER, btn->is_hovered ? COLOR_TEXT : COLOR_HIGHLIGHT);
    draw_string_centered(renderer, btn->label, btn->x + btn->w / 2, btn->y + btn->h / 2, 2, text_col);
}

int is_button_clicked(const Button *btn, int mx, int my) {
    return (mx >= btn->x && mx < btn->x + btn->w && my >= btn->y && my < btn->y + btn->h);
}

void draw_menu_screen(SDL_Renderer *renderer, Button *buttons, int btn_count, int mx, int my) {
    draw_string_centered(renderer, "EXPERT SYSTEM WORKBENCH", 480, 100, 4, COLOR_HIGHLIGHT);
    draw_string_centered(renderer, "UTBM LO21 Project Portfolio Showcase", 480, 150, 2, COLOR_TEXT_MUTED);

    for (int i = 0; i < btn_count; i++) {
        draw_button(renderer, &buttons[i], mx, my);
    }
}

void draw_how_to_use_screen(SDL_Renderer *renderer, Button *back_btn, int mx, int my) {
    draw_string_centered(renderer, "HOW TO USE", 480, 50, 4, COLOR_HIGHLIGHT);

    draw_string(renderer, 
        "1. Create custom expert rules and facts using the workbench.\n\n"
        "2. An expert rule is written as a list of preconditions (premises)\n"
        "   leading to a conclusion. e.g. IF A & B THEN C.\n\n"
        "3. Facts are propositions believed to be true. e.g. A, B.\n\n"
        "4. Press 'Run Inference' to trigger Forward Chaining:\n"
        "   - The engine checks rules whose premises are fully satisfied.\n"
        "   - Deduces new facts and appends them to the active fact base.\n"
        "   - Repeats recursively until no new facts can be deduced.\n\n"
        "5. The engine constructs a GrapheDependances (Dependency Graph)\n"
        "   to track how conclusions are reached from original base facts.\n\n"
        "6. Press 'Show Graph' to visually inspect the deduction paths.", 
        80, 120, 2, COLOR_TEXT);

    draw_button(renderer, back_btn, mx, my);
}

void draw_workbench_screen(SDL_Renderer *renderer, 
                           const BaseConnaissances *BC, size_t rule_scroll_offset, int selected_rule_idx,
                           const BaseFaits *BF, int selected_fact_idx,
                           const char *log_lines[7], size_t log_count,
                           Button *buttons, int btn_count,
                           int mx, int my) {
    // 1. Draw panels
    // Left Panel: Rules (BC)
    SDL_Rect bc_panel = {20, 80, 450, 360};
    draw_cyber_panel(renderer, bc_panel, COLOR_PANEL_BG, COLOR_BORDER, COLOR_HIGHLIGHT);
    draw_string(renderer, "KNOWLEDGE BASE (RULES)", 35, 95, 2, COLOR_HIGHLIGHT);

    // Right-top Panel: Facts (BF)
    SDL_Rect bf_panel = {490, 80, 450, 200};
    draw_cyber_panel(renderer, bf_panel, COLOR_PANEL_BG, COLOR_BORDER, COLOR_HIGHLIGHT);
    draw_string(renderer, "FACTS BASE (PROPOSITIONS)", 505, 95, 2, COLOR_HIGHLIGHT);

    // Right-bottom Panel: Logs / Inference results
    SDL_Rect log_panel = {490, 295, 450, 145};
    draw_cyber_panel(renderer, log_panel, COLOR_PANEL_BG, COLOR_BORDER, COLOR_HIGHLIGHT);
    draw_string(renderer, "INFERENCE EXECUTION LOGS", 505, 305, 2, COLOR_HIGHLIGHT);

    // 2. Render rules list (Scrollable)
    size_t visible_rules_count = 12;
    size_t idx = 0;
    int draw_y = 135;
    for (BCNode *n = BC->head; n != NULL; n = n->next, idx++) {
        if (idx < rule_scroll_offset) continue;
        if (idx >= rule_scroll_offset + visible_rules_count) break;

        // Render selection highlight background
        if ((int)idx == selected_rule_idx) {
            SDL_Rect select_rect = {25, draw_y - 2, 440, 18};
            SDL_SetRenderDrawColor(renderer, COLOR_BORDER.r, COLOR_BORDER.g, COLOR_BORDER.b, 100);
            SDL_RenderFillRect(renderer, &select_rect);
        }

        char rule_str[128];
        rule_str[0] = '\0';
        sprintf(rule_str, "[R%zu] IF ", idx);
        for (NoeudListe *p = n->regle.premisses.head; p; p = p->next) {
            strcat(rule_str, p->s);
            if (p->next) strcat(rule_str, " & ");
        }
        strcat(rule_str, " => ");
        strcat(rule_str, n->regle.conclusion ? n->regle.conclusion : "none");

        // Crop long rule text to fit screen
        if (strlen(rule_str) > 36) {
            rule_str[33] = '.';
            rule_str[34] = '.';
            rule_str[35] = '.';
            rule_str[36] = '\0';
        }

        draw_string(renderer, rule_str, 35, draw_y, 2, ((int)idx == selected_rule_idx) ? COLOR_HIGHLIGHT : COLOR_TEXT);
        draw_y += 24;
    }
    if (bc_est_vide(BC)) {
        draw_string(renderer, "(no rules defined yet)", 35, 150, 2, COLOR_TEXT_MUTED);
    }

    // 3. Render facts base list (wrap lines dynamically)
    int fx = 510, fy = 130;
    size_t fact_idx = 0;
    for (NoeudListe *p = BF->head; p; p = p->next, fact_idx++) {
        if ((int)fact_idx == selected_fact_idx) {
            SDL_Rect select_rect = {fx - 5, fy - 2, 100, 16};
            SDL_SetRenderDrawColor(renderer, COLOR_BORDER.r, COLOR_BORDER.g, COLOR_BORDER.b, 100);
            SDL_RenderFillRect(renderer, &select_rect);
        }

        char fact_str[32];
        sprintf(fact_str, "- %s", p->s);
        if (strlen(fact_str) > 13) {
            fact_str[10] = '.';
            fact_str[11] = '.';
            fact_str[12] = '.';
            fact_str[13] = '\0';
        }

        draw_string(renderer, fact_str, fx, fy, 2, ((int)fact_idx == selected_fact_idx) ? COLOR_HIGHLIGHT : COLOR_TEXT);
        fx += 105;
        if (fx > 910) {
            fx = 510;
            fy += 22;
            if (fy > 250) break; // Bounding limit
        }
    }
    if (liste_est_vide(BF)) {
        draw_string(renderer, "(no active facts in base)", 505, 130, 2, COLOR_TEXT_MUTED);
    }

    // 4. Render log lines
    int ly = 335;
    for (size_t i = 0; i < log_count; i++) {
        draw_string(renderer, log_lines[i], 505, ly, 1, COLOR_TEXT);
        ly += 14;
    }
    if (log_count == 0) {
        draw_string(renderer, "Waiting for inference execution...", 505, 335, 2, COLOR_TEXT_MUTED);
    }

    // 5. Render control buttons
    for (int i = 0; i < btn_count; i++) {
        draw_button(renderer, &buttons[i], mx, my);
    }
}

void draw_input_modal(SDL_Renderer *renderer, 
                      const char *title, 
                      const char *prompt1, const char *input1, int active1,
                      const char *prompt2, const char *input2, int active2,
                      Button *save_btn, Button *cancel_btn,
                      int mx, int my) {
    // Semi-translucent screen blocker
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 180);
    SDL_Rect block = {0, 0, 960, 640};
    SDL_RenderFillRect(renderer, &block);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);

    // Modal bounding box
    SDL_Rect box = {230, 150, 500, 340};
    draw_cyber_panel(renderer, box, COLOR_PANEL_BG, COLOR_BORDER, COLOR_HIGHLIGHT);

    // Title
    draw_string_centered(renderer, title, 480, 185, 3, COLOR_HIGHLIGHT);

    // Input block 1
    draw_string(renderer, prompt1, 260, 230, 2, COLOR_TEXT);
    SDL_Rect field1 = {260, 255, 440, 35};
    draw_cyber_panel(renderer, field1, COLOR_BG, active1 ? COLOR_HIGHLIGHT : COLOR_BORDER, active1 ? COLOR_HIGHLIGHT : COLOR_BORDER);
    
    char show_input1[64];
    strcpy(show_input1, input1);
    if (active1 && (SDL_GetTicks() / 500) % 2 == 0) {
        strcat(show_input1, "_"); // Flashing cursor
    }
    draw_string(renderer, show_input1, 275, 265, 2, COLOR_TEXT);

    // Input block 2 (if present)
    if (prompt2 != NULL) {
        draw_string(renderer, prompt2, 260, 310, 2, COLOR_TEXT);
        SDL_Rect field2 = {260, 335, 440, 35};
        draw_cyber_panel(renderer, field2, COLOR_BG, active2 ? COLOR_HIGHLIGHT : COLOR_BORDER, active2 ? COLOR_HIGHLIGHT : COLOR_BORDER);

        char show_input2[64];
        strcpy(show_input2, input2);
        if (active2 && (SDL_GetTicks() / 500) % 2 == 0) {
            strcat(show_input2, "_");
        }
        draw_string(renderer, show_input2, 275, 345, 2, COLOR_TEXT);
    }

    // Render action buttons
    draw_button(renderer, save_btn, mx, my);
    draw_button(renderer, cancel_btn, mx, my);
}

static void draw_filled_circle(SDL_Renderer *renderer, int cx, int cy, int r, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    for (int dy = -r; dy <= r; dy++) {
        for (int dx = -r; dx <= r; dx++) {
            if (dx*dx + dy*dy <= r*r) {
                SDL_RenderDrawPoint(renderer, cx + dx, cy + dy);
            }
        }
    }
}

// Recursive function to trace highlights back to original base facts
static void highlight_trace(const GrapheDependances *gd, const char *fait) {
    int idx = -1;
    for (size_t i = 0; i < node_count; i++) {
        if (strcmp(nodes[i].name, fait) == 0) {
            idx = (int)i;
            break;
        }
    }
    if (idx == -1) return;

    nodes[idx].highlight = 1;

    // Look for parent dependencies
    for (Dependance *d = gd->head; d; d = d->next) {
        if (strcmp(d->fait, fait) == 0) {
            for (size_t j = 0; j < d->nb_premisses; j++) {
                highlight_trace(gd, d->premisses_utilisees[j]);
            }
            break;
        }
    }
}

void draw_graph_screen(SDL_Renderer *renderer, 
                        const BaseFaits *BF, 
                        const GrapheDependances *gd, 
                        Button *back_btn, 
                        int mx, int my) {
    // 1. Build and compute levels of unique facts nodes
    node_count = 0;

    // Collect base facts
    for (NoeudListe *p = BF->head; p; p = p->next) {
        if (node_count >= 128) break;
        strcpy(nodes[node_count].name, p->s);
        nodes[node_count].level = 0;
        nodes[node_count].is_deduced = 0;
        nodes[node_count].is_hovered = 0;
        nodes[node_count].highlight = 0;

        // Verify if it is deduced
        for (Dependance *d = gd->head; d; d = d->next) {
            if (strcmp(d->fait, p->s) == 0) {
                nodes[node_count].is_deduced = 1;
                break;
            }
        }
        node_count++;
    }

    // Relax and compute depth levels recursively
    int max_level = 0;
    if (node_count > 0) {
        int changed = 1;
        while (changed) {
            changed = 0;
            for (Dependance *d = gd->head; d; d = d->next) {
                // Find conclusion node index
                int c_idx = -1;
                for (size_t i = 0; i < node_count; i++) {
                    if (strcmp(nodes[i].name, d->fait) == 0) {
                        c_idx = (int)i;
                        break;
                    }
                }
                if (c_idx == -1) continue;

                // Find max level of premises
                int max_p_level = 0;
                for (size_t j = 0; j < d->nb_premisses; j++) {
                    for (size_t i = 0; i < node_count; i++) {
                        if (strcmp(nodes[i].name, d->premisses_utilisees[j]) == 0) {
                            if (nodes[i].level > max_p_level) {
                                max_p_level = nodes[i].level;
                            }
                            break;
                        }
                    }
                }

                if (nodes[c_idx].level != max_p_level + 1) {
                    nodes[c_idx].level = max_p_level + 1;
                    if (nodes[c_idx].level > max_level) {
                        max_level = nodes[c_idx].level;
                    }
                    changed = 1;
                }
            }
        }
    }

    // 2. Position nodes dynamically using grids
    int level_counts[16] = {0};
    int level_drawn[16] = {0};
    for (size_t i = 0; i < node_count; i++) {
        int l = nodes[i].level;
        if (l < 16) level_counts[l]++;
    }

    int radius = 24;
    int spacing_x = (max_level > 0) ? (720 / max_level) : 0;

    for (size_t i = 0; i < node_count; i++) {
        int l = nodes[i].level;
        int count_l = level_counts[l];
        int idx_l = level_drawn[l]++;

        nodes[i].x = 120 + l * spacing_x;
        int spacing_y = 480 / (count_l + 1);
        nodes[i].y = 60 + (idx_l + 1) * spacing_y;

        // Hover detection
        int dx = mx - nodes[i].x;
        int dy = my - nodes[i].y;
        if (dx*dx + dy*dy <= radius*radius) {
            nodes[i].is_hovered = 1;
        }
    }

    // 3. Trigger highlights from hovered nodes
    for (size_t i = 0; i < node_count; i++) {
        if (nodes[i].is_hovered) {
            highlight_trace(gd, nodes[i].name);
        }
    }

    // 4. Draw arrows connecting dependency lines
    for (Dependance *d = gd->head; d; d = d->next) {
        // Find conclusion coordinates
        int cx = 0, cy = 0;
        int c_highlight = 0;
        for (size_t i = 0; i < node_count; i++) {
            if (strcmp(nodes[i].name, d->fait) == 0) {
                cx = nodes[i].x;
                cy = nodes[i].y;
                c_highlight = nodes[i].highlight;
                break;
            }
        }

        // Draw line from each premise
        for (size_t j = 0; j < d->nb_premisses; j++) {
            int px = 0, py = 0;
            for (size_t i = 0; i < node_count; i++) {
                if (strcmp(nodes[i].name, d->premisses_utilisees[j]) == 0) {
                    px = nodes[i].x;
                    py = nodes[i].y;
                    break;
                }
            }

            if (cx == 0 || px == 0) continue;

            // Offset start/end points by radius to keep circles clean
            double dx = cx - px;
            double dy = cy - py;
            double len = sqrt(dx*dx + dy*dy);
            if (len > 2 * radius) {
                double ux = dx / len;
                double uy = dy / len;

                int sx = (int)(px + radius * ux);
                int sy = (int)(py + radius * uy);
                int ex = (int)(cx - radius * ux);
                int ey = (int)(cy - radius * uy);

                SDL_Color line_color = c_highlight ? COLOR_ARROW_ACTIVE : COLOR_ARROW;
                SDL_SetRenderDrawColor(renderer, line_color.r, line_color.g, line_color.b, line_color.a);
                SDL_RenderDrawLine(renderer, sx, sy, ex, ey);

                // Draw arrowhead
                double arrow_len = 8.0;
                int ax1 = (int)(ex - arrow_len * (ux * 0.866 - uy * 0.5));
                int ay1 = (int)(ey - arrow_len * (uy * 0.866 + ux * 0.5));
                int ax2 = (int)(ex - arrow_len * (ux * 0.866 + uy * 0.5));
                int ay2 = (int)(ey - arrow_len * (uy * 0.866 - ux * 0.5));

                SDL_RenderDrawLine(renderer, ex, ey, ax1, ay1);
                SDL_RenderDrawLine(renderer, ex, ey, ax2, ay2);
            }
        }
    }

    // 5. Draw node circles
    for (size_t i = 0; i < node_count; i++) {
        SDL_Color color_outer = COLOR_BORDER;
        if (nodes[i].highlight) {
            color_outer = COLOR_HIGHLIGHT;
        } else if (nodes[i].is_hovered) {
            color_outer = COLOR_TEXT;
        }

        SDL_Color color_inner = nodes[i].is_deduced ? COLOR_NODE_DEDUCED : COLOR_NODE_BASE;

        // Outer border circle
        draw_filled_circle(renderer, nodes[i].x, nodes[i].y, radius, color_outer);
        // Inner circle
        draw_filled_circle(renderer, nodes[i].x, nodes[i].y, radius - 2, color_inner);

        // Node label
        draw_string_centered(renderer, nodes[i].name, nodes[i].x, nodes[i].y, 1, COLOR_TEXT);
    }

    // 6. Draw header and back button
    draw_string_centered(renderer, "VISUAL DEPENDENCY GRAPH", 480, 30, 3, COLOR_HIGHLIGHT);
    draw_string_centered(renderer, "Hover over deduced nodes (Magenta) to trace proof chain", 480, 58, 2, COLOR_TEXT_MUTED);

    draw_button(renderer, back_btn, mx, my);
}
