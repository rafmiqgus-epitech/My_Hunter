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
#include <SFML/Window/Event.h>
#include <SFML/Window/Window.h>
#include <stdbool.h>
#include <SFML/System/Vector2.h>
#include "../include/my_hunter.h"
#include "../include/my.h"
#include <stdio.h>

static void handle_window_events(game_t *game)
{
    if (game->event.type == sfEvtClosed ||
        (game->event.type == sfEvtKeyPressed &&
            game->event.key.code == sfKeyEscape))
        game->running = false;
}

static void handle_mouse_events(game_t *game)
{
    float mouse_x;
    float mouse_y;

    if (game->event.type == sfEvtMouseButtonPressed) {
        mouse_x = game->event.mouseButton.x;
        mouse_y = game->event.mouseButton.y;
        update_sprite_hit_state(game, mouse_x, mouse_y);
    }
}

static void handle_key_events(game_t *game)
{
    if (game->event.type == sfEvtKeyPressed &&
        game->event.key.code == sfKeyF11) {
        game->fullscreen = !game->fullscreen;
        sfRenderWindow_destroy(game->window);
        game->window = init_game_window(game);
        if (game->window == NULL) {
            game->running = false;
            return;
        }
        if (game->assets.bg_sprite)
            sfSprite_destroy(game->assets.bg_sprite);
        game->assets.bg_sprite = sfSprite_create();
        if (game->assets.bg_sprite == NULL) {
            game->running = false;
            return;
        }
        init_bg_sprite(game->assets.bg_sprite,
            game->assets.bg_texture, game->window);
    }
}

static void handle_events(game_t *game)
{
    while (sfRenderWindow_pollEvent(game->window, &game->event)) {
        handle_window_events(game);
        handle_key_events(game);
        handle_mouse_events(game);
    }
}

static bool game_update(game_t *game, sfTime *dt)
{
    float delta;

    *dt = sfClock_restart(game->clock);
    delta = dt->microseconds / 1000000.0f;
    game->spawn_timer += delta;
    sfRenderWindow_drawSprite(game->window, game->assets.bg_sprite, NULL);
    if (game->spawn_timer >= 2.0f) {
        game->spawn_timer -= 2.0f;
        spawn_duck(game, rand_int(0, DUCK_FRAMES));
    }
    sprites_update(game, delta);
    return true;
}

bool game_loop(game_t *game)
{
    sfTime dt;

    if (game == NULL)
        return false;
    while (game->running && sfRenderWindow_isOpen(game->window)) {
        handle_events(game);
        handle_window_events(game);
        sfRenderWindow_clear(game->window, sfBlack);
        if (!game_update(game, &dt)) {
            game->running = false;
            return false;
        }
        sfRenderWindow_display(game->window);
    }
    if (sfRenderWindow_isOpen(game->window))
        sfRenderWindow_close(game->window);
    return true;
}
