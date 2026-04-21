#include <iostream>
#include <cmath>
#include <climits>

bool isCharLiteral(const std::string& str);
bool isFloatPseudo(const std::string& str);
bool isDoublePseudo(const std::string& str);
bool isFloat(const std::string& str);
bool isDouble(const std::string& str);
bool isInt(const std::string& str);
void printChar(double val, bool impossible);
void printInt(double val, bool impossible);
void printFloat(double val, bool impossible);
void printDouble(double val, bool impossible);