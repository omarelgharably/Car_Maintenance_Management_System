#include "InputUtils.h"
#include <cctype>
#include <cstdlib>

int readInt(int min, int max) {
    while (true) {
        string line;
        if (!getline(cin, line))
            exit(0);

        bool valid = line.size() > 0 && line.size() < 10;
        for (int i = 0; i < line.size(); i++) {
            if (!isdigit(line[i]))
                valid = false;
        }

        if (valid) {
            int value = stoi(line);
            if (value >= min && value <= max)
                return value;
        }
        cout << "Invalid input. Enter a whole number between " << min << " and " << max << ": ";
    }
}

double readDouble(double min) {
    while (true) {
        string line;
        if (!getline(cin, line))
            exit(0);

        bool valid = line.size() > 0 && line.size() < 15;
        int digits = 0;
        int dots = 0;
        for (int i = 0; i < line.size(); i++) {
            if (isdigit(line[i]))
                digits++;
            else if (line[i] == '.')
                dots++;
            else
                valid = false;
        }
        if (digits == 0 || dots > 1)
            valid = false;

        if (valid) {
            double value = stod(line);
            if (value >= min)
                return value;
        }
        cout << "Invalid input. Enter a number of at least " << min << ": ";
    }
}

string readNonEmpty() {
    while (true) {
        string line;
        if (!getline(cin, line))
            exit(0);

        bool hasText = false;
        for (int i = 0; i < line.size(); i++) {
            if (line[i] != ' ')
                hasText = true;
        }

        if (!hasText)
            cout << "This cannot be empty. Try again: ";
        else if (!isSafeText(line))
            cout << "The characters | : ; are not allowed. Try again: ";
        else
            return line;
    }
}

bool isSafeText(const string& text) {
    for (int i = 0; i < text.size(); i++) {
        if (text[i] == '|' || text[i] == ':' || text[i] == ';')
            return false;
    }
    return true;
}

bool isValidPlate(const string& plate) {
    if (plate.size() < 3 || plate.size() > 10)
        return false;

    bool hasDigit = false;
    for (int i = 0; i < plate.size(); i++) {
        char c = plate[i];
        if (isdigit(c))
            hasDigit = true;
        else if (!isalpha(c) && c != '-' && c != ' ')
            return false;
    }
    return hasDigit;
}
