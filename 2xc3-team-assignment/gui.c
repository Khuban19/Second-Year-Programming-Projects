#include "gui.h"
#include <SDL.h>
#include <SDL_ttf.h>
#include <stdio.h>
#include <string.h>

#define WINDOW_WIDTH 900
#define WINDOW_HEIGHT 760
#define GRID_X 45
#define GRID_Y 155
#define CELL_SIZE 60
#define GRID_SIZE 540
#define BUTTON_X 640
#define BUTTON_WIDTH 210
#define BUTTON_HEIGHT 48

typedef enum {
    SCREEN_HOME,
    SCREEN_GAME,
    SCREEN_WIN,
    SCREEN_GAME_OVER
} Screen;

typedef struct {
    SDL_Rect rect;
    const char *label;
    int value;
} GUIButton;

static const SDL_Color BG = {246, 245, 242, 255};
static const SDL_Color WHITE = {255, 255, 255, 255};
static const SDL_Color TEXT = {39, 41, 48, 255};
static const SDL_Color NAVY = {65, 70, 93, 255};
static const SDL_Color HOVER = {91, 96, 120, 255};
static const SDL_Color SELECTED = {232, 230, 240, 255};
static const SDL_Color ERROR = {243, 222, 219, 255};
static const SDL_Color GRID_LIGHT = {216, 215, 211, 255};
static const SDL_Color GRID_DARK = {98, 99, 107, 255};
static const SDL_Color HEART = {190, 105, 119, 255};

static const SDL_Color NUMBER_COLORS[10] = {
    {255,255,255,255},
    {232,195,192,255},
    {232,208,181,255},
    {232,221,180,255},
    {200,215,194,255},
    {191,215,211,255},
    {193,210,224,255},
    {197,203,224,255},
    {211,200,223,255},
    {223,197,209,255}
};

static void draw_text(SDL_Renderer *r, TTF_Font *font,
                      const char *message, int x, int y,
                      int max_width, SDL_Color color)
{
    SDL_Surface *surface = TTF_RenderUTF8_Blended_Wrapped(
        font, message, color, (Uint32)max_width);

    if (!surface) return;

    SDL_Texture *texture = SDL_CreateTextureFromSurface(r, surface);

    if (texture) {
        SDL_Rect destination = {x, y, surface->w, surface->h};
        SDL_RenderCopy(r, texture, NULL, &destination);
        SDL_DestroyTexture(texture);
    }

    SDL_FreeSurface(surface);
}

static void draw_centered(SDL_Renderer *r, TTF_Font *font,
                          const char *message, SDL_Rect area,
                          SDL_Color color)
{
    SDL_Surface *surface = TTF_RenderUTF8_Blended(font, message, color);
    if (!surface) return;

    SDL_Texture *texture = SDL_CreateTextureFromSurface(r, surface);

    if (texture) {
        SDL_Rect destination = {
            area.x + (area.w - surface->w) / 2,
            area.y + (area.h - surface->h) / 2,
            surface->w,
            surface->h
        };
        SDL_RenderCopy(r, texture, NULL, &destination);
        SDL_DestroyTexture(texture);
    }

    SDL_FreeSurface(surface);
}

static void fill_rect(SDL_Renderer *r, SDL_Rect rect, SDL_Color color)
{
    SDL_SetRenderDrawColor(r, color.r, color.g, color.b, color.a);
    SDL_RenderFillRect(r, &rect);
}

static void draw_button(SDL_Renderer *r, TTF_Font *font,
                        GUIButton button, int mx, int my)
{
    SDL_Color color = SDL_PointInRect(&(SDL_Point){mx, my}, &button.rect)
        ? HOVER : NAVY;

    fill_rect(r, button.rect, color);
    draw_centered(r, font, button.label, button.rect, WHITE);
}

static const char *difficulty_name(SudokuDifficulty difficulty)
{
    if (difficulty == SUDOKU_EASY) return "Easy";
    if (difficulty == SUDOKU_MEDIUM) return "Medium";
    return "Hard";
}

