/*
** EPITECH PROJECT, 2025
** game_loop.c
** File description:
** main game loop
*/

#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Clock.h>
#include <stdbool.h>
#include <SFML/System/Vector2.h>
#include "../include/my_hunter.h"
#include "../include/my.h"
#include <stdio.h>

static void handle_window_events(game_t *game)
{
    while (sfRenderWindow_pollEvent(game->window, &game->event)) {
        if (game->event.type == sfEvtClosed ||
            (game->event.type == sfEvtKeyPressed &&
                game->event.key.code == sfKeyEscape))
            game->running = false;
    }
}

static bool initial_duck(game_t *game)
{
    duck_spawn_result_t spawn = spawn_duck(game, 0);

    if (spawn.status == DUCK_SPAWN_ERROR)
        return false;
    return true;
}

static bool game_update(game_t *game, sfTime *dt, sfSprite *bg_sprite)
{
    float delta;

    *dt = sfClock_restart(game->clock);
    delta = dt->microseconds / 1000000.0f;
    game->spawn_timer += delta;
    sfRenderWindow_drawSprite(game->window, bg_sprite, NULL);
    if (game->spawn_timer >= 2.0f) {
        game->spawn_timer -= 2.0f;
        spawn_duck(game, rand_int(0, DUCK_FRAMES));
    }
    sprites_update(game, delta);
    return true;
}

bool game_loop(game_t *game)
{
    sfSprite *bg_sprite = sfSprite_create();
    sfTime dt;

    init_bg_sprite(bg_sprite, game->assets.background_texture);
    if (game == NULL)
        return false;
    if (!initial_duck(game))
        return false;
    while (game->running) {
        handle_window_events(game);
        sfRenderWindow_clear(game->window, sfBlack);
        if (!game_update(game, &dt, bg_sprite)) {
            game->running = false;
            return false;
        }
        sfRenderWindow_display(game->window);
    }
    sfSprite_destroy(bg_sprite);
    return true;
}
