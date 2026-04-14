/*
    Title:      Lab 5 – rational.cpp
    Purpose:    implement the Rational class
    Author:     Kamile Vaicekonis
*/

#ifndef RATIONAL_OPERATOR_OVERLOAD_ASSIGNMENT_RATIONAL_H
#define RATIONAL_OPERATOR_OVERLOAD_ASSIGNMENT_RATIONAL_H

#include <iostream>
#include <string>
#include <cassert>
#include <sstream>
#include <cmath>

using std::cout;
using std::cerr;
using std::endl;
using std::stringstream;
using std::string;
using std::ostream;

class Rational {
    int _numerator, _denominator;
public:
    /*
     * Rational Constructor
     * This constructor does nothing, so I left it in the header file
     */
    Rational() {};
    Rational(int numerator, int denominator);
    Rational(double number);
    void Simplify();
    Rational operator- ();
    friend Rational operator+ (const Rational &num1, const Rational &num2);
    friend Rational operator- (const Rational &num1, const Rational &num2);
    friend Rational operator* (const Rational &num1, const Rational &num2);
    friend Rational operator/ (const Rational &num1, const Rational &num2);
    Rational& operator+= (const Rational &num);
    Rational& operator-= (const Rational &num);
    Rational& operator*= (const Rational &num);
    Rational& operator/= (const Rational &num);
    Rational& operator= (const Rational &num);
    bool  operator== (const Rational &num) const;
    bool operator!= (const Rational &num) const;
    bool operator> (const Rational &num) const;
    bool operator>= (const Rational &num) const;
    bool operator<= (const Rational &num) const;
    bool operator< (const Rational &num) const;
    friend ostream& operator<< (ostream& out, const Rational& rat);
    string ToString() const;
    double ToDouble() const;
};

#endif //RATIONAL_OPERATOR_OVERLOAD_ASSIGNMENT_RATIONAL_H
