/*
** EPITECH PROJECT, 2025
** sprites.c
** File description:
** functions to handle sprites
*/

#include "../include/my_hunter.h"
#include <SFML/Audio/Sound.h>
#include <SFML/Audio/SoundBuffer.h>
#include <SFML/Graphics/Rect.h>
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/System/Vector2.h>
#include <SFML/Audio.h>
#include <stdio.h>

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

static void animate_duck(duck_t *duck)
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

static void animate_duck_hit(duck_t *duck, float animation_interval)
{
    float duck_w;
    float duck_h;

    if (duck->anim_timer < animation_interval)
        return;
    if (duck->scale == 0.5f) {
        duck->alive = false;
        return;
    }
    duck->acceleration.x = 0.0f;
    duck->acceleration.y = 0.0f;
    duck->velocity = (sfVector2f){0.0f, 0.0f};
    duck->scale /= 2;
    duck_w = SPRITE_W / duck->scale;
    duck_h = SPRITE_H / duck->scale;
    duck->position.x += duck_w / 2;
    duck->position.y -= duck_h / 2;
    sfSprite_setScale(duck->sprite, (sfVector2f){duck->scale, duck->scale});
}

static bool out_of_bounds(duck_t *duck, game_t *game)
{
    sfVector2u window_size = sfRenderWindow_getSize(game->window);
    const float w = SPRITE_W * SPRITE_SCALE;
    const float h = SPRITE_H * SPRITE_SCALE;
    float x = duck->position.x;
    float y = duck->position.y;

    return (x > window_size.x + w || x < -w || y > window_size.y + h || y < -h);
}

static void apply_duck_movement(duck_t *duck, float delta)
{
    duck->velocity.x += duck->acceleration.x * delta;
    duck->velocity.y += duck->acceleration.y * delta;
    duck->position.x += duck->velocity.x * delta;
    duck->position.y += duck->velocity.y * delta;
    sfSprite_setPosition(duck->sprite, duck->position);
}

static void duck_update(game_t *game, duck_t *duck, float delta)
{
    float animation_interval = 0.08f;

    if (!duck->alive || out_of_bounds(duck, game)) {
        duck->alive = false;
        sfSprite_destroy(duck->sprite);
        duck->sprite = NULL;
        return;
    }
    duck->anim_timer += delta;
    if (duck->hit) {
        animate_duck_hit(duck, animation_interval);
    }
    if (duck->anim_timer >= animation_interval) {
        duck->anim_timer -= animation_interval;
        animate_duck(duck);
    }
    apply_duck_movement(duck, delta);
    sfRenderWindow_drawSprite(game->window, duck->sprite, NULL);
}

void sprites_update(game_t *game, float delta)
{
    duck_t *duck;

    for (size_t i = 0; i < DUCK_QUANTITY_LIMIT; i++) {
        duck = &game->ducks[i];
        if (duck->sprite != NULL)
            duck_update(game, duck, delta);
    }
}

void update_sprite_hit_state(game_t *game, float mouse_x, float mouse_y)
{
    duck_t *duck;
    sfFloatRect box;

    for (size_t i = 0; i < DUCK_QUANTITY_LIMIT; i++) {
        duck = &game->ducks[i];
        if (!duck->alive)
            continue;
        box = sfSprite_getGlobalBounds(duck->sprite);
        if (sfFloatRect_contains(&box, mouse_x, mouse_y)) {
            sfSound_play(game->assets.duck_hit_sound);
            duck->hit = true;
        }
    }
}
