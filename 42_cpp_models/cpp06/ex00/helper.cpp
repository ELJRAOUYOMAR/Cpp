#include "helper.hpp"


bool isCharLiteral(const std::string& str) {
    return str.length() == 3 && str[0] == '\'' && str[2] == '\'';
}

bool isFloatPseudo(const std::string& str) {
    return str == "-inff" || str == "+inff" || str == "nanf";
}

bool isDoublePseudo(const std::string& str) {
    return str == "-inf" || str == "+inf" || str == "nan";
}

bool isFloat(const std::string& str) {
    if (str.empty() || str[str.length() - 1] != 'f')
        return false;
    
    // strip the 'f
    std::string subStr = str.substr(0, str.length() - 1);
    
    // must have a decimal point
    if (subStr.find('.') == std::string::npos)
        return false;
    
    // must be fully parseable as a number
    char *end;
    strtod(subStr.c_str(), &end);
    // std::cout << "end = " << *end << std::endl;
    // if (*end != '\0')
    //     return false;
    // return true;
    return *end == '\0';
} 


/*
strdot : It reads the string and converts as much as it can to a double. The magic is the end pointer — it points to the first character it couldn't parse.
- strtod("4.2", &end)   // val = 4.2,  *end = '\0'  (whole string parsed ✓)
- strtod("4.2abc", &end)// val = 4.2,  *end = 'a'   (stopped at 'a' ✗)
- strtod("abc", &end)   // val = 0,    *end = 'a'   (couldn't parse anything ✗)
*/
bool isDouble(const std::string& str) {
    if (str.find('.') == std::string::npos)
        return false;
    char* end;
    strtod(str.c_str(), &end);
    return *end == '\0';
}

/*
strtol: same idea of strdot but for integers(long)
*/
bool isInt(const std::string& str) {
    char* end;
    long val = strtol(str.c_str(), &end, 10);   // base 10
    (void)val;
    return *end == '\0';
}

void printChar(double val, bool impossible) {
    // isinf -> true if +inf or -inf
    // isnan -> true if Not a Number
    if (impossible || std::isnan(val) || std::isinf(val) ||
        val < 0 || val > 127)
        std::cout << "char: impossible"  << std::endl;   
    else if (!std::isprint(static_cast<int>(val)))
        std::cout << "char:  Non displayable" << std::endl;
    else
        std::cout << "char: '" << static_cast<char>(val) << "'" << std::endl;

}

void printInt(double val, bool impossible) {
    if (impossible || std::isnan(val) || std::isinf(val) ||
        val > static_cast<double>(INT_MAX) || val < static_cast<double>(INT_MIN))
        std::cout << "int: impossible" << std::endl;
    else
        std::cout << "int: " << static_cast<int>(val) << std::endl;
}

void printFloat(double val, bool impossible) {
    if (impossible) {
        std::cout << "float: impossible" << std::endl;
        return ;
    }
    float f = static_cast<float>(val);
    if (!std::isnan(f) && !std::isinf(f) && f == static_cast<float>(static_cast<long>(f)))
        std::cout << "float: " << f << ".0f" << std::endl;
    else
        std::cout << "float: " << f << "f" << std::endl;
}

void printDouble(double val, bool impossible) {
    if (impossible) {
        std::cout << "double: impossible" << std::endl;
        return ;
    }
    if (!std::isnan(val) && !std::isinf(val) && val == static_cast<double>(static_cast<long>(val)))
        std::cout << "double: " << val << ".0" << std::endl;
    else
        std::cout << "double: " << val << std::endl;
}