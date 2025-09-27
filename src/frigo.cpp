/*
** EPITECH PROJECT, 2022
** B-CCP-400-MAR-4-1-theplazza-mathieu.bonnieu
** File description:
** frigo.cpp
*/

#include "plazza.hpp"
#include "pizza.hpp"

class frigo {
    private:
        std::map<std::string, int> ingredient;
        std::mutex mtx;
    public:
        frigo() {
            ingredient["eggplant"] = 5;
            ingredient["dough"] = 5;
            ingredient["tomato"] = 5;
            ingredient["gruyere"] = 5;
            ingredient["steak"] = 5;
            ingredient["goat_cheese"] = 5;
            ingredient["mushroom"] = 5;
            ingredient["ham"] = 5;
            ingredient["chief_love"] = 5;
        }
        void add_all() {
            std::mutex mtx;
            mtx.lock();
            for (auto& pair : ingredient) {
                pair.second += 1;
            }
            mtx.unlock();
        }
        std::map<std::string, int> get_list_ing() {
            return ingredient;
        }

        bool is_cookable(pizza::IPizza *tempo) {
            std::map<std::string, int> liste = tempo->get_ingredient();
            for (auto& pair1 : liste) {
                for (auto& pair : ingredient) {
                    if (pair.first == pair1.first) {
                        if (pair.second < 1)
                            return false;
                    }
                }
            }
            return true;
        }
        void do_pizza(pizza::IPizza *tempo, int mult, std::chrono::steady_clock::time_point *kit_time)
        {
            std::map<std::string, int> liste = tempo->get_ingredient();
            int type = tempo->get_name();
            int psize = tempo->get_size();
            mtx.lock();
            for (auto& pair1 : liste) {
                for (auto& pair : ingredient) {
                    if (pair.first == pair1.first) {
                        pair.second -= 1;
                    }
                }
            }
            mtx.unlock();
            std::chrono::steady_clock::time_point startCook = std::chrono::steady_clock::now();
            std::chrono::steady_clock::time_point currentTime = std::chrono::steady_clock::now();
            while(std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - startCook).count() < (tempo->get_baked() * mult) * 1000) {
                currentTime = std::chrono::steady_clock::now();
                *kit_time = std::chrono::steady_clock::now();
            }
            std::string pizza_type;
            std::string pizza_size;
            pizza_type = (type == 1) ? "regina" : (type == 2) ? "margarita" : (type == 4) ? "americana" : "fantasia";
            pizza_size = (psize == 1) ? "S" : (psize == 2) ? "M" : (psize == 4) ? "L" : (psize == 8) ? "XL" : "XXL";
            std::cout << "\nvoila la pizza "<< pizza_type << " " << pizza_size << std::endl;
        }

};
