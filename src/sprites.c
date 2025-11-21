/*
** EPITECH PROJECT, 2025
** sprites.c
** File description:
** functions to handle sprites
*/

#include "../include/my_hunter.h"
#include <SFML/Graphics/Sprite.h>
#include <SFML/System/Vector2.h>

static int find_free_duck_slot(game_t *game)
{
    for (int i = 0; i < DUCK_QUANTITY_LIMIT; i++) {
        if (game->ducks[i].sprite == NULL)
            return i;
    }
    return -1;
}

duck_spawn_result_t spawn_duck(game_t *game, int start_frame)
{
    duck_spawn_result_t result = {.status = DUCK_SPAWN_OK,
        .info.slot_index = 0};
    int free_slot = find_free_duck_slot(game);

    if (free_slot == -1) {
        result.status = DUCK_SPAWN_NO_SLOT;
        result.info.slot_index = -1;
        return result;
    }
    if (!init_duck(game, &game->ducks[free_slot], start_frame)) {
        result.status = DUCK_SPAWN_ERROR;
        result.info.err_msg = "Sprite allocation failed";
        return result;
    }
    result.info.slot_index = free_slot;
    return result;
}

static void animate_frame(duck_t *duck)
{
    sfIntRect rect;

    duck->current_frame = (duck->current_frame < DUCK_FRAMES - 1) ?
        duck->current_frame + 1 : 0;
    rect.left = duck->current_frame * SPRITE_W;
    rect.top = 0;
    rect.width = SPRITE_W;
    rect.height = SPRITE_H;
    sfSprite_setTextureRect(duck->sprite, rect);
}

static bool out_of_bounds(duck_t *duck)
{
    const float w = SPRITE_W * SPRITE_SCALE;
    const float h = SPRITE_H * SPRITE_SCALE;
    float x = duck->position.x;
    float y = duck->position.y;

    return (x > WINDOW_W + w || x < -w || y > WINDOW_H + h || y < -h);
}

static void duck_update(game_t *game, duck_t *duck, float delta)
{
    float animation_interval = 0.08f;

    if (!duck->alive || out_of_bounds(duck)) {
        duck->alive = false;
        sfSprite_destroy(duck->sprite);
        duck->sprite = NULL;
        return;
    }
    duck->anim_timer += delta;
    if (duck->anim_timer >= animation_interval) {
        duck->anim_timer -= animation_interval;
        animate_frame(duck);
    }
    duck->velocity.x += duck->acceleration.x * delta;
    duck->velocity.y += duck->acceleration.y * delta;
    duck->position.x += duck->velocity.x * delta;
    duck->position.y += duck->velocity.y * delta;
    sfSprite_setPosition(duck->sprite, duck->position);
    sfRenderWindow_drawSprite(game->window, duck->sprite, NULL);
}

void sprites_update(game_t *game, float delta)
{
    duck_t *duck;

    for (size_t i = 0; i < DUCK_QUANTITY_LIMIT; i++) {
        duck = &game->ducks[i];
        if (duck->alive && duck->sprite != NULL)
            duck_update(game, duck, delta);
    }
}

void init_bg_sprite(sfSprite *bg_sprite, sfTexture *bg_texture)
{
    sfSprite_setTexture(bg_sprite, bg_texture, sfTrue);
    sfSprite_setScale(bg_sprite, (sfVector2f) {5.f, 5.f});
}
