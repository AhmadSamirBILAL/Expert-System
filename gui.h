#ifndef GUI_H
#define GUI_H

#include <SDL2/SDL.h>
#include "base_connaissances.h"
#include "moteur.h"

// Color palette constants
extern const SDL_Color COLOR_BG;
extern const SDL_Color COLOR_PANEL_BG;
extern const SDL_Color COLOR_BORDER;
extern const SDL_Color COLOR_TEXT;
extern const SDL_Color COLOR_TEXT_MUTED;
extern const SDL_Color COLOR_HIGHLIGHT;
extern const SDL_Color COLOR_NODE_BASE;
extern const SDL_Color COLOR_NODE_DEDUCED;
extern const SDL_Color COLOR_ARROW;
extern const SDL_Color COLOR_ARROW_ACTIVE;

/**
 * @brief Interactive GUI Button.
 */
typedef struct {
    int x, y, w, h;
    const char *label;
    SDL_Color bg_color;
    SDL_Color hover_color;
    SDL_Color text_color;
    int is_hovered;
} Button;

// Core bitmap font rendering functions
void draw_char(SDL_Renderer *renderer, char c, int x, int y, int scale, SDL_Color color);
void draw_string(SDL_Renderer *renderer, const char *str, int x, int y, int scale, SDL_Color color);
void draw_string_centered(SDL_Renderer *renderer, const char *str, int cx, int cy, int scale, SDL_Color color);

// Button drawing and checking helpers
void draw_button(SDL_Renderer *renderer, Button *btn, int mx, int my);
int is_button_clicked(const Button *btn, int mx, int my);

/**
 * @brief Draws the main menu screen.
 */
void draw_menu_screen(SDL_Renderer *renderer, Button *buttons, int btn_count, int mx, int my);

/**
 * @brief Draws the interactive how-to-use instructions screen.
 */
void draw_how_to_use_screen(SDL_Renderer *renderer, Button *back_btn, int mx, int my);

/**
 * @brief Draws the main workbench workspace.
 * 
 * Includes the rules list (scrollable), facts list, execution logs, and actions buttons.
 */
void draw_workbench_screen(SDL_Renderer *renderer, 
                           const BaseConnaissances *BC, size_t rule_scroll_offset, int selected_rule_idx,
                           const BaseFaits *BF, int selected_fact_idx,
                           const char *log_lines[12], size_t log_count,
                           Button *buttons, int btn_count,
                           int mx, int my);

/**
 * @brief Draws a text-input prompt dialog box (modal).
 */
void draw_input_modal(SDL_Renderer *renderer, 
                      const char *title, 
                      const char *prompt1, const char *input1, int active1,
                      const char *prompt2, const char *input2, int active2,
                      Button *save_btn, Button *cancel_btn,
                      int mx, int my);

/**
 * @brief Draws the node-based visual dependency graph.
 */
void draw_graph_screen(SDL_Renderer *renderer, 
                        const BaseFaits *BF, 
                        const GrapheDependances *gd, 
                        Button *back_btn, 
                        int mx, int my);

#endif // GUI_H
