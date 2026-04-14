/*
    Title:      Lab 5 – rational.cpp
    Purpose:    Implement the Rational class
    Author:     Kamile Vaicekonis
*/

#include "rational.h"
#include <iostream>
#include <string>
#include <algorithm>
#include <numeric>

using std::cout;
using std::cerr;
using std::endl;
using std::stringstream;
using std::string;
using std::ostream;

/*
 * Rational constructor
 * This function takes in two int values, a numerator and a denominator, that are used to set the Rational object's data
 * members _numerator and _denominator to those values.
 * It also calls the Simplify() function to make sure that the rational is simplified in the simplest terms.
 * This function has no return value because it is a Rational class constructor.
 * @param numerator is the int value that will be stored as the object's _numerator value
 * @param denominator is the int value that will be stored as the object's _denominator value
 */
Rational::Rational(int numerator, int denominator) {
    this->_numerator = numerator;
    this->_denominator = denominator;
    Simplify();
}

/*
 * Rational constructor with double
 * This function creates a rational object from a double.
 * The number is converted from double to a string which gets saved as strNumber. The strNumber is then updated to hold
 * only the numbers after the decimal point.
 * The numerator of the object is set to be the number multiplied by 10 to the power of the size of strNumber, which
 * holds the numbers past the decimal point. The aim of this is to not lose any digits when converting from double to
 * integer. The result is cast to an integer and stored as the numerator for the object.
 * The denominator is set to be 10 to the power of strNumber size.
 * @param number is a double that will be converted into a rational number
 */
Rational::Rational(double number) {
    string strNumber = std::to_string(number);
    strNumber = strNumber.substr(strNumber.find('.') + 1);
    this->_numerator = (int)(number * (pow(10, strNumber.size())));
    this->_denominator = (int)pow(10, strNumber.size());
    Simplify();
}

/*
 * Simplify
 * This function simplifies a Rational object.
 * It does this by passing the object's _numerator and _denominator to the __gcd() function from <algorithm>.
 * This finds the greatest common divisor of the two numbers.
 * The object's _numerator is then set to _numerator divided by the greatest common divisor and the same is done for the
 * _denominator.
 * This simplifies the rational to the simplest terms.
 */
void Rational::Simplify() {
    int gcd = std::gcd(this->_numerator, this->_denominator);
    this->_numerator = this->_numerator / gcd;
    this->_denominator = this->_denominator / gcd;
}

/*
 * Operator overload -
 * This function overloads the - operation, without any parameters. This causes the rational to be signed when used.
 * This is done by setting the object's _numerator to negative.
 * @returns a pointer to this object that has been updated
 */
Rational Rational::operator-() {
    this->_numerator = (-(this->_numerator));
    return *this;
}

/*
 * Operator overload +=
 * This function overloads the += operation.
 * There are two Rational objects that are involved in this function: this and num.
 * Fractions may be added if they have a common denominator.
 * First, a conditional checks if "this" rational is a whole number, with a denominator of 1. If so, the first
 * conditional executes and the _numerator is updated.
 * (_numerator * num._denominator) makes the whole number into a rational in terms of num's denominator and is then
 * added to num._numerator. This becomes the new _numerator of "this".
 * _denominator is set to be num._denominator because the rationals should have the same denominator.
 * If num is the rational that is a whole number, the second condition executes and the same is done with the roles
 * reversed. In this case, setting the denominator is not necessary because "this" already is the common denominator.
 * If these conditions are not met, else executes and the two rationals are converted into common denominators by being
 * multiplied together by their opposing denominators and added.
 * Lastly, the rational is simplified and a pointer to the object is returned.
 * @param num is the rational number that is being added to the rational object (this)
 * @returns a pointer to the object after it has been updated (this)
 */
Rational &Rational::operator+=(const Rational &num) {
    if (this->_denominator == 1) {
        this->_numerator = (this->_numerator * num._denominator) + num._numerator;
        this->_denominator = num._denominator;
    }
    else if (num._denominator == 1) {
        this->_numerator = (this->_denominator * num._numerator) + this->_numerator;
    }
    else {
        this->_numerator = (this->_numerator * num._denominator) + (num._numerator * this->_denominator);
        this->_denominator = (this->_denominator * num._denominator);
    }
    this->Simplify();
    return *this;
}

/*
 * Operator overload -=
 * This function subtracts one rational from another rational number.
 * The two rationals that are involved in this function are this and num.
 * To subtract a rational from another rational, they must have a common denominator.
 * The _numerator of "this" is set to be "this" object's numerator in terms of the common denominator - num's
 * numerator in terms of the common denominator.
 * The denominator is set to be this's denominator * num's denominator for simplicity, this is the common denominator
 * of the operation.
 * Simplify is called to handle reducing the rational into the simplest terms.
 * @param num is the rational number that is being subtracted from the rational object (this)
 * @retruns a pointer to this object that has been updated
 */
Rational &Rational::operator-=(const Rational &num) {
    this->_numerator = (this->_numerator * num._denominator) - (num._numerator * this->_denominator);
    this->_denominator = (this->_denominator * num._denominator);
    this->Simplify();
    return *this;
}

