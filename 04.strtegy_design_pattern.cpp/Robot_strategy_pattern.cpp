#include <iostream>
using namespace std;

// ---------- Walk Strategy ----------
class WalkableRobot {
public:
    virtual void walk() = 0;
    virtual ~WalkableRobot() = default;
};

class NormalWalk : public WalkableRobot {
public:
    void walk() override {
        cout << "Walking normally...\n";
    }

    ~NormalWalk() {
        cout << "NormalWalk Destroyed\n";
    }
};

class NoWalk : public WalkableRobot {
public:
    void walk() override {
        cout << "Cannot walk.\n";
    }

    ~NoWalk() {
        cout << "NoWalk Destroyed\n";
    }
};

// ---------- Talk Strategy ----------
class TalkableRobot {
public:
    virtual void talk() = 0;
    virtual ~TalkableRobot() = default;
};

class NormalTalk : public TalkableRobot {
public:
    void talk() override {
        cout << "Talking normally...\n";
    }

    ~NormalTalk() {
        cout << "NormalTalk Destroyed\n";
    }
};

class NoTalk : public TalkableRobot {
public:
    void talk() override {
        cout << "Cannot talk.\n";
    }

    ~NoTalk() {
        cout << "NoTalk Destroyed\n";
    }
};

// ---------- Fly Strategy ----------
class FlyableRobot {
public:
    virtual void fly() = 0;
    virtual ~FlyableRobot() = default;
};

class NormalFly : public FlyableRobot {
public:
    void fly() override {
        cout << "Flying normally...\n";
    }

    ~NormalFly() {
        cout << "NormalFly Destroyed\n";
    }
};

class NoFly : public FlyableRobot {
public:
    void fly() override {
        cout << "Cannot fly.\n";
    }

    ~NoFly() {
        cout << "NoFly Destroyed\n";
    }
};

// ---------- Robot ----------
class Robot {
protected:
    WalkableRobot* walkBehavior;
    TalkableRobot* talkBehavior;
    FlyableRobot* flyBehavior;

public:
    Robot(
        WalkableRobot* w,
        TalkableRobot* t,
        FlyableRobot* f
    ) : walkBehavior(w),
        talkBehavior(t),
        flyBehavior(f) {}

    void walk() {
        walkBehavior->walk();
    }

    void talk() {
        talkBehavior->talk();
    }

    void fly() {
        flyBehavior->fly();
    }

    virtual void projection() = 0;

    virtual ~Robot() {
        delete walkBehavior;
        delete talkBehavior;
        delete flyBehavior;

        cout << "Robot Destroyed\n";
    }
};

// ---------- Companion Robot ----------
class CompanionRobot : public Robot {
public:
    CompanionRobot(
        WalkableRobot* w,
        TalkableRobot* t,
        FlyableRobot* f
    ) : Robot(w, t, f) {}

    void projection() override {
        cout << "Displaying friendly companion features...\n";
    }

    ~CompanionRobot() {
        cout << "CompanionRobot Destroyed\n";
    }
};

// ---------- Worker Robot ----------
class WorkerRobot : public Robot {
public:
    WorkerRobot(
        WalkableRobot* w,
        TalkableRobot* t,
        FlyableRobot* f
    ) : Robot(w, t, f) {}

    void projection() override {
        cout << "Displaying worker efficiency stats...\n";
    }

    ~WorkerRobot() {
        cout << "WorkerRobot Destroyed\n";
    }
};

int main() {

    Robot* robot1 =
        new CompanionRobot(
            new NormalWalk(),
            new NormalTalk(),
            new NoFly()
        );

    robot1->walk();
    robot1->talk();
    robot1->fly();
    robot1->projection();

    cout << "\nDeleting robot1\n";
    delete robot1;

    return 0;
}