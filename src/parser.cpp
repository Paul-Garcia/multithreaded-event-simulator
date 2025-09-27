/*
** EPITECH PROJECT, 2022
** B-CCP-400-MAR-4-1-theplazza-mathieu.bonnieu
** File description:
** parser.cpp
*/

#include "parser.hpp"

bool mots_egaux(const std::string& mot1, const std::string& mot2) {
    if (mot1.length() != mot2.length()) {
        return false;
    }
    std::string mot1Minuscules = mot1;
    std::string mot2Minuscules = mot2;
    std::transform(mot1.begin(), mot1.end(), mot1Minuscules.begin(), ::tolower);
    std::transform(mot2.begin(), mot2.end(), mot2Minuscules.begin(), ::tolower);
    return (mot1Minuscules == mot2Minuscules);
}

bool check_pizza(std::string type)
{
    try {
        if (mots_egaux(type, "MARGARITA") == false && mots_egaux(type, "AMERICANA") == false
        && mots_egaux(type, "FANTASIA") == false && mots_egaux(type, "REGINA") == false) {
            throw std::runtime_error("invalid type");
        }
    } catch (const std::exception& e) {
        std::cout << "Erreur : " << e.what() << std::endl;
        return false;
    }
    return true;
}

bool check_size(std::string size)
{
    try {
        if (size != "S" && size != "M" && size != "L" && size != "XL" && size != "XXL") {
            throw std::runtime_error("invalid size");
        }
    } catch (const std::exception& e) {
        std::cout << "Erreur : " << e.what() << std::endl;
        return false;
    }
    return true;
}

bool check_nombre(std::string nb)
{
    if (atoi(nb.substr(1, nb.length() - 2).c_str()) < 0 || atoi(nb.substr(1, nb.length() - 2).c_str()) > 2147483147)
        return false;
    return true;
}

std::vector<std::vector<int>> check_commande(std::string line)
{
    std::string copie = line;
    std::vector<std::string> liste;
    std::stringstream ss(line);
    std::string mot;
    std::string nb;
    std::vector<std::vector<int>> pizz_list;
    std::vector<int> pizz;
    while (ss >> mot) {
        liste.push_back(mot);
    }
    size_t i = 0;
    while (i < liste.size() && check_pizza(liste[i]) && check_size(liste[i+1]) && check_nombre(liste[i+2])) {
        i += 3;
    }
    if (i < liste.size()) {
        std::cout << "enter a valid order" << std::endl;
    } else {
        i = 0;
        while (i < liste.size()) {
            if(liste[i+2].back() == ';') {
                nb = liste[i+2].substr(1, liste[i+2].length() - 2);
            } else {
                nb = liste[i+2].substr(1);
            }
            int type;
            int size;
            if(mots_egaux("americana", liste[i])) type = Plazza::PizzaType::AMERICANA;
            if(mots_egaux("regina", liste[i])) type = Plazza::PizzaType::REGINA;
            if(mots_egaux("fantasia", liste[i])) type = Plazza::PizzaType::FANTASIA;
            if(mots_egaux("MARGARITA", liste[i])) type = Plazza::PizzaType::MARGARITA;

            if(mots_egaux("L", liste[i+1])) size = Plazza::PizzaSize::L;
            if(mots_egaux("M", liste[i+1])) size = Plazza::PizzaSize::M;
            if(mots_egaux("S", liste[i+1])) size = Plazza::PizzaSize::S;
            if(mots_egaux("XL", liste[i+1])) size = Plazza::PizzaSize::XL;
            if(mots_egaux("XXL", liste[i+1])) size = Plazza::PizzaSize::XXL;



            pizz.push_back(type);
            pizz.push_back(size);
            pizz.push_back(atoi(nb.c_str()));
            // std::cout << nb << " " << liste[i] << " de taille " << liste[i+1] << std::endl;
            i += 3;
            pizz_list.push_back(pizz);
            pizz.clear();
        }
    }
    return pizz_list;
}