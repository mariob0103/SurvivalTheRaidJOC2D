#pragma once
// clasa template pentru a limita valoarea
// o folosesc sa limitez valoarea sa nu scada sub 0
// valoarea maxima o voi folosi pt a limita inamicul ca atunci cand se regenereaza
// sa nu treaca peste valoarea vietii maxime a categoriei lui
template <typename T>
class ValueLimiter {
    // valoare curenta ,valoare minima si maxima
    T value;
    T minimumValue;
    T maximumValue;
    //corecteaza valoarea daca trece sub minim sau peste maxim.
    void clamp() {
        if (value < minimumValue) {
            value = minimumValue;
        }

        if (value > maximumValue) {
            value = maximumValue;
        }
    }

public:
    ValueLimiter(T initialValue, T minimumValue, T maximumValue)
        : value(initialValue),
          minimumValue(minimumValue),
          maximumValue(maximumValue) {
        clamp();
    }
    // scade valoarea
    void decrease(T amount) {
        value -= amount;
        clamp();
    }
    // creste valoarea
    void increase(T amount) {
        value += amount;
        clamp();
    }

    T getValue() const {
        return value;
    }
    // verifica daca valoarea a ajuns la minim
    bool isAtMinimum() const {
        return value == minimumValue;
    }
};