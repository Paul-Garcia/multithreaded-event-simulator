/*
** EPITECH PROJECT, 2023
** plazzatheo
** File description:
** pizza
*/

#ifndef PIZZA_HPP_
#define PIZZA_HPP_

#include "plazza.hpp"

namespace pizza {
    class IPizza {
        public:
            virtual ~IPizza() = default;
            virtual std::map<std::string, int> get_ingredient() = 0;
            virtual int get_name() = 0;
            virtual int get_baked() = 0;
            virtual int get_size() = 0;
    };

    class APizza : virtual public IPizza {
        public:
            int _name;
            int _size;
            int _baked;
            std::map<std::string, int> list_ingredients;
            ~APizza() {
                _name = Plazza::PizzaType::NOPIZZA;
                _size = Plazza::PizzaSize::ErrorSize;
                _baked = 0;
            };
            virtual int get_name() {
                return _name;
            }
            virtual int get_baked() {
                return _baked;
            }
            virtual int get_size() {
                return _size;
            }
            virtual std::map<std::string, int> get_ingredient() {
                return list_ingredients;
            }
    };

    class Regina : virtual public APizza {
        public:
            Regina(int size) {
                _baked = 2;
                _name = Plazza::PizzaType::REGINA;
                _size = size;
                list_ingredients["dough"] = 1;
                list_ingredients["tomato"] = 1;
                list_ingredients["gruyere"] = 1;
                list_ingredients["ham"] = 1;
                list_ingredients["mushrooms"] = 1;
            };
    };
    class Margarita : virtual public APizza {
        public:
            Margarita(int size) {
                _name = Plazza::PizzaType::MARGARITA;
                _size = size;
                list_ingredients["dough"] = 1;
                list_ingredients["tomato"] = 1;
                list_ingredients["gruyere"] = 1;
                _baked = 1;
            };
    };
    class Americana : virtual public APizza {
        public:
            Americana(int size) {
                this->_name = Plazza::PizzaType::AMERICANA;
                this->_size = size;
                this->_baked = 2;
                list_ingredients["dough"] = 1;
                list_ingredients["tomato"] = 1;
                list_ingredients["gruyere"] = 1;
                list_ingredients["steak"] = 1;
            };
    };
    class Fantasia : virtual public APizza {
        public:
            Fantasia(int size) {
                this->_name = Plazza::PizzaType::FANTASIA;
                this->_size = size;
                this->_baked = 4;
                list_ingredients["dough"] = 1;
                list_ingredients["tomato"] = 1;
                list_ingredients["eggplant"] = 1;
                list_ingredients["goat_cheese"] = 1;
                list_ingredients["chief_love"] = 1;
            };
    };
}


#endif /* !PIZZA_HPP_ */