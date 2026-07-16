#include "app.h"
#include "gui.h"
#include "hach.h"
#include "moteur.h"
#include "io.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

typedef enum {
    STATE_MENU,
    STATE_WORKBENCH,
    STATE_HOW_TO_USE,
    STATE_GRAPH
} AppState;

typedef struct {
    AppState state;
    BaseConnaissances BC;
    BaseFaits BF;
    TableIndex ht;
    GrapheDependances GD;

    size_t rule_scroll_offset;
    int selected_rule_idx;
    int selected_fact_idx;

    // Execution logs
    const char *logs[12];
    char log_buffers[12][256];
    size_t log_count;

    // Text Input Modal state
    int modal_active; // 0 = inactive, 1 = add rule, 2 = add fact
    int modal_focus;  // 0 = field 1, 1 = field 2
    char input_buffer1[64];
    char input_buffer2[64];
} AppStateData;

// Static buttons declarations
static Button menu_buttons[] = {
    {380, 220, 200, 40, "New Workspace", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0},
    {380, 280, 200, 40, "Car Diagnostic", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0},
    {380, 340, 200, 40, "Medical Demo", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0},
    {380, 400, 200, 40, "How to Use", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0},
    {380, 460, 200, 40, "Exit", {51, 65, 85, 255}, {239, 68, 68, 255}, {248, 250, 252, 255}, 0}
};
static const int MENU_BTN_COUNT = sizeof(menu_buttons) / sizeof(menu_buttons[0]);

static Button btn_how_back = {380, 560, 200, 40, "Back", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0};
static Button btn_graph_back = {380, 560, 200, 40, "Back to Workbench", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0};

// Workbench buttons
static Button wb_buttons[] = {
    {20, 460, 140, 35, "Add Rule", {51, 65, 85, 255}, {34, 197, 94, 255}, {248, 250, 252, 255}, 0},
    {175, 460, 140, 35, "Delete Rule", {51, 65, 85, 255}, {239, 68, 68, 255}, {248, 250, 252, 255}, 0},
    {330, 460, 140, 35, "Clear Rules", {51, 65, 85, 255}, {239, 68, 68, 255}, {248, 250, 252, 255}, 0},
    {490, 460, 140, 35, "Add Fact", {51, 65, 85, 255}, {34, 197, 94, 255}, {248, 250, 252, 255}, 0},
    {645, 460, 140, 35, "Delete Fact", {51, 65, 85, 255}, {239, 68, 68, 255}, {248, 250, 252, 255}, 0},
    {800, 460, 140, 35, "Clear Facts", {51, 65, 85, 255}, {239, 68, 68, 255}, {248, 250, 252, 255}, 0},
    {20, 510, 210, 30, "Scroll Up", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0},
    {250, 510, 220, 30, "Scroll Down", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0},
    {490, 510, 210, 30, "Run Inference", {51, 65, 85, 255}, {250, 204, 21, 255}, {15, 23, 42, 255}, 0},
    {715, 510, 225, 30, "Show Graph", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0},
    {380, 565, 200, 35, "Main Menu", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0}
};
static const int WB_BTN_COUNT = sizeof(wb_buttons) / sizeof(wb_buttons[0]);

// Modal action buttons
static Button btn_modal_save = {330, 420, 140, 35, "Save", {51, 65, 85, 255}, {34, 197, 94, 255}, {248, 250, 252, 255}, 0};
static Button btn_modal_cancel = {490, 420, 140, 35, "Cancel", {51, 65, 85, 255}, {239, 68, 68, 255}, {248, 250, 252, 255}, 0};

static void add_log_line(AppStateData *app, const char *msg) {
    if (app->log_count < 12) {
        strcpy(app->log_buffers[app->log_count], msg);
        app->logs[app->log_count] = app->log_buffers[app->log_count];
        app->log_count++;
    } else {
        // Shift previous logs
        for (int i = 0; i < 11; i++) {
            strcpy(app->log_buffers[i], app->log_buffers[i + 1]);
        }
        strcpy(app->log_buffers[11], msg);
        app->log_count = 12;
    }
}

static void clear_logs(AppStateData *app) {
    app->log_count = 0;
    for (int i = 0; i < 12; i++) {
        app->logs[i] = NULL;
        app->log_buffers[i][0] = '\0';
    }
}

