/*
** EPITECH PROJECT, 2025
** sprites.c
** File description:
** functions to handle sprites
*/

#include "../include/my_hunter.h"
#include <SFML/System/Vector2.h>

static int find_free_duck_slot(game_t *game)
{
    for (int i = 0; i < DUCK_QUANTITY_LIMIT; i++) {
        if (!game->ducks[i].alive)
            return i;
    }
    return -1;
}

duck_spawn_result_t spawn_duck(game_t *game, sfVector2f *position,
    int start_frame)
{
    duck_spawn_result_t result = { .status = DUCK_SPAWN_OK,
        .info.slot_index = 0};
    int free_slot = find_free_duck_slot(game);

    if (free_slot == -1) {
        result.status = DUCK_SPAWN_NO_SLOT;
        result.info.slot_index = -1;
        return result;
    }
    if (!init_duck(game, &game->ducks[free_slot], position, start_frame)) {
        result.status = DUCK_SPAWN_ERROR;
        result.info.err_msg = "Sprite allocation failed";
        return result;
    }
    result.info.slot_index = free_slot;
    return result;
}

void sprite_update(game_t *game)
{
    duck_t *duck;

    for (size_t i = 0; i < DUCK_QUANTITY_LIMIT; i++) {
        duck = &game->ducks[i];
        if (duck->alive && duck->sprite != NULL)
            sfRenderWindow_drawSprite(game->window, duck->sprite, NULL);
    }
}
