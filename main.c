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
#include "include/my.h"
#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>

bool print_banner(void)
{
    char buf[4096];
    FILE *file = fopen("assets/game_description.txt", "r");
    size_t nread;

    if (!file)
        return false;
    nread = fread(buf, 1, sizeof(buf), file);
    while (nread > 0) {
        if (write(1, buf, nread) != (ssize_t)nread) {
            fclose(file);
            return false;
        }
        nread = fread(buf, 1, sizeof(buf), file);
    }
    fclose(file);
    return true;
}

static bool parse_argument(int argc, char **argv)
{
    if (argc > 2) {
        print_error("You must provide maximum 1 argument. Exiting...");
        return false;
    }
    if ((argc == 2 && my_strcmp(argv[1], "-h") != 0)) {
        print_error("Please provide a valid argument [ -h ]. Exiting...");
        return false;
    }
    return true;
}

int main(int argc, char **argv)
{
    game_t game = {0};
    bool exit_code;

    if (!parse_argument(argc, argv))
        return 84;
    if ((argc == 2 && my_strcmp(argv[1], "-h") == 0)) {
        if (!print_banner())
            return 84;
        return 0;
    }
    if (!init_game(&game)) {
        cleanup_game(&game);
        return 84;
    }
    exit_code = game_loop(&game);
    cleanup_game(&game);
    if (!exit_code)
        return exit_code == 0 ? 0 : 84;
}
