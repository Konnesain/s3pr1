#pragma once

#include <fstream>
#include <string>
#include <variant>
#include <iostream>
#include "array.h"

void skipSpaces(std::istream &ifs);

int readInt(std::istream &ifs);

std::string readString(std::istream &ifs);

char nextChar(std::istream &ifs);

char nextCharPeek(std::istream &ifs);

std::variant<int, std::string> readVariant(std::istream &ifs);

void checkNextChar(std::istream &ifs, char expected);

void readVariantArray(std::istream &ifs, Array<std::variant<int, std::string>> &arr);

void readStringArray(std::istream &ifs, Array<std::string> &arr);