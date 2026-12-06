#include <iostream>
#include "Dish.h"

Dish::Dish(int ownerid, double ownerprice, int ownercalories, bool ownervegeterian):
    id(ownerid > 0 ? ownerid : 1),
    price(ownerprice > 0 ? ownerprice : 0.0),
    calories((ownercalories > 0 && ownercalories < 3000) ? ownercalories : 0),
    vegeterian(ownervegeterian)
{
    std::cout << "Dish: full constructor - " << "Id: " << id << ", " << "Price: " << price << ", " << "Calories: " << calories << ", " "Vegeterian: " << vegeterian << std::endl;
}

bool Dish::operator==(const Dish& rhs) const {
    return id == rhs.id && price == rhs.price && calories == rhs.calories && vegeterian == rhs.vegeterian;
}

bool Dish::operator!=(const Dish& rhs) const {
    return !(*this == rhs);
}

bool Dish::operator<(const Dish& rhs) const {
    return price < rhs.price;
}

Dish& Dish::operator++() {
    price += 1.0;
    return *this;
}

Dish Dish::operator++(int) {
    Dish old{ *this };
    ++(*this);
    return old;
}

std::ostream& operator<<(std::ostream& os, const Dish& obj) {
    os << "Id: " << obj.id << ", " << "Price: " << obj.price << ", " << "Calories: " << obj.calories << ", " "Vegeterian: " << obj.vegeterian;
    return os;
}

Dish::~Dish() {
    std::cout << "Dish: " << id << std::endl;
}

int Dish::getid() const { return id; }
double Dish::getprice() const { return price; }
int Dish::getcalories() const { return calories; }
bool Dish::getvegeterian() const { return vegeterian; }

void Dish::setprice(double ownerprice) {
    if (ownerprice > 0) {
        price = ownerprice;
    }
}

bool Dish::hasSameId(const Dish& other) const {
    return id == other.id;
}

void Dish::print() const {
    std::cout << "Id: " << id << ", " << "Price: " << price << ", " << "Calories: " << calories << ", " "Vegeterian: " << vegeterian << std::endl;
}