static void load_car_diagnostic_demo(AppStateData *app) {
    bc_vider(&app->BC);
    liste_vider(&app->BF);
    hash_table_clear(&app->ht);
    dependances_vider(&app->GD);
    clear_logs(app);

    // R1: !reservoirVide & pharesFonctionnent & !moteurDemarre => problemeBougie
    Regle r1;
    regle_creer(&r1);
    regle_ajouter_premisse(&r1, "!reservoirVide");
    regle_ajouter_premisse(&r1, "pharesFonctionnent");
    regle_ajouter_premisse(&r1, "!moteurDemarre");
    regle_fixer_conclusion(&r1, "problemeBougie");
    bc_ajouter_regle_en_queue(&app->BC, &r1);
    regle_detruire(&r1);

    // R2: !moteurDemarre & !pharesFonctionnent => problemeBatterie
    Regle r2;
    regle_creer(&r2);
    regle_ajouter_premisse(&r2, "!moteurDemarre");
    regle_ajouter_premisse(&r2, "!pharesFonctionnent");
    regle_fixer_conclusion(&r2, "problemeBatterie");
    bc_ajouter_regle_en_queue(&app->BC, &r2);
    regle_detruire(&r2);

    // R3: moteurDemarre & !pharesFonctionnent => problemeStarter
    Regle r3;
    regle_creer(&r3);
    regle_ajouter_premisse(&r3, "moteurDemarre");
    regle_ajouter_premisse(&r3, "!pharesFonctionnent");
    regle_fixer_conclusion(&r3, "problemeStarter");
    bc_ajouter_regle_en_queue(&app->BC, &r3);
    regle_detruire(&r3);

    // Add base facts: !reservoirVide, pharesFonctionnent, !moteurDemarre
    liste_ajouter_fin(&app->BF, "!reservoirVide");
    liste_ajouter_fin(&app->BF, "pharesFonctionnent");
    liste_ajouter_fin(&app->BF, "!moteurDemarre");

    // Populate hash table
    for (NoeudListe *p = app->BF.head; p; p = p->next) {
        hash_table_insert(&app->ht, p->s);
    }

    add_log_line(app, "Car Diagnostic Demo loaded successfully.");
    add_log_line(app, "Rules count: 3. Base facts count: 3.");
    add_log_line(app, "Click 'Run Inference' to launch.");
}

static void load_medical_diagnostic_demo(AppStateData *app) {
    bc_vider(&app->BC);
    liste_vider(&app->BF);
    hash_table_clear(&app->ht);
    dependances_vider(&app->GD);
    clear_logs(app);

    // R1: fever & cough => flu
    Regle r1;
    regle_creer(&r1);
    regle_ajouter_premisse(&r1, "fever");
    regle_ajouter_premisse(&r1, "cough");
    regle_fixer_conclusion(&r1, "flu");
    bc_ajouter_regle_en_queue(&app->BC, &r1);
    regle_detruire(&r1);

    // R2: flu & high_temp => consult_doctor
    Regle r2;
    regle_creer(&r2);
    regle_ajouter_premisse(&r2, "flu");
    regle_ajouter_premisse(&r2, "high_temp");
    regle_fixer_conclusion(&r2, "consult_doctor");
    bc_ajouter_regle_en_queue(&app->BC, &r2);
    regle_detruire(&r2);

    // R3: runny_nose & sneeze => cold
    Regle r3;
    regle_creer(&r3);
    regle_ajouter_premisse(&r3, "runny_nose");
    regle_ajouter_premisse(&r3, "sneeze");
    regle_fixer_conclusion(&r3, "cold");
    bc_ajouter_regle_en_queue(&app->BC, &r3);
    regle_detruire(&r3);

    // Add base facts: fever, cough, high_temp
    liste_ajouter_fin(&app->BF, "fever");
    liste_ajouter_fin(&app->BF, "cough");
    liste_ajouter_fin(&app->BF, "high_temp");

    // Populate hash table
    for (NoeudListe *p = app->BF.head; p; p = p->next) {
        hash_table_insert(&app->ht, p->s);
    }

    add_log_line(app, "Medical Diagnostic Demo loaded successfully.");
    add_log_line(app, "Rules count: 3. Base facts count: 3.");
    add_log_line(app, "Click 'Run Inference' to test chaining.");
}

