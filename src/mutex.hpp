/*
** EPITECH PROJECT, 2022
** B-CCP-400-MAR-4-1-theplazza-mathieu.bonnieu
** File description:
** frigo.cpp
*/

#include "plazza.hpp"
class mutex {
    private:
        std::mutex _mtx;
    public:
        ~mutex(){}
        mutex(){}
        void lock() {
             _mtx.lock();
        }
        void unlock(){
             _mtx.unlock();
        }
        void trylock(){
             _mtx.try_lock();
        }
};
