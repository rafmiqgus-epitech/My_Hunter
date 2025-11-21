/*
** EPITECH PROJECT, 2025
** cleaning.c
** File description:
** cleaning functions
*/

#include "../include/my_hunter.h"
#include <SFML/Window.h>
#include <SFML/Graphics.h>

void cleanup_assets(assets_t *assets)
{
    if (assets == NULL)
        return;
    if (assets->bg_sprite) {
        sfSprite_destroy(assets->bg_sprite);
        assets->bg_sprite = NULL;
    }
    if (assets->duck_texture) {
        sfTexture_destroy(assets->duck_texture);
        assets->duck_texture = NULL;
    }
    if (assets->bg_texture) {
        sfTexture_destroy(assets->bg_texture);
        assets->bg_texture = NULL;
    }
    if (assets->duck_hit_sound) {
        sfSound_destroy(assets->duck_hit_sound);
        assets->duck_hit_sound = NULL;
    }
    if (assets->sound_buf) {
        sfSoundBuffer_destroy(assets->sound_buf);
        assets->sound_buf = NULL;
    }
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
    cleanup_assets(&game->assets);
    if (game->clock != NULL)
        sfClock_destroy(game->clock);
    if (game->window != NULL)
        sfRenderWindow_destroy(game->window);
}