static void run_inference_engine(AppStateData *app) {
    clear_logs(app);
    add_log_line(app, "Launching Forward Chaining Inference...");

    // Clear hash table and sync with current facts base
    hash_table_clear(&app->ht);
    for (NoeudListe *p = app->BF.head; p; p = p->next) {
        hash_table_insert(&app->ht, p->s);
    }

    // Clear dependency graph
    dependances_vider(&app->GD);

    // Launch forward chaining
    lancer_inference(&app->BC, &app->BF, &app->ht, &app->GD);

    // Log newly deduced facts
    int count = 0;
    for (Dependance *d = app->GD.head; d; d = d->next) {
        char log_msg[256];
        sprintf(log_msg, ">> Deduced fact: %s", d->fait);
        add_log_line(app, log_msg);
        count++;
    }

    if (count == 0) {
        add_log_line(app, "Inference complete. No new facts deduced.");
    } else {
        char summary[64];
        sprintf(summary, "Completed. Deduced %d new fact(s).", count);
        add_log_line(app, summary);
    }
}

static void handle_click_workbench(AppStateData *app, int mx, int my) {
    if (app->modal_active != 0) {
        // Modal input focus checks
        if (mx >= 260 && mx < 700 && my >= 255 && my < 290) {
            app->modal_focus = 0;
        } else if (app->modal_active == 1 && mx >= 260 && mx < 700 && my >= 335 && my < 370) {
            app->modal_focus = 1;
        }

        // Modal Save button
        if (is_button_clicked(&btn_modal_save, mx, my)) {
            if (app->modal_active == 1) {
                // Save new rule
                if (app->input_buffer1[0] != '\0' && app->input_buffer2[0] != '\0') {
                    Regle r;
                    regle_creer(&r);
                    
                    // Parse comma-separated premises
                    char premisses_copy[128];
                    strcpy(premisses_copy, app->input_buffer1);
                    char *tok = strtok(premisses_copy, ", ");
                    while (tok) {
                        regle_ajouter_premisse(&r, tok);
                        tok = strtok(NULL, ", ");
                    }

                    regle_fixer_conclusion(&r, app->input_buffer2);
                    bc_ajouter_regle_en_queue(&app->BC, &r);
                    regle_detruire(&r);
                    add_log_line(app, "Rule added successfully.");
                }
            } else if (app->modal_active == 2) {
                // Save new fact
                if (app->input_buffer1[0] != '\0') {
                    if (!liste_contient(&app->BF, app->input_buffer1)) {
                        liste_ajouter_fin(&app->BF, app->input_buffer1);
                        hash_table_insert(&app->ht, app->input_buffer1);
                        char log_msg[128];
                        sprintf(log_msg, "Fact '%s' added.", app->input_buffer1);
                        add_log_line(app, log_msg);
                    } else {
                        add_log_line(app, "Fact already present in base.");
                    }
                }
            }
            app->modal_active = 0;
            SDL_StopTextInput();
        }
        // Modal Cancel button
        else if (is_button_clicked(&btn_modal_cancel, mx, my)) {
            app->modal_active = 0;
            SDL_StopTextInput();
        }
        return;
    }

    // Check clicks on list items to select them
    // Selection inside BC rules panel (20, 80, 450, 360)
    if (mx >= 20 && mx < 470 && my >= 130 && my < 440) {
        int idx = (int)app->rule_scroll_offset + (my - 130) / 24;
        if (idx >= 0 && (size_t)idx < app->BC.size) {
            app->selected_rule_idx = idx;
        } else {
            app->selected_rule_idx = -1;
        }
    }
    // Selection inside BF facts panel (490, 80, 450, 200)
    else if (mx >= 490 && mx < 940 && my >= 130 && my < 270) {
        int col = (mx - 510) / 105;
        int row = (my - 130) / 22;
        if (col >= 0 && col < 4 && row >= 0 && row < 8) {
            int idx = row * 4 + col;
            if (idx >= 0 && (size_t)idx < app->BF.size) {
                app->selected_fact_idx = idx;
            } else {
                app->selected_fact_idx = -1;
            }
        }
    }

    // Process Workbench action buttons
    if (is_button_clicked(&wb_buttons[0], mx, my)) {
        // Add Rule
        app->modal_active = 1;
        app->modal_focus = 0;
        app->input_buffer1[0] = '\0';
        app->input_buffer2[0] = '\0';
        SDL_StartTextInput();
    } else if (is_button_clicked(&wb_buttons[1], mx, my)) {
        // Delete Rule
        if (app->selected_rule_idx != -1) {
            bc_supprimer_regle_index(&app->BC, (size_t)app->selected_rule_idx);
            app->selected_rule_idx = -1;
            add_log_line(app, "Rule removed.");
        } else {
            add_log_line(app, "No rule selected to delete.");
        }
    } else if (is_button_clicked(&wb_buttons[2], mx, my)) {
        // Clear Rules
        bc_vider(&app->BC);
        app->selected_rule_idx = -1;
        add_log_line(app, "Knowledge Base cleared.");
    } else if (is_button_clicked(&wb_buttons[3], mx, my)) {
        // Add Fact
        app->modal_active = 2;
        app->modal_focus = 0;
        app->input_buffer1[0] = '\0';
        SDL_StartTextInput();
    } else if (is_button_clicked(&wb_buttons[4], mx, my)) {
        // Delete Fact (handles cascading dependency tracking)
        if (app->selected_fact_idx != -1) {
            // Find fact name from selected index
            NoeudListe *p = app->BF.head;
            for (int i = 0; i < app->selected_fact_idx; i++) p = p->next;
            
            char fact_name[64];
            strcpy(fact_name, p->s);

            dependances_supprimer_fait(&app->GD, fact_name, &app->BF, &app->ht);
            app->selected_fact_idx = -1;
            
            char log_msg[128];
            sprintf(log_msg, "Fact '%s' and dependencies removed.", fact_name);
            add_log_line(app, log_msg);
        } else {
            add_log_line(app, "No fact selected to delete.");
        }
    } else if (is_button_clicked(&wb_buttons[5], mx, my)) {
        // Clear Facts
        liste_vider(&app->BF);
        hash_table_clear(&app->ht);
        dependances_vider(&app->GD);
        app->selected_fact_idx = -1;
        add_log_line(app, "Facts Base cleared.");
    } else if (is_button_clicked(&wb_buttons[6], mx, my)) {
        // Scroll Up Rules
        if (app->rule_scroll_offset > 0) app->rule_scroll_offset--;
    } else if (is_button_clicked(&wb_buttons[7], mx, my)) {
        // Scroll Down Rules
        if (app->rule_scroll_offset + 12 < app->BC.size) app->rule_scroll_offset++;
    } else if (is_button_clicked(&wb_buttons[8], mx, my)) {
        // Run Inference
        if (bc_est_vide(&app->BC)) {
            add_log_line(app, "Cannot run inference: Rules base is empty.");
        } else {
            run_inference_engine(app);
        }
    } else if (is_button_clicked(&wb_buttons[9], mx, my)) {
        // Show Graph
        app->state = STATE_GRAPH;
    } else if (is_button_clicked(&wb_buttons[10], mx, my)) {
        // Main Menu
        app->state = STATE_MENU;
    }
}

