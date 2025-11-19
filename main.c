/*
** EPITECH PROJECT, 2025
** main.c
** File description:
** main file for the my_hunter project, with main game loop
*/

#include <SFML/Graphics.h>
#include <SFML/Window.h>
#include <SFML/Audio.h>
#include "include/my_hunter.h"

int main(void)
{
    game_t game = {0};
    bool exit_code;

    if (!init_game(&game))
        return 84;
    exit_code = game_loop(&game);
    cleanup_game(&game);
    if (!exit_code)
    return exit_code == 0 ? 0 : 84;
}