static void draw_home(SDL_Renderer *r, TTF_Font *font,
                      int mx, int my, GUIButton *buttons)
{
    SDL_RenderClear(r);

    SDL_Rect title = {0, 75, WINDOW_WIDTH, 65};
    draw_centered(r, font, "Suji Sudoku", title, NAVY);

    SDL_Rect subtitle = {0, 140, WINDOW_WIDTH, 35};
    draw_centered(r, font, "A calm space to challenge your mind",
                  subtitle, TEXT);

    draw_text(r, font, "HOW TO PLAY", 180, 230, 540, NAVY);
    draw_text(r, font,
        "1. Fill every row with the numbers 1 to 9.\n"
        "2. Fill every column with the numbers 1 to 9.\n"
        "3. Each 3 x 3 box must contain 1 to 9.\n"
        "4. Given numbers cannot be changed.\n"
        "5. You have five lives. Invalid moves cost one life.\n"
        "6. Hints have a 30-second cooldown.",
        180, 275, 540, TEXT);

    draw_text(r, font, "CHOOSE YOUR DIFFICULTY",
              180, 445, 540, NAVY);

    for (int i = 0; i < 3; i++) {
        draw_button(r, font, buttons[i], mx, my);
    }

    SDL_Rect footer = {0, 650, WINDOW_WIDTH, 35};
    draw_centered(r, font, "Select a difficulty to begin",
                  footer, TEXT);

    SDL_RenderPresent(r);
}

static void draw_board(SDL_Renderer *r, TTF_Font *font,
                       const SudokuGUIHooks *hooks, void *context,
                       int selected_row, int selected_col,
                       int error_row, int error_col)
{
    SDL_Rect board = {GRID_X, GRID_Y, GRID_SIZE, GRID_SIZE};
    fill_rect(r, board, WHITE);

    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            SDL_Rect cell = {
                GRID_X + col * CELL_SIZE,
                GRID_Y + row * CELL_SIZE,
                CELL_SIZE, CELL_SIZE
            };

            SDL_Color fill = WHITE;

            if (row == error_row && col == error_col)
                fill = ERROR;
            else if (row == selected_row && col == selected_col)
                fill = SELECTED;

            fill_rect(r, cell, fill);

            int value = hooks->get_value(context, row, col);

            if (value >= 1 && value <= 9) {
                char number[2] = {(char)('0' + value), '\0'};
                SDL_Rect tile = {
                    cell.x + 11, cell.y + 8, 38, 44
                };

                fill_rect(r, tile, NUMBER_COLORS[value]);

                draw_centered(r, font, number, tile,
                    hooks->is_fixed(context, row, col) ? NAVY : TEXT);
            }
        }
    }

    for (int i = 0; i <= 9; i++) {
        int thickness = (i % 3 == 0) ? 3 : 1;
        SDL_Color color = (i % 3 == 0) ? GRID_DARK : GRID_LIGHT;

        SDL_SetRenderDrawColor(r, color.r, color.g, color.b, color.a);

        for (int t = 0; t < thickness; t++) {
            int x = GRID_X + i * CELL_SIZE + t;
            int y = GRID_Y + i * CELL_SIZE + t;

            SDL_RenderDrawLine(r, x, GRID_Y, x, GRID_Y + GRID_SIZE);
            SDL_RenderDrawLine(r, GRID_X, y, GRID_X + GRID_SIZE, y);
        }
    }

    if (selected_row >= 0 && selected_col >= 0) {
        SDL_Rect selected = {
            GRID_X + selected_col * CELL_SIZE,
            GRID_Y + selected_row * CELL_SIZE,
            CELL_SIZE, CELL_SIZE
        };

        SDL_SetRenderDrawColor(r, NAVY.r, NAVY.g, NAVY.b, NAVY.a);
        SDL_RenderDrawRect(r, &selected);
    }
}