int run_app(void) {
    srand((unsigned int)time(NULL));

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) < 0) {
        printf("SDL Init Error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Expert System Workbench - UTBM LO21",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        960, 640,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        printf("Window Creation Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(
        window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    if (!renderer) {
        printf("Renderer Creation Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    AppStateData app;
    app.state = STATE_MENU;
    bc_init(&app.BC);
    liste_init(&app.BF);
    hash_table_init(&app.ht);
    dependances_init(&app.GD);

    app.rule_scroll_offset = 0;
    app.selected_rule_idx = -1;
    app.selected_fact_idx = -1;
    clear_logs(&app);
    app.modal_active = 0;
    app.modal_focus = 0;

    int running = 1;
    while (running) {
        SDL_Event event;
        int mx = 0, my = 0;
        SDL_GetMouseState(&mx, &my);

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            } else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                switch (app.state) {
                    case STATE_MENU:
                        if (is_button_clicked(&menu_buttons[0], mx, my)) {
                            // New Workspace
                            bc_vider(&app.BC);
                            liste_vider(&app.BF);
                            hash_table_clear(&app.ht);
                            dependances_vider(&app.GD);
                            clear_logs(&app);
                            app.state = STATE_WORKBENCH;
                        } else if (is_button_clicked(&menu_buttons[1], mx, my)) {
                            // Car Diagnostic Demo
                            load_car_diagnostic_demo(&app);
                            app.state = STATE_WORKBENCH;
                        } else if (is_button_clicked(&menu_buttons[2], mx, my)) {
                            // Medical Diagnostic Demo
                            load_medical_diagnostic_demo(&app);
                            app.state = STATE_WORKBENCH;
                        } else if (is_button_clicked(&menu_buttons[3], mx, my)) {
                            // How to Use
                            app.state = STATE_HOW_TO_USE;
                        } else if (is_button_clicked(&menu_buttons[4], mx, my)) {
                            // Exit
                            running = 0;
                        }
                        break;

                    case STATE_HOW_TO_USE:
                        if (is_button_clicked(&btn_how_back, mx, my)) {
                            app.state = STATE_MENU;
                        }
                        break;

                    case STATE_GRAPH:
                        if (is_button_clicked(&btn_graph_back, mx, my)) {
                            app.state = STATE_WORKBENCH;
                        }
                        break;

                    case STATE_WORKBENCH:
                        handle_click_workbench(&app, mx, my);
                        break;
                }
            } else if (app.modal_active != 0) {
                // Key and Text input checks for modal boxes
                if (event.type == SDL_KEYDOWN) {
                    char *active_buf = (app.modal_focus == 0) ? app.input_buffer1 : app.input_buffer2;
                    size_t len = strlen(active_buf);

                    if (event.key.keysym.sym == SDLK_BACKSPACE) {
                        if (len > 0) active_buf[len - 1] = '\0';
                    } else if (event.key.keysym.sym == SDLK_TAB) {
                        if (app.modal_active == 1) {
                            app.modal_focus = !app.modal_focus;
                        }
                    } else if (event.key.keysym.sym == SDLK_ESCAPE) {
                        app.modal_active = 0;
                        SDL_StopTextInput();
                    } else if (event.key.keysym.sym == SDLK_RETURN) {
                        // Simulate saving click
                        int smx = btn_modal_save.x + 5;
                        int smy = btn_modal_save.y + 5;
                        handle_click_workbench(&app, smx, smy);
                    }
                } else if (event.type == SDL_TEXTINPUT) {
                    char *active_buf = (app.modal_focus == 0) ? app.input_buffer1 : app.input_buffer2;
                    if (strlen(active_buf) + strlen(event.text.text) < 60) {
                        strcat(active_buf, event.text.text);
                    }
                }
            }
        }

        // Draw Screen
        SDL_SetRenderDrawColor(renderer, COLOR_BG.r, COLOR_BG.g, COLOR_BG.b, 255);
        SDL_RenderClear(renderer);

        switch (app.state) {
            case STATE_MENU:
                draw_menu_screen(renderer, menu_buttons, MENU_BTN_COUNT, mx, my);
                break;
            case STATE_HOW_TO_USE:
                draw_how_to_use_screen(renderer, &btn_how_back, mx, my);
                break;
            case STATE_GRAPH:
                draw_graph_screen(renderer, &app.BF, &app.GD, &btn_graph_back, mx, my);
                break;
            case STATE_WORKBENCH:
                draw_workbench_screen(renderer, 
                                      &app.BC, app.rule_scroll_offset, app.selected_rule_idx,
                                      &app.BF, app.selected_fact_idx,
                                      app.logs, app.log_count,
                                      wb_buttons, WB_BTN_COUNT,
                                      mx, my);

                // Modal pop-up overrides the workbench screen drawing
                if (app.modal_active != 0) {
                    if (app.modal_active == 1) {
                        draw_input_modal(renderer, "ADD NEW EXPERT RULE", 
                                         "Enter comma-separated premises (e.g. A, B, C):", app.input_buffer1, (app.modal_focus == 0),
                                         "Enter conclusion fact (e.g. D):", app.input_buffer2, (app.modal_focus == 1),
                                         &btn_modal_save, &btn_modal_cancel, mx, my);
                    } else if (app.modal_active == 2) {
                        draw_input_modal(renderer, "ADD NEW ACTIVE FACT", 
                                         "Enter fact proposition (e.g. fever):", app.input_buffer1, 1,
                                         NULL, NULL, 0,
                                         &btn_modal_save, &btn_modal_cancel, mx, my);
                    }
                }
                break;
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(10);
    }

    bc_vider(&app.BC);
    liste_vider(&app.BF);
    hash_table_clear(&app.ht);
    dependances_vider(&app.GD);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
