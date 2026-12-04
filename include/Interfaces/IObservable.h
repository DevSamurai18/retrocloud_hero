#pragma once

#include "Interfaces/IObserver.h"
#include "Utilify/BasicVector.h"

template <typename T>
class IObservable{
    public:
        ~IObservable() = default;
        void registerObserver(IObserver<T>* observer) {
            _observers.push_back(observer);
        }


    private:
        vector<IObserver<T>*> _observers;

    protected:
        void notifyObservers(const T& evt) {
            for (auto* observer : _observers) {
                observer->onNotify(evt);
            }
        }
};