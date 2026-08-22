/*
Decorator Design Pattern

The Decorator Pattern is a structural design pattern used to add new behavior or features to an object dynamically without modifying its original class.

The simplest idea is:

Wrap an object inside another object that adds extra functionality.
*/

#include <bits/stdc++.h>
using namespace std;

class Coffee {
public:
    virtual string getDescription() = 0;
    virtual int getCost() = 0;

    virtual ~Coffee() {}
};

class SimpleCoffee: public Coffee {
public:
    string getDescription() override{
        return "Simple Coffee";
    }

    int getCost() override {
        return 50;
    }
};

class CoffeeDecorator : public Coffee {
protected:
    Coffee* coffee;

public:
    CoffeeDecorator(Coffee* coffee) {
        this->coffee = coffee;
    }
};

class MilkDecorator : public CoffeeDecorator {
public:
    MilkDecorator(Coffee* coffee)
        : CoffeeDecorator(coffee) {}

    string getDescription() override {
        return coffee->getDescription() + " + Milk";
    }

    int getCost() override {
        return coffee->getCost() + 20;
    }
};

class SugarDecorator : public CoffeeDecorator {
public:
    SugarDecorator(Coffee* coffee)
        : CoffeeDecorator(coffee) {}

    string getDescription() override {
        return coffee->getDescription() + " + Sugar";
    }

    int getCost() override {
        return coffee->getCost() + 10;
    }
};

int main() {
    Coffee* coffee = new SimpleCoffee();

    coffee = new MilkDecorator(coffee);

    coffee = new SugarDecorator(coffee);

    cout << coffee->getDescription() << endl;
    cout << coffee->getCost() << endl;

    return 0;
}

// inheritance is a IS-A relationship 
// composition is a HAS-A relationship

//               Coffee
//                  ▲
//         ┌────────┴────────┐
//         │                 │
//  SimpleCoffee      CoffeeDecorator
//                          ▲
//                   ┌──────┴──────┐
//                   │             │
//             MilkDecorator  SugarDecorator