static void draw_game(SDL_Renderer *r, TTF_Font *font,
                      const SudokuGUIHooks *hooks, void *context,
                      int selected_row, int selected_col,
                      int error_row, int error_col,
                      int lives, int elapsed_seconds,
                      int hint_seconds, SudokuDifficulty difficulty,
                      const char *status, int mx, int my,
                      GUIButton *buttons)
{
    SDL_RenderClear(r);

    SDL_Rect title = {0, 20, WINDOW_WIDTH, 45};
    draw_centered(r, font, "Suji Sudoku", title, NAVY);

    char info[120];
    snprintf(info, sizeof(info), "%s   |   Time: %02d:%02d",
             difficulty_name(difficulty),
             elapsed_seconds / 60, elapsed_seconds % 60);
    draw_text(r, font, info, GRID_X, 100, GRID_SIZE, TEXT);

    char hearts[64] = "Lives: ";
    for (int i = 0; i < 5; i++) {
        strcat(hearts, i < lives ? "\xE2\x99\xA5 " : "x  ");
    }
    draw_text(r, font, hearts, BUTTON_X, 100, BUTTON_WIDTH, HEART);
    draw_text(r, font, hearts, BUTTON_X, 100, BUTTON_WIDTH, HEART);

    draw_board(r, font, hooks, context,
               selected_row, selected_col, error_row, error_col);

    draw_text(r, font, "GAME CONTROLS",
              BUTTON_X, 155, BUTTON_WIDTH, NAVY);

    for (int i = 0; i < 4; i++) {
        if (i == 0 && hint_seconds > 0) {
            char hint_label[50];
            snprintf(hint_label, sizeof(hint_label),
                     "Hint in %ds", hint_seconds);
            GUIButton temporary = buttons[i];
            temporary.label = hint_label;
            draw_button(r, font, temporary, mx, my);
        } else {
            draw_button(r, font, buttons[i], mx, my);
        }
    }

    draw_text(r, font, status, BUTTON_X, 475, BUTTON_WIDTH, TEXT);
    draw_text(r, font, "Select a cell, then press 1-9.",
              GRID_X, 715, GRID_SIZE, TEXT);

    SDL_RenderPresent(r);
}

static void draw_end_screen(SDL_Renderer *r, TTF_Font *font,
                            const char *heading, const char *message,
                            int mx, int my, GUIButton *buttons)
{
    SDL_RenderClear(r);

    SDL_Rect title = {0, 170, WINDOW_WIDTH, 65};
    draw_centered(r, font, heading, title, NAVY);

    SDL_Rect details = {150, 260, 600, 80};
    draw_centered(r, font, message, details, TEXT);

    draw_button(r, font, buttons[0], mx, my);
    draw_button(r, font, buttons[1], mx, my);

    SDL_RenderPresent(r);
}

static int start_game(const SudokuGUIHooks *hooks, void *context,
                      SudokuDifficulty difficulty)
{
    return hooks->new_game &&
           hooks->new_game(context, difficulty);
}

static int get_digit(SDL_Keycode key)
{
    if (key >= SDLK_1 && key <= SDLK_9)
        return (int)(key - SDLK_0);

    if (key >= SDLK_KP_1 && key <= SDLK_KP_9)
        return (int)(key - SDLK_KP_0);

    return 0;
}

