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
#include <SFML/Window/VideoMode.h>
#include <SFML/Window/Window.h>
#include <SFML/Audio.h>
#include <stddef.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

sfRenderWindow *init_game_window(game_t *game)
{
    sfVideoMode desktop_mode = sfVideoMode_getDesktopMode();
    sfVideoMode mode = game->fullscreen ? desktop_mode :
        (sfVideoMode){WINDOW_W, WINDOW_H, desktop_mode.bitsPerPixel};
    sfUint32 style = game->fullscreen ? sfFullscreen : (sfClose | sfTitlebar);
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

void init_bg_sprite(sfSprite *bg_sprite, sfTexture *bg_texture,
    sfRenderWindow *window)
{
    sfVector2u tex_size = sfTexture_getSize(bg_texture);
    sfVector2u window_size = sfRenderWindow_getSize(window);
    float scale_x = 1.0f;
    float scale_y = 1.0f;

    if (tex_size.x > 0 && tex_size.y > 0) {
        scale_x = (float)window_size.x / (float)tex_size.x;
        scale_y = (float)window_size.y / (float)tex_size.y;
    }
    sfSprite_setTexture(bg_sprite, bg_texture, sfTrue);
    sfSprite_setScale(bg_sprite, (sfVector2f){scale_x, scale_y});
}

static bool init_assets(game_t *game)
{
    game->assets.duck_texture = NULL;
    game->assets.bg_sprite = sfSprite_create();
    game->assets.duck_texture = sfTexture_createFromFile(
        "assets/textures/duck_sprite_sheet_32x.png", NULL);
    game->assets.bg_texture = sfTexture_createFromFile(
        "assets/background2.png", NULL);
    if (game->assets.duck_texture == NULL || game->assets.bg_texture == NULL ||
        game->assets.bg_sprite == NULL)
        return false;
    init_bg_sprite(game->assets.bg_sprite,
        game->assets.bg_texture, game->window);
    if (!load_sounds(&game->assets))
        return false;
    for (int i = 0; i < DUCK_FRAMES; i++) {
        game->assets.duck_frames[i] =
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
    game->window = init_game_window(game);
    game->clock = sfClock_create();
    game->fps = 0;
    game->running = (game->window != NULL && game->clock != NULL);
    game->spawn_timer = 0;
    game->fullscreen = false;
    if (!game->running) {
        cleanup_game(game);
        return false;
    }
    if (!init_assets(game)) {
        cleanup_game(game);
        return false;
    }
    for (size_t i = 0; i < DUCK_QUANTITY_LIMIT; i++)
        game->ducks[i] = empty;
    return game->running;
}

static sfVector2f get_rand_position(duck_t *duck, game_t *game)
{
    sfVector2u window_size = sfRenderWindow_getSize(game->window);
    const float scale = SPRITE_SCALE;
    const float duck_w = SPRITE_W * scale;
    const float duck_h = SPRITE_H * scale;
    float max_y = (window_size.y * 0.5) - duck_h;
    float y = 0.0f;
    float x = duck->right_spawned ? window_size.x : -duck_w;

    if (max_y > 0.0f)
        y = ((float)rand() / (float)RAND_MAX) * max_y;
    return (sfVector2f){x, y};
}

static void get_duck_curve_data(duck_t *duck, game_t *game)
{
    sfVector2u window_size = sfRenderWindow_getSize(game->window);
    float flight_time = rand_float(1.2f, 1.8f);
    float land_x = duck->right_spawned ?
        rand_float(0.0f, window_size.x * 0.5f) :
        rand_float(window_size.x * 0.5f, window_size.x);
    float land_y = window_size.y - (SPRITE_H * SPRITE_SCALE);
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
    duck->position = get_rand_position(duck, game);
    duck->acceleration = (sfVector2f){0.0f, 1200.0f};
    get_duck_curve_data(duck, game);
    duck->anim_timer = 0.0f;
    duck->hit = false;
    duck->scale = SPRITE_SCALE;
    sfSprite_setTextureRect(
        duck->sprite, game->assets.duck_frames[duck->current_frame]);
    sfSprite_setPosition(duck->sprite, duck->position);
    return true;
}
