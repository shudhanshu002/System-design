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

class Subject {
public:
    virtual void addObserver(Observer* observer) = 0;
    virtual void removeObserver(Observer* observer) = 0;
    virtual void notifyObservers() = 0;
    virtual ~Subject() {}
};

class WeatherStation : public Subject {
private:
    vector<Observer*> observers;
    float temperature = 0.0f;

public:
    void addObserver(Observer* observer) override {
        if (observer != nullptr) {
            observers.push_back(observer);
        }
    }

    void removeObserver(Observer* observer) override {
        for (auto it = observers.begin(); it != observers.end(); ++it) {
            if (*it == observer) {
                observers.erase(it);
                break;
            }
        }
    }

    void setTemperature(float newTemperature) {
        temperature = newTemperature;
        notifyObservers();
    }

    void notifyObservers() override {
        for (Observer* observer : observers) {
            observer->update(temperature);
        }
    }
};

int main() {
    WeatherStation station;
    PhoneDisplay phone;
    TVDisplay tv;

    station.addObserver(&phone);
    station.addObserver(&tv);

    cout << "First update:\n";
    station.setTemperature(25.5f);

    cout << "\nAfter removing TV:\n";
    station.removeObserver(&tv);
    station.setTemperature(30.0f);

    return 0;
}