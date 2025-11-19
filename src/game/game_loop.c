/*
** EPITECH PROJECT, 2025
** game_loop.c
** File description:
** main game loop
*/

#include <stdbool.h>
#include "../../include/my_hunter.h"

bool game_loop(game_t *game)
{
    while (game->running) {
        while (sfRenderWindow_pollEvent(game->window, &game->event)) {
            if (game->event.type == sfEvtClosed ||
                (game->event.type == sfEvtKeyPressed &&
                game->event.key.code == sfKeyEscape))
                game->running = false;
        }
        if (!game_update(game)) {
            game->running = false;
            return false;
        }
        sfRenderWindow_clear(game->window, sfBlack);
        for (int i = 0; i < DUCK_QUANTITY_LIMIT; i++) {
            duck_t *duck = &game->ducks[i];

            if (duck->alive && duck->sprite != NULL)
                sfRenderWindow_drawSprite(game->window, duck->sprite, NULL);
        }
        sfRenderWindow_display(game->window);
    }
    return true;
}
