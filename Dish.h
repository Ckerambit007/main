#ifndef DISH_H
#define DISH_H

class Dish {
private:
    int id;
    double price;
    int calories;
    bool vegeterian;
public:
    Dish(int id = 1, double price = 0.0, int calories = 0, bool vegeterian = false );
    bool operator==(const Dish& rhs) const;
    bool operator!=(const Dish& rhs) const;
    bool operator<(const Dish& rhs) const;
    Dish& operator++();
    Dish operator++(int);
    friend std::ostream& operator<<(std::ostream& os, const Dish& obj);
    // Оскільки оголошено власний деструктор, компілятор не генерує move-операції, тому std::move працює як копіювання.
    ~Dish();
    int getid() const;
    double getprice() const;
    int getcalories() const;
    bool getvegeterian() const;

    void setprice(double ownerprice);
    bool hasSameId(const Dish& other) const;

    void print() const;

};

#endif