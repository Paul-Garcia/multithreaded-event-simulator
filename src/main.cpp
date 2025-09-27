/*
** EPITECH PROJECT, 2023
** B-CCP-400-MAR-4-1-theplazza-mathieu.bonnieu
** File description:
** main.cpp
*/

#include "plazza.hpp"
#include "reception.cpp"


int main(int ac, char **av)
{
    std::srand(static_cast<unsigned int>(std::time(0)));
    PORT += std::rand() % 1000;
    sockets_rec reception(atoi(av[1]), atoi(av[2]), atoi(av[3]));

    reception.start_rec();
}
