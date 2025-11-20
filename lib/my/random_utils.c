/*
** EPITECH PROJECT, 2025
** random_utils.c
** File description:
** random generators
*/

#include <stdlib.h>

int rand_int(int min, int max)
{
    return min + rand() % (max - min + 1);
}
