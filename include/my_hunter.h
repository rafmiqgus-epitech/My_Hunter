/*
** EPITECH PROJECT, 2025
** my_hunter.h
** File description:
** main header file for the my_hunter project
*/

#ifndef MY_HUNTER_H_
    #define MY_HUNTER_H_
    #define WINDOW_W 1920
    #define WINDOW_H 1080
    #define BACKGROUND_W 384
    #define BACKGROUND_H 216
    #define WINDOW_TITLE "My Hunter"
    #define FPS_LIMIT 60
    #define SPRITE_W 32
    #define SPRITE_H 32
    #define DUCK_FRAMES 8
    #define DUCK_QUANTITY_LIMIT 4
    #define SPRITE_SCALE 4.0f

    #include <SFML/Graphics.h>
    #include <stdbool.h>

typedef struct assets {
    sfTexture *duck_texture;
    sfIntRect duck_frames[DUCK_FRAMES];
    sfTexture *background_texture;
} assets_t;

typedef struct duck {
    sfSprite *sprite;
    sfVector2f position;
    sfVector2f velocity;
    sfVector2f acceleration;
    int current_frame;
    float anim_timer;
    bool right_spawned;
    bool alive;
} duck_t;

typedef struct game {
    sfRenderWindow *window;
    sfClock *clock;
    sfEvent event;
    bool running;
    float fps;
    assets_t assets;
    duck_t ducks[DUCK_QUANTITY_LIMIT];
    float spawn_timer;
} game_t;

typedef enum duck_spawn_status {
    DUCK_SPAWN_OK,
    DUCK_SPAWN_NO_SLOT,
    DUCK_SPAWN_ERROR
} duck_spawn_status_t;

typedef struct duck_spawn_result {
    duck_spawn_status_t status;
    union {
        int slot_index;
        char *err_msg;
    } info;
} duck_spawn_result_t;

sfRenderWindow *init_game_window(void);
bool init_game(game_t *game);
bool game_loop(game_t *game);
void sprites_update(game_t *game, float delta);
void cleanup_game(game_t *game);
bool init_duck(game_t *game, duck_t *duck, int start_frame);
duck_spawn_result_t spawn_duck(game_t *game, int start_frame);
void init_bg_sprite(sfSprite *bg_sprite, sfTexture *bg_texture);

#endif
