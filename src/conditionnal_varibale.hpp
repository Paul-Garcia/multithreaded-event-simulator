/*
** EPITECH PROJECT, 2022
** B-CCP-400-MAR-4-1-theplazza-mathieu.bonnieu
** File description:
** frigo.cpp
*/

#include "plazza.hpp"

class contionnal_variable {
    private:
        std::mutex _mtx;
        std::condition_variable _cv;
    public:
        ~contionnal_variable(){}
        contionnal_variable(){}
        void wait() {
          std::unique_lock<std::mutex> lock(_mtx);
          _cv.wait(lock);
        }
        void notify_all(){
          _cv.notify_all();
        }
        void notify_one(){
          _cv.notify_one();
        }
};

//regina XL x6
//Americana S x12