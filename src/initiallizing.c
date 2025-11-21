/*
** EPITECH PROJECT, 2025
** initiallizing.c
** File description:
** functions necessary to initiallize game's structures
*/

#include "../include/my_hunter.h"
#include "../include/my.h"
#include <SFML/Audio/Sound.h>
#include <SFML/Audio/SoundBuffer.h>
#include <SFML/Config.h>
#include <SFML/Graphics.h>
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Texture.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Vector2.h>
#include <SFML/Window.h>
#include <SFML/Window/Window.h>
#include <SFML/Audio.h>
#include <stddef.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

sfRenderWindow *init_game_window(void)
{
    sfVideoMode mode = {WINDOW_W, WINDOW_H, 32};
    sfUint32 style = { sfClose | sfTitlebar };
    sfContextSettings settings = {0};
    sfRenderWindow *window;

    settings.sRgbCapable = sfTrue;
    window = sfRenderWindow_create(mode, WINDOW_TITLE, style, &settings);
    if (window != NULL)
        sfRenderWindow_setFramerateLimit(window, FPS_LIMIT);
    return window;
}

static bool load_sounds(assets_t *assets)
{
    assets->duck_texture = NULL;
    assets->duck_texture = sfTexture_createFromFile(
    assets->sound_buf = sfSoundBuffer_createFromFile(
        "assets/sounds/duck-toy-sound.wav");
    if (!assets->sound_buf) {
        return false;
    }
    assets->duck_hit_sound = sfSound_create();
    if (!assets->duck_hit_sound) {
        sfSoundBuffer_destroy(assets->sound_buf);
        return false;
    }
    sfSound_setBuffer(assets->duck_hit_sound, assets->sound_buf);
    return true;
}
        "assets/textures/duck_sprite_sheet_32x.png", NULL);
    assets->background_texture = sfTexture_createFromFile(
        "assets/background2.png", NULL);
    if (assets->duck_texture == NULL || assets->background_texture == NULL) {
        if (assets->duck_texture)
            sfTexture_destroy(assets->duck_texture);
        if (assets->background_texture)
            sfTexture_destroy(assets->background_texture);
    if (!load_sounds(&game->assets))
        return false;
    }
    for (int i = 0; i < DUCK_FRAMES; i++) {
        assets->duck_frames[i] =
            (sfIntRect){i * SPRITE_W, 0, SPRITE_W, SPRITE_H};
    }
    return true;
}

bool init_game(game_t *game)
{
    duck_t empty = {0};

    if (game == NULL)
        return false;
    srand((unsigned)time(NULL));
    game->window = init_game_window();
    game->clock = sfClock_create();
    game->fps = 0;
    game->running = (game->window != NULL && game->clock != NULL);
    game->spawn_timer = 0;
    if (!game->running) {
        cleanup_game(game);
        return false;
    }
    if (!init_assets(&game->assets)) {
        cleanup_game(game);
        return false;
    }
    for (size_t i = 0; i < DUCK_QUANTITY_LIMIT; i++)
        game->ducks[i] = empty;
    return game->running;
}

void cleanup_game(game_t *game)
{
    if (game == NULL)
        return;
    for (size_t i = 0; i < DUCK_QUANTITY_LIMIT; i++) {
        if (game->ducks[i].sprite != NULL) {
            sfSprite_destroy(game->ducks[i].sprite);
            game->ducks[i].sprite = NULL;
        }
    }
    if (game->assets.duck_texture != NULL)
        sfTexture_destroy(game->assets.duck_texture);
    if (game->clock != NULL)
        sfClock_destroy(game->clock);
    if (game->window != NULL)
        sfRenderWindow_destroy(game->window);
}

static sfVector2f get_rand_position(duck_t *duck)
{
    const float scale = SPRITE_SCALE;
    const float duck_w = SPRITE_W * scale;
    const float duck_h = SPRITE_H * scale;
    float max_y = (WINDOW_H * 0.5) - duck_h;
    float y = 0.0f;
    float x = duck->right_spawned ? WINDOW_W : -duck_w;

    if (max_y > 0.0f)
        y = ((float)rand() / (float)RAND_MAX) * max_y;
    return (sfVector2f){x, y};
}

static void get_duck_curve_data(duck_t *duck)
{
    float flight_time = rand_float(1.2f, 1.8f);
    float land_x = duck->right_spawned ?
        rand_float(0.0f, WINDOW_W * 0.5f) :
        rand_float(WINDOW_W * 0.5f, WINDOW_W);
    float land_y = WINDOW_H - (SPRITE_H * SPRITE_SCALE);
    float vel_x = (land_x - duck->position.x) / flight_time;

    duck->velocity.x = vel_x;
    duck->velocity.y =
        (land_y - duck->position.y - 0.5f * duck->acceleration.y *
        flight_time * flight_time) / flight_time;
}

bool init_duck(game_t *game, duck_t *duck, int start_frame)
{
    if (game == NULL || duck == NULL)
        return false;
    duck->sprite = sfSprite_create();
    if (duck->sprite == NULL)
        return false;
    sfSprite_setTexture(duck->sprite, game->assets.duck_texture, sfTrue);
    sfSprite_setScale(duck->sprite, (sfVector2f){SPRITE_SCALE, SPRITE_SCALE});
    duck->current_frame = start_frame;
    duck->alive = true;
    duck->right_spawned = rand_bool();
    duck->position = get_rand_position(duck);
    duck->acceleration = (sfVector2f){0.0f, 1200.0f};
    get_duck_curve_data(duck);
    duck->anim_timer = 0.0f;
    sfSprite_setTextureRect(
        duck->sprite, game->assets.duck_frames[duck->current_frame]);
    sfSprite_setPosition(duck->sprite, duck->position);
    return true;
}
