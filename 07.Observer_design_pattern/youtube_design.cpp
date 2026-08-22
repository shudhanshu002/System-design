/*
Observer Design Pattern

The Observer Pattern is a behavioral design pattern where one object (the Subject) maintains a list of dependent objects (Observers) and automatically notifies them when its state changes.

The easiest way to understand it is:

One object changes → all interested objects get notified automatically.
*/


#include <iostream>
#include <vector>

using namespace std;

class Observer {
public:
    virtual void update(float temperature) = 0;
    virtual ~Observer() {}
};

class PhoneDisplay : public Observer {
public:
    void update(float temperature) override {
        cout << "Phone: Temperature = "
             << temperature << endl;
    }
};

class TVDisplay : public Observer {
public:
    void update(float temperature) override {
        cout << "TV: Temperature = "
             << temperature << endl;
    }
};