/*
 * Operator overload *=
 * This function multiplies one rational with another rational number.
 * The two rationals involved are this and num.
 * To multiply two rationals together, the numerators are multiplied together and the denominators are multiplied
 * together.
 * After this is done to "this" and num and "this"'s values are updated to reflect the changes, the rational is
 * simplified by calling the Simplifiy() function.
 * @param num is the rational number that is being multiplied to the rational object (this)
 * @retruns a pointer to this object that has been updated
 */
Rational &Rational::operator*=(const Rational &num) {
    this->_numerator = this->_numerator * num._numerator;
    this->_denominator = this->_denominator * num._denominator;
    this->Simplify();
    return *this;
}

/*
 * Operator overload /=
 * This function divides one rational by another.
 * The two rationals involved are this and num.
 * To divide one rational by another rational, one rational is multiplied by the reciprocal of the second rational.
 * The object's numerator is set to be the _numerator of the object * num._denominator and the denominator is set to be
 * the _denominator * num._numerator.
 * The rational is then simplified.
 * @param num is the rational number that is the divisor
 * @retruns a pointer to this object that has been updated
 */
Rational &Rational::operator/=(const Rational &num) {
    this->_numerator = this->_numerator * num._denominator;
    this->_denominator = this->_denominator * num._numerator;
    this->Simplify();
    return *this;
}

/*
 * Operator overload =
 * This function assigns the rational num to "this" object.
 * this's numerator is updated to be num's numerator, this's denominator is updated to be num's denominator.
 * @param num is the rational number that is being assigned to this object
 * @retruns a pointer to this object that has been updated
 */
Rational &Rational::operator= (const Rational  &num) {
    this->_numerator = num._numerator;
    this->_denominator = num._denominator;
    return *this;
}

/*
 * Operator overload ==
 * This function compares two rationals to find out if they are equivalent.
 * If the numerator and denominator of the two rational objects are equivalent and the denominators of the two are as
 * well, the function returns true.
 * If either condition is false, the function returns false
 * @param num is the rational number that is being compared to this
 * @returns true or false, depending on if the rationals are equivalent
 */
bool Rational::operator==(const Rational &num) const {
    if (this->_numerator == num._numerator) {
        if (this->_denominator == num._denominator) {
            return true;
        }
    }
    return false;
}

/*
 * Operator overload !=
 * This function compares two rationals to find out if they are not equivalent.
 * If the numerator and denominator of the two rational objects are not equivalent and the denominators of the two are
 * as also not equivalent, the function returns true.
 * If either condition is true, the function returns false.
 * @param num is the rational number that is being compared to this
 * @returns true or false, depending on if the rationals are not equivalent
 */
bool Rational::operator!=(const Rational &num) const {
    if (this->_numerator == num._numerator) {
        if (this->_denominator == num._denominator) {
            return false;
        }
    }
    return true;
}

/*
 * Operator overload >
 * This function compares two rationals to find out this is greater than num
 * Both rationals are converted to doubles and compared. If this is greater than num, the function returns true.
 * If else, returns false.
 * @param num is the rational number that is being compared to this
 * @returns true or false, depending on if this is > num
 */
bool Rational::operator>(const Rational &num) const {
    if (this->ToDouble() > num.ToDouble()) {
       return true;
    }
    return false;
}

/*
 * Operator overload >=
 * This function compares two rationals to find out this is greater than or equal to num
 * Both rationals are converted to doubles and compared. If this is greater than or equal to num, the function returns
 * true.
 * If else, returns false.
 * @param num is the rational number that is being compared to this
 * @returns true or false, depending on if this is >= num
 */
bool Rational::operator>=(const Rational &num) const {
    if (this->ToDouble() >= num.ToDouble()) {
        return true;
    }
    return false;
}

/*
 * Operator overload <=
 * This function compares two rationals to find out if this is <= num
 * Both rationals are converted to doubles and compared. If this is <= num, the function returns
 * true.
 * If else, returns false.
 * @param num is the rational number that is being compared to this
 * @returns true or false, depending on if this <= num
 */
bool Rational::operator<=(const Rational &num) const {
    if (this->ToDouble() <= num.ToDouble()) {
        return true;
    }
    return false;
}

/*
 * Operator overload <
 * This function compares two rationals to find out if this is < num
 * Both rationals are converted to doubles and compared. If this is < num, the function returns true.
 * If else, returns false.
 * @param num is the rational number that is being compared to this
 * @returns true or false, depending on if this < num
 */
bool Rational::operator<(const Rational &num) const {
    if (this->ToDouble() < num.ToDouble()) {
        return true;
    }
    return false;
}

/*
 * ToString function
 * This function converts a rational into a decimal number.
 * It does this by first checking if the numerator is 0. If a rational's numerator is 0, the rational will always equal
 * 0. Therefore, this condition returns the numerator converted into a string: "0".
 * If the denominator is a 1, the rational is a whole number. In response, the condition returns the numerator converted
 * into a string.
 * If the denominator is less than 0 (negative), the function returns a formatted string "-(numerator)/(denominator)".
 * If anything else, the function returns a formatted string: "(numerator)/(denominator)".
 */
