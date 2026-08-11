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