// Complex.h - Shared by Saif & Jana
#ifndef COMPLEX_H
#define COMPLEX_H

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <cstdlib>

using namespace std;

class Complex {
private:
    float real;
    float imag;

    // =========================================================================
    // SAIF: Formatting helpers, arithmetic operators, toString()
    // =========================================================================
    static string formatFloat(float val) {
        if (fabs(val) < 1e-4f) val = 0.0f;
        ostringstream ss;
        ss << fixed << setprecision(4) << val;
        string s = ss.str();
        if (s.find('.') != string::npos) {
            while (!s.empty() && s.back() == '0') s.pop_back();
            if (!s.empty() && s.back() == '.') s.pop_back();
        }
        if (s == "-0") s = "0";
        return s;
    }

    static bool isValidFloat(const string& s, float& out) {
        if (s.empty()) return false;
        char* endPtr = nullptr;
        out = strtof(s.c_str(), &endPtr);
        return (endPtr != s.c_str() && *endPtr == '\0');
    }

public:
    Complex(float r = 0.0f, float i = 0.0f) : real(r), imag(i) {}

    float getReal() const { return real; }
    float getImag() const { return imag; }

    bool isZero() const {
        return (fabs(real) < 1e-5f && fabs(imag) < 1e-5f);
    }

    float magnitudeSq() const {
        return real * real + imag * imag;
    }

    Complex operator+(const Complex& other) const {
        return Complex(real + other.real, imag + other.imag);
    }

    Complex operator-(const Complex& other) const {
        return Complex(real - other.real, imag - other.imag);
    }

    Complex operator*(const Complex& other) const {
        return Complex(
            real * other.real - imag * other.imag,
            real * other.imag + imag * other.real
        );
    }

    Complex operator/(const Complex& other) const {
        float denom = other.magnitudeSq();
        return Complex(
            (real * other.real + imag * other.imag) / denom,
            (imag * other.real - real * other.imag) / denom
        );
    }

    string toString() const {
        float r = (fabs(real) < 1e-4f) ? 0.0f : real;
        float im = (fabs(imag) < 1e-4f) ? 0.0f : imag;

        if (im == 0.0f) return formatFloat(r);
        if (r == 0.0f) {
            if (im == 1.0f) return "i";
            if (im == -1.0f) return "-i";
            return formatFloat(im) + "i";
        }

        string res = formatFloat(r);
        if (im > 0) {
            res += "+";
            res += (im == 1.0f) ? "i" : (formatFloat(im) + "i");
        } else {
            res += (im == -1.0f) ? "-i" : (formatFloat(im) + "i");
        }
        return res;
    }

    // =========================================================================
    // JANA: parseComplex()
    // =========================================================================
    static bool parseComplex(const string& s, Complex& out) {
        if (s.empty()) return false;

        size_t iPos = s.find('i');
        if (iPos == string::npos) {
            float r = 0.0f;
            if (!isValidFloat(s, r)) return false;
            out = Complex(r, 0.0f);
            return true;
        }

        if (iPos != s.length() - 1) return false;

        string withoutI = s.substr(0, s.length() - 1);
        if (withoutI.empty() || withoutI == "+") {
            out = Complex(0.0f, 1.0f);
            return true;
        }
        if (withoutI == "-") {
            out = Complex(0.0f, -1.0f);
            return true;
        }

        int splitPos = -1;
        for (int i = (int)withoutI.length() - 1; i > 0; --i) {
            if ((withoutI[i] == '+' || withoutI[i] == '-') &&
                withoutI[i - 1] != 'e' && withoutI[i - 1] != 'E') {
                splitPos = i;
                break;
            }
        }

        if (splitPos == -1) {
            float im = 0.0f;
            if (!isValidFloat(withoutI, im)) return false;
            out = Complex(0.0f, im);
            return true;
        }

        string realPart = withoutI.substr(0, splitPos);
        string imagPart = withoutI.substr(splitPos);

        float r = 0.0f, im = 0.0f;
        if (!isValidFloat(realPart, r)) return false;

        if (imagPart == "+") im = 1.0f;
        else if (imagPart == "-") im = -1.0f;
        else if (!isValidFloat(imagPart, im)) return false;

        out = Complex(r, im);
        return true;
    }
};

#endif