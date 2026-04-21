#include "ScalarConverter.hpp"
#include "helper.hpp"
#include <cmath>
#include <limits>
#include <cstdlib>

ScalarConverter::ScalarConverter() {}
ScalarConverter::ScalarConverter(const ScalarConverter& other) {
    (void)other;
}
ScalarConverter& ScalarConverter::operator=(const ScalarConverter &other) {
    (void)other;
    return *this;
}
ScalarConverter::~ScalarConverter() {}


void ScalarConverter::convert(const std::string& literal) {
    double val = 0;
    bool impossible = false;

    if (isCharLiteral(literal))
        val = static_cast<double>(literal[1]);
    else if (isFloatPseudo(literal)) {
        if (literal == "nanf")
            val = std::numeric_limits<double>::quiet_NaN();
        else if (literal == "+inff")
            val = std::numeric_limits<double>::infinity();
        else
            val = -std::numeric_limits<double>::infinity();
    }
    else if (isDoublePseudo(literal)) {
        if (literal == "nan")
            val = std::numeric_limits<double>::quiet_NaN();
        else if (literal == "+inf")
            val = std::numeric_limits<double>::infinity();
        else
            val = -std::numeric_limits<double>::infinity();        
    }
    else if (isFloat(literal))
        val = static_cast<double>(strtof(literal.substr(0, literal.length() - 1).c_str(), NULL));
    else if (isDouble(literal))
        val = strtod(literal.c_str(), NULL);
    else if (isInt(literal))
        val = static_cast<double>(strtol(literal.c_str(), NULL, 10));
    else
        impossible = true;
    
    printChar(val, impossible);
    printInt(val, impossible);
    printFloat(val, impossible);
    printDouble(val, impossible);
}


