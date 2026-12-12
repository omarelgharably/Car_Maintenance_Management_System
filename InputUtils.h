#ifndef INPUTUTILS_H
#define INPUTUTILS_H

#include <string>
#include <iostream>
using namespace std;

int readInt(int min, int max);
double readDouble(double min);
string readNonEmpty();
bool isSafeText(const string& text);
bool isValidPlate(const string& plate);

#endif
