/*
** EPITECH PROJECT, 2023
** B-CCP-400-MAR-4-1-theplazza-mathieu.bonnieu
** File description:
** plazza
*/

#pragma once

#include <iostream>
#include <ostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <queue>
#include <chrono>
#include <condition_variable>
#include <semaphore>
#include <cstdlib>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <uuid/uuid.h>
#include <stdio.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/time.h>
#include <cstring>
#include <random>
#include <ctime>
#include <fcntl.h>
#include <map>
#include <sstream>
#include  <functional>
#include "global.hpp"

namespace Plazza {

    enum PizzaType {
        REGINA = 1,
        MARGARITA = 2,
        AMERICANA = 4,
        FANTASIA = 8,
        NOPIZZA = 16
    };

    enum PizzaSize {
        S = 1,
        M = 2,
        L = 4,
        XL = 8,
        XXL = 16,
        ErrorSize = 32
    };

    enum Ingredient {
        Doe = 1,
        Tomato = 2,
        Gruyere = 4,
        Ham = 8,
        Mushrooms = 16,
        Steak = 32,
        Eggplant = 64,
        GoatCheese = 128,
        ChiefLove = 256,
        ErrorIngredient = 512
    };

    enum Error {
        Success = 0,
        Error = 84
    };
}

