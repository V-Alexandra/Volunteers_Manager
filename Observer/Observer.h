//
// Created by Alexandra on 6/23/2025.
//

#ifndef OBSERVER_H
#define OBSERVER_H

#include <vector>
using namespace std;
class Observer {
public:
    virtual void update()=0;
    virtual ~Observer()=default;
};

class Subject
{
private:
    vector<Observer*> observers;
public:
    void registerObserver(Observer *obs) { this->observers.push_back(obs);}
    void unregisterObserver(Observer *obs)
    {
        for (int i = 0 ; i < observers.size();i++)
            if (observers[i] == obs)
            {
                observers.erase(observers.begin() + i);
                break;
            }
    }
    void notify()
    {
        for (auto &o : observers)
            o->update();
    }
};



#endif //OBSERVER_H