int sudoku_gui_run(const SudokuGUIHooks *hooks, void *context)
{
    if (!hooks || !hooks->get_value || !hooks->is_fixed ||
        !hooks->set_value || !hooks->is_valid_move ||
        !hooks->get_hint || !hooks->solve || !hooks->reset ||
        !hooks->is_complete || !hooks->new_game) {
        fprintf(stderr, "GUI callbacks are missing.\n");
        return 1;
    }

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL error: %s\n", SDL_GetError());
        return 1;
    }

    if (TTF_Init() != 0) {
        fprintf(stderr, "SDL_ttf error: %s\n", TTF_GetError());
        SDL_Quit();
        return 1;
    }

    TTF_Font *font = TTF_OpenFont(
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 21);

    if (!font) {
        fprintf(stderr, "Font error: %s\n", TTF_GetError());
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Suji Sudoku", SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN);

    if (!window) {
        fprintf(stderr, "Window error: %s\n", SDL_GetError());
        TTF_CloseFont(font);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    if (!renderer)
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);

    if (!renderer) {
        fprintf(stderr, "Renderer error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        TTF_CloseFont(font);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    GUIButton home_buttons[3] = {
        {{180, 500, 160, 55}, "Easy", SUDOKU_EASY},
        {{370, 500, 160, 55}, "Medium", SUDOKU_MEDIUM},
        {{560, 500, 160, 55}, "Hard", SUDOKU_HARD}
    };

    GUIButton game_buttons[4] = {
        {{BUTTON_X, 195, BUTTON_WIDTH, BUTTON_HEIGHT}, "Hint", 0},
        {{BUTTON_X, 260, BUTTON_WIDTH, BUTTON_HEIGHT}, "Check Answers", 1},
        {{BUTTON_X, 325, BUTTON_WIDTH, BUTTON_HEIGHT}, "Solve Puzzle", 2},
        {{BUTTON_X, 390, BUTTON_WIDTH, BUTTON_HEIGHT}, "Reset", 3}
    };

    GUIButton end_buttons[2] = {
        {{250, 400, 180, 55}, "Play Again", 0},
        {{470, 400, 180, 55}, "Home", 1}
    };

    Screen screen = SCREEN_HOME;
    SudokuDifficulty difficulty = SUDOKU_EASY;
    int selected_row = -1, selected_col = -1;
    int error_row = -1, error_col = -1;
    int lives = 5;
    int running = 1;
    int mouse_x = 0, mouse_y = 0;
    int elapsed_seconds = 0;
    int hint_seconds = 0;
    Uint32 game_start = 0;
    Uint32 hint_ready_at = 0;
    char status[200] = "Select a cell to begin.";

    while (running) {
        SDL_Event event;
        Uint32 now = SDL_GetTicks();

        SDL_GetMouseState(&mouse_x, &mouse_y);

        if (screen == SCREEN_GAME) {
            elapsed_seconds = (int)((now - game_start) / 1000);

            if (hint_ready_at > now)
                hint_seconds = (int)((hint_ready_at - now + 999) / 1000);
            else
                hint_seconds = 0;
        }

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }

            else if (event.type == SDL_MOUSEBUTTONDOWN &&
                     event.button.button == SDL_BUTTON_LEFT) {
                int x = event.button.x;
                int y = event.button.y;
                SDL_Point point = {x, y};

                if (screen == SCREEN_HOME) {
                    for (int i = 0; i < 3; i++) {
                        if (SDL_PointInRect(&point, &home_buttons[i].rect)) {
                            difficulty = (SudokuDifficulty)i;

                            if (start_game(hooks, context, difficulty)) {
                                screen = SCREEN_GAME;
                                lives = 5;
                                selected_row = selected_col = -1;
                                error_row = error_col = -1;
                                game_start = SDL_GetTicks();
                                hint_ready_at = 0;
                                snprintf(status, sizeof(status),
                                         "Good luck! Select a cell.");
                            }
                        }
                    }
                }

                else if (screen == SCREEN_GAME) {
                    int clicked_button = 0;

                    for (int i = 0; i < 4; i++) {
                        if (SDL_PointInRect(&point, &game_buttons[i].rect)) {
                            clicked_button = 1;

                            if (i == 0) {
                                if (SDL_GetTicks() < hint_ready_at) {
                                    snprintf(status, sizeof(status),
                                             "Please wait for the hint cooldown.");
                                } else {
                                    int row = -1, col = -1, value = 0;

                                    if (hooks->get_hint(context, &row, &col, &value) &&
                                        row >= 0 && row < 9 &&
                                        col >= 0 && col < 9 &&
                                        value >= 1 && value <= 9 &&
                                        !hooks->is_fixed(context, row, col) &&
                                        hooks->set_value(context, row, col, value)) {
                                        selected_row = row;
                                        selected_col = col;
                                        hint_ready_at = SDL_GetTicks() + 30000;
                                        snprintf(status, sizeof(status),
                                                 "Hint added. Cooldown: 30 seconds.");
                                    } else {
                                        snprintf(status, sizeof(status),
                                                 "No hint is available.");
                                    }
                                }
                            }

                            else if (i == 1) {
                                if (hooks->is_complete(context)) {
                                    screen = SCREEN_WIN;
                                } else {
                                    snprintf(status, sizeof(status),
                                             "The puzzle is not complete yet.");
                                }
                            }

                            else if (i == 2) {
                                if (hooks->solve(context) &&
                                    hooks->is_complete(context)) {
                                    screen = SCREEN_WIN;
                                } else {
                                    snprintf(status, sizeof(status),
                                             "Could not solve the puzzle.");
                                }
                            }

                            else if (i == 3) {
                                if (hooks->reset(context)) {
                                    lives = 5;
                                    selected_row = selected_col = -1;
                                    error_row = error_col = -1;
                                    game_start = SDL_GetTicks();
                                    hint_ready_at = 0;
                                    snprintf(status, sizeof(status),
                                             "Puzzle reset.");
                                } else {
                                    snprintf(status, sizeof(status),
                                             "Could not reset the puzzle.");
                                }
                            }
                            break;
                        }
                    }

                    if (!clicked_button &&
                        x >= GRID_X && x < GRID_X + GRID_SIZE &&
                        y >= GRID_Y && y < GRID_Y + GRID_SIZE) {
                        selected_col = (x - GRID_X) / CELL_SIZE;
                        selected_row = (y - GRID_Y) / CELL_SIZE;
                        error_row = error_col = -1;
                        snprintf(status, sizeof(status), "Cell selected.");
                    }
                }

                else if (screen == SCREEN_WIN ||
                         screen == SCREEN_GAME_OVER) {
                    if (SDL_PointInRect(&point, &end_buttons[0].rect)) {
                        if (start_game(hooks, context, difficulty)) {
                            screen = SCREEN_GAME;
                            lives = 5;
                            selected_row = selected_col = -1;
                            error_row = error_col = -1;
                            game_start = SDL_GetTicks();
                            hint_ready_at = 0;
                            snprintf(status, sizeof(status), "New puzzle started.");
                        }
                    } else if (SDL_PointInRect(&point, &end_buttons[1].rect)) {
                        screen = SCREEN_HOME;
                    }
                }
            }

            else if (event.type == SDL_KEYDOWN) {
                SDL_Keycode key = event.key.keysym.sym;

                if (key == SDLK_ESCAPE) {
                    if (screen == SCREEN_GAME ||
                        screen == SCREEN_WIN ||
                        screen == SCREEN_GAME_OVER)
                        screen = SCREEN_HOME;
                    else
                        running = 0;
                }

                else if (screen == SCREEN_GAME) {
                    if (key == SDLK_BACKSPACE || key == SDLK_DELETE) {
                        if (selected_row >= 0 && selected_col >= 0 &&
                            !hooks->is_fixed(context, selected_row, selected_col)) {
                            hooks->set_value(context, selected_row,
                                             selected_col, 0);
                            snprintf(status, sizeof(status), "Cell cleared.");
                        }
                    } else {
                        int value = get_digit(key);

                        if (value && selected_row >= 0 && selected_col >= 0) {
                            if (hooks->is_fixed(context, selected_row,
                                                selected_col)) {
                                snprintf(status, sizeof(status),
                                         "Given numbers cannot be changed.");
                            } else if (!hooks->is_valid_move(
                                           context, selected_row,
                                           selected_col, value)) {
                                error_row = selected_row;
                                error_col = selected_col;
                                lives--;

                                snprintf(status, sizeof(status),
                                         "Invalid move. You lost one life.");

                                if (lives <= 0)
                                    screen = SCREEN_GAME_OVER;
                            } else if (hooks->set_value(
                                           context, selected_row,
                                           selected_col, value)) {
                                error_row = error_col = -1;
                                snprintf(status, sizeof(status), "Number entered.");

                                if (hooks->is_complete(context))
                                    screen = SCREEN_WIN;
                            }
                        }
                    }
                }
            }
        }

        if (screen == SCREEN_HOME) {
            draw_home(renderer, font, mouse_x, mouse_y, home_buttons);
        } else if (screen == SCREEN_GAME) {
            draw_game(renderer, font, hooks, context,
                      selected_row, selected_col, error_row, error_col,
                      lives, elapsed_seconds, hint_seconds, difficulty,
                      status, mouse_x, mouse_y, game_buttons);
        } else if (screen == SCREEN_WIN) {
            char message[150];
            snprintf(message, sizeof(message),
                     "You completed the %s puzzle in %02d:%02d!",
                     difficulty_name(difficulty),
                     elapsed_seconds / 60, elapsed_seconds % 60);
            draw_end_screen(renderer, font, "Puzzle Completed!",
                            message, mouse_x, mouse_y, end_buttons);
        } else if (screen == SCREEN_GAME_OVER) {
            draw_end_screen(renderer, font, "Game Over",
                            "You used all five lives. Try again!",
                            mouse_x, mouse_y, end_buttons);
        }

        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_CloseFont(font);
    TTF_Quit();
    SDL_Quit();

    return 0;
}