string Rational::ToString() const {
    if (this->_numerator == 0) {
        return std::to_string(this->_numerator);
    }
    else if (this->_denominator == 1) {
        return std::to_string(this->_numerator);
    }
    else if (this->_denominator < 0) {
        return "-" + std::to_string(this->_numerator) + "/" + std::to_string(0 - this->_denominator);
    }
    else {
        return std::to_string(this->_numerator) + "/" + std::to_string(this->_denominator);
    }
}

/*
 * ToDouble function
 * This function converts a rational into a double.
 * First, it checks to see if the numerator is zero or a whole number. If a rational has a numerator of 0, the
 * rational will always equal to zero. Therefore, the funciton returns the numerator converted into a double (0.0).
 * If the denominator is 1, the rational is a whole number. Therefore, it is only necessary for the double-converted
 * numerator to return.
 * If anything else, the function returns the numerator / denominator converted into a double value.
 * @returns double that contains the rational expressed as a double
 */
double Rational::ToDouble() const {
    if ((this->_numerator == 0) || (this->_denominator == 1)) {
        return (double)this->_numerator;
    }
    else {
        return (double)this->_numerator/(double)this->_denominator;
    }
}

/*
 * Operator overload +
 * This friend function overloads the + operation.
 * There are two Rational objects that are involved in this function: num1 and num2.
 * A new Rational object is created to store the result of the addition, it is called newRat.
 * Fractions may be added if they have a common denominator.
 * The two rationals are multiplied in a way to create a common denominator and the numerators are added together.
 * The newRat object stores the result of the operations to the numerators and denominators.
 * newRat is simplified to make sure the rational is in the simplest terms and returned by the function.
 * @param num2 is the rational number that is being added to the rational number num1
 * @returns the new object newRat that stores the result of the operation
 */
Rational operator+(const Rational &num1, const Rational &num2) {
    Rational newRat;
    newRat._numerator = (num1._numerator * num2._denominator) + (num2._numerator * num1._denominator);
    newRat._denominator = (num1._denominator * num2._denominator);
    newRat.Simplify();
    return newRat;
}

/*
 * Operator overload -
 * This friend function overloads the - operation.
 * There are two Rational objects that are involved in this function: num1 and num2.
 * A new Rational object is created to store the result of the subtraction, it is called newRat.
 * Fractions may be subtracted if they have a common denominator.
 * The two rationals are multiplied in a way to create a common denominator and subtracted.
 * The newRat object stores the result of the operations to the numerators and denominators.
 * newRat is simplified to make sure the rational is in the simplest terms and returned by the function.
 * @param num2 is the rational number that is subtracting from the rational number num1
 * @returns the new object newRat that stores the result of the operation
 */
Rational operator-(const Rational &num1, const Rational &num2) {
    Rational newRat;
    newRat._numerator = (num1._numerator * num2._denominator) - (num2._numerator * num1._denominator);
    newRat._denominator = (num1._denominator * num2._denominator);
    newRat.Simplify();
    return newRat;
}

/*
 * Operator overload *
 * This friend function overloads the * operation.
 * There are two Rational objects that are involved in this function: num1 and num2.
 * A new Rational object is created to store the result of the multiplication, it is called newRat.
 * To multiply two rationals together, the numerators are multiplied together and the denominators are multiplied
 * together.
 * The newRat object stores the result of the operations to the numerators and denominators.
 * newRat is simplified to make sure the rational is in the simplest terms and returned by the function.
 * @param num2 is the rational number that is being multiplying with num1
 * @returns the new object newRat that stores the result of the operation
 */
Rational operator*(const Rational &num1, const Rational &num2) {
    Rational newRat;
    newRat._numerator = num1._numerator * num2._numerator;
    newRat._denominator = num1._denominator * num2._denominator;
    newRat.Simplify();
    return newRat;
}

/*
 * Operator overload /
 * This friend function overloads the / operation.
 * There are two Rational objects that are involved in this function: num1 and num2.
 * A new Rational object is created to store the result of the division, it is called newRat.
 * To divide one rational by another rational, one rational is multiplied by the reciprocal of the second rational.
 * The newRat object stores the result of the operations to the numerators and denominators.
 * newRat is simplified to make sure the rational is in the simplest terms and returned by the function.
 * @param num2 is the rational number that is the divisor of num1
 * @returns the new object newRat that stores the result of the operation
 */
Rational operator/(const Rational &num1, const Rational &num2) {
    Rational newRat;
    newRat._numerator = num1._numerator * num2._denominator;
    newRat._denominator = num1._denominator * num2._numerator;
    newRat.Simplify();
    return newRat;
}

/*
 * Operator overload <<
 * This function overloads the << operator.
 * It sends the rational's numerator and denominator to the ostream out formatted like this: "(numerator)/(denominator)"
 * @param out is the ostream parameter that is passed in from main
 * @param rat is the rational that is being outputted
 * @returns out, the updated stream
 */
ostream &operator<<(ostream &out, const Rational &rat) {
    out << rat._numerator << "/" << rat._denominator;
    return out;
}