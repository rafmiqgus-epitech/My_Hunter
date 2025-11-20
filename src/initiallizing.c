/*
** EPITECH PROJECT, 2025
** initiallizing.c
** File description:
** functions necessary to initiallize game's structures
*/

#include <SFML/Config.h>
#include <SFML/Graphics.h>
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Texture.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Vector2.h>
#include <SFML/Window.h>
#include <SFML/Window/Window.h>
#include <stddef.h>
#include "../include/my_hunter.h"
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

static bool init_assets(assets_t *assets)
{
    assets->duck_texture = NULL;
    assets->duck_texture = sfTexture_createFromFile(
        "assets/textures/duck_sprite_sheet.png", NULL);
    assets->background_texture = sfTexture_createFromFile(
        "assets/background2.png", NULL);
    if (assets->duck_texture == NULL || assets->background_texture == NULL) {
        if (assets->duck_texture)
            sfTexture_destroy(assets->duck_texture);
        if (assets->background_texture)
            sfTexture_destroy(assets->background_texture);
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

static sfVector2f get_rand_position(void)
{
    const float scale = SPRITE_SCALE;
    const float duck_w = SPRITE_W * scale;
    const float duck_h = SPRITE_H * scale;
    float max_y = WINDOW_H - duck_h;
    float y = 0.0f;

    if (max_y > 0.0f)
        y = ((float)rand() / (float)RAND_MAX) * max_y;
    printf("x : %f, y : %f", -duck_w, y);
    return (sfVector2f){-duck_w, y};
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
    duck->position = get_rand_position();
    duck->velocity = (sfVector2f){200.0f, 0.0f};
    duck->anim_timer = 0.0f;
    sfSprite_setTextureRect(
        duck->sprite, game->assets.duck_frames[duck->current_frame]);
    sfSprite_setPosition(duck->sprite, duck->position);
    return true;